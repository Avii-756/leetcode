"""Count solved problems by difficulty and draw assets/progress.svg."""
import json
import re
import urllib.request
from pathlib import Path

LEVELS = ("Easy", "Medium", "Hard")
COLORS = {"Easy": "#00b8a3", "Medium": "#ffc01e", "Hard": "#ff375f"}

ROOT = Path(__file__).resolve().parent.parent


def count_solved():
    solved = {level: set() for level in LEVELS}
    # Matches <language>/<problem-folder>/README.md
    for readme in ROOT.glob("*/*/README.md"):
        if readme.parts[-3].startswith("."):
            continue
        match = re.search(r"^Difficulty:\s*(Easy|Medium|Hard)",
                          readme.read_text(encoding="utf-8"), re.M | re.I)
        if match:
            # A set, so one problem solved in two languages counts once
            solved[match[1].capitalize()].add(readme.parent.name)
    return {level: len(names) for level, names in solved.items()}


def get_totals():
    """Ask LeetCode how many questions exist; fall back to the last saved answer."""
    cache = ROOT / "assets" / "totals.json"
    request = urllib.request.Request(
        "https://leetcode.com/graphql",
        data=json.dumps({"query": "{ allQuestionsCount { difficulty count } }"}).encode(),
        headers={"Content-Type": "application/json",
                 "Referer": "https://leetcode.com",
                 "User-Agent": "Mozilla/5.0"},
    )
    try:
        with urllib.request.urlopen(request, timeout=30) as response:
            rows = json.load(response)["data"]["allQuestionsCount"]
        found = {row["difficulty"]: row["count"] for row in rows}
        totals = {level: int(found[level]) for level in LEVELS}
        cache.parent.mkdir(exist_ok=True)
        cache.write_text(json.dumps(totals), encoding="utf-8")
        return totals
    except Exception as error:
        print(f"::warning::Could not fetch totals from LeetCode: {error}")
        if cache.exists():
            return json.loads(cache.read_text(encoding="utf-8"))
        return {level: 0 for level in LEVELS}


def draw(counts, totals):
    rows = []
    for i, level in enumerate(LEVELS):
        n, color, y = counts[level], COLORS[level], 62 + i * 52
        total = totals[level]
        # At least 14px once something is solved, so small progress stays visible
        width = max(round(560 * min(n / total, 1), 1), 14) if n and total else 0
        label = f"{n} / {total} ({n / total:.1%})" if total else f"{n} / ?"
        rows.append(f'''
  <text x="20" y="{y}" fill="{color}" font-weight="bold">{level}</text>
  <text x="580" y="{y}" fill="#e6edf3" text-anchor="end">{label}</text>
  <rect x="20" y="{y + 9}" width="560" height="14" rx="7" fill="#30363d"/>
  <clipPath id="c{i}"><rect class="fill" x="20" y="{y + 9}" width="{width}" height="14" rx="7"/></clipPath>
  <g clip-path="url(#c{i})">
    <rect x="20" y="{y + 9}" width="560" height="14" fill="{color}"/>
    <rect class="shine" x="-60" y="{y + 9}" width="60" height="14" fill="url(#g)"/>
  </g>''')
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="600" height="210" viewBox="0 0 600 210" font-family="Segoe UI, Arial, sans-serif" font-size="14">
  <style>
    .fill {{ transform-origin: 20px 0; animation: grow 1.2s ease-out; }}
    .shine {{ animation: slide 2.2s linear infinite; }}
    @keyframes grow {{ from {{ transform: scaleX(0); }} }}
    @keyframes slide {{ to {{ transform: translateX(660px); }} }}
  </style>
  <linearGradient id="g">
    <stop offset="0" stop-color="#fff" stop-opacity="0"/>
    <stop offset=".5" stop-color="#fff" stop-opacity=".6"/>
    <stop offset="1" stop-color="#fff" stop-opacity="0"/>
  </linearGradient>
  <rect width="600" height="210" rx="10" fill="#0d1117"/>
  <text x="20" y="32" fill="#e6edf3" font-size="18" font-weight="bold">Problems solved: {sum(counts.values())}</text>{"".join(rows)}
</svg>
'''


if __name__ == "__main__":
    counts = count_solved()
    totals = get_totals()
    out = ROOT / "assets" / "progress.svg"
    out.parent.mkdir(exist_ok=True)
    out.write_text(draw(counts, totals), encoding="utf-8")
    print(counts, totals)
