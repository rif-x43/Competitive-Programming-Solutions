"""Refresh the numbers on the profile cards, overview chart and banner.

For each site the number shown is the highest of:
  1. the site's API (Codeforces, LeetCode, AtCoder)
  2. unique solution files in this repo
  3. the last number saved in assets/stats.json
so a failed or wrong API answer can never lower a card.

Usage: python scripts/update_stats.py
"""
import gzip
import json
import re
import time
import urllib.request
from pathlib import Path

HANDLE = "rif__x43"
ROOT = Path(__file__).resolve().parent.parent
ASSETS = ROOT / "assets"
STATS = ASSETS / "stats.json"
FOLDERS = {
    "codeforces": "Codeforces",
    "leetcode": "LeetCode",
    "atcoder": "AtCoder",
    "cses": "CSES",
    "toph": "Toph",
}
DIVISIONS = ["Div. 1", "Div. 2", "Div. 3", "Div. 4", "Others"]


def get_json(url, body=None, headers=None):
    """GET (or POST when body is given), with three tries."""
    data = json.dumps(body).encode() if body is not None else None
    head = {
        "User-Agent": f"github.com/rif-x43 profile stats ({HANDLE})",
        "Accept-Encoding": "gzip",
        "Content-Type": "application/json",
        **(headers or {}),
    }
    for attempt in range(3):
        try:
            req = urllib.request.Request(url, data=data, headers=head)
            with urllib.request.urlopen(req, timeout=30) as res:
                raw = res.read()
                if res.headers.get("Content-Encoding") == "gzip":
                    raw = gzip.decompress(raw)
                return json.loads(raw)
        except Exception:
            if attempt == 2:
                raise
            time.sleep(5)


def codeforces_solved():
    data = get_json(f"https://codeforces.com/api/user.status?handle={HANDLE}")
    return len({
        (s["problem"].get("contestId"), s["problem"]["index"])
        for s in data["result"]
        if s.get("verdict") == "OK"
    })


def codeforces_rating():
    data = get_json(f"https://codeforces.com/api/user.info?handles={HANDLE}")
    user = data["result"][0]
    return {"max_rating": int(user["maxRating"]), "max_rank": user["maxRank"].title()}


def leetcode_solved():
    query = (
        "query($u:String!){matchedUser(username:$u){"
        "submitStatsGlobal{acSubmissionNum{difficulty count}}}}"
    )
    data = get_json(
        "https://leetcode.com/graphql",
        {"query": query, "variables": {"u": HANDLE}},
        {"Referer": f"https://leetcode.com/u/{HANDLE}/"},
    )
    rows = data["data"]["matchedUser"]["submitStatsGlobal"]["acSubmissionNum"]
    return next(int(r["count"]) for r in rows if r["difficulty"] == "All")


def atcoder_solved():
    url = f"https://kenkoooo.com/atcoder/atcoder-api/v3/user/ac_rank?user={HANDLE}"
    return int(get_json(url)["count"])


APIS = {
    "codeforces": codeforces_solved,
    "leetcode": leetcode_solved,
    "atcoder": atcoder_solved,
}


def attempt(name, fn):
    try:
        return fn()
    except Exception as err:
        print(f"{name}: API failed ({type(err).__name__}: {err})")
        return None


def repo_solved(root, folder):
    """Unique solution files. The same problem filed under two divisions counts once."""
    return len({
        p.name for p in (root / folder).rglob("*")
        if p.is_file() and p.suffix.lower() != ".md"
    })


def replace_once(text, pattern, new, label):
    text, hits = re.subn(pattern, lambda m: m[1] + new + m[2], text, count=1)
    if not hits:
        raise SystemExit(f"{label}: could not find the text to update")
    return text


def edit(name, change):
    path = ASSETS / name
    old = path.read_text(encoding="utf-8")
    new = change(old)
    if new != old:
        path.write_text(new, encoding="utf-8", newline="")


def draw(stats):
    for site in FOLDERS:
        edit(f"{site}.svg", lambda s: replace_once(
            s, r'(<text[^>]*font-size="32"[^>]*>)\d+(</text>)',
            str(stats[site]["solved"]), f"{site}.svg"))

    cf = stats["codeforces"]
    edit("codeforces.svg", lambda s: replace_once(
        s, r"(>)Max \d+ · [^<]+(</text>)",
        f"Max {cf['max_rating']} · {cf['max_rank']}", "codeforces.svg rating"))
    edit("stats.svg", lambda s: draw_overview(s, stats))
    total = sum(site["solved"] for site in stats.values())
    edit("banner.svg", lambda s: replace_once(
        s, r'(<text[^>]*font-size="116"[^>]*>)\d+(</text>)', str(total), "banner.svg"))


def draw_overview(svg, stats):
    """Update the totals, bar lengths and division split in stats.svg."""
    counts = {name: stats[site]["solved"] for site, name in FOLDERS.items()}
    svg = replace_once(
        svg, r"(>)\d+( total</text>)", str(sum(counts.values())), "stats.svg total")

    # Each platform is one row: its label, its bar and its count share a baseline.
    full = max(counts.values())
    for name, count in counts.items():
        row = re.search(rf'<text x="40" y="(\d+)">{name}</text>', svg)
        if not row:
            raise SystemExit(f"stats.svg: no row for {name}")
        y = int(row[1])
        width = max(6, round(count / full * 640))
        svg = replace_once(
            svg, rf'(<text x="960" y="{y}">)\d+(</text>)', str(count), f"{name} count")
        svg = replace_once(
            svg, rf'(<rect x="190" y="{y - 12}" width=")\d+("\s+height="14" rx="\d+" fill=)',
            str(width), f"{name} bar")

    # Folder counts, so a problem filed under Div. 1 and Div. 2 counts in both.
    split = {d: repo_solved(ROOT, f"Codeforces/{d}") for d in DIVISIONS}
    for name, count in split.items():
        svg = replace_once(
            svg, rf"(>{re.escape(name)}\s+<tspan[^>]*>)\d+(</tspan>)", str(count), name)

    start = svg.index('<g clip-path="url(#seg)"')
    end = svg.index("</g>", start)
    x, widths = 40.0, iter(split.values())
    total = sum(split.values())

    def segment(m):
        nonlocal x
        width = next(widths) / total * 920
        left, x = x, x + width
        return f'{m[1]}{left:.1f}{m[2]}{width:.1f}{m[3]}'

    bar = re.sub(
        r'(<rect x=")[\d.]+("\s+y="415" width=")[\d.]+(")', segment, svg[start:end])
    return svg[:start] + bar + svg[end:]


def main():
    saved = json.loads(STATS.read_text(encoding="utf-8"))
    stats = {}
    for site, folder in FOLDERS.items():
        found = {}
        if site in APIS:
            found["api"] = attempt(site, APIS[site])
        found["repo"] = repo_solved(ROOT, folder)
        found["saved"] = saved[site]["solved"]
        # On a tie the first source wins: api, then repo, then saved.
        source = max((k for k in found if found[k] is not None), key=lambda k: found[k])
        stats[site] = {**saved[site], "solved": found[source], "source": source}
        print(f"{site}: {found} -> {found[source]} from {source}")

    stats["codeforces"].update(attempt("codeforces rating", codeforces_rating) or {})

    draw(stats)

    def numbers(d):
        return {k: {x: y for x, y in v.items() if x != "source"} for k, v in d.items()}

    if numbers(stats) != numbers(saved):
        STATS.write_text(json.dumps(stats, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
