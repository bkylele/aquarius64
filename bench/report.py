#!/usr/bin/env python3
"""Build bench/report.html from bench/results/results.tsv (see bench/run.sh)."""
import csv
import json
import math
import statistics
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
results = Path(sys.argv[1]) if len(sys.argv) > 1 else here / "results"
out = Path(sys.argv[2]) if len(sys.argv) > 2 else here / "report.html"

BENCHMARKS = ["tak", "fib", "hanoi", "quicksort"]
# Display order, grouped: C, the Aquarius pipeline, other Prolog systems
# (fastest first by geometric mean, computed below).
GROUPS = [("C", ["gcc", "clang"]),
          ("Aquarius 1.0 → LLVM", ["aquarius64a", "aquarius64"]),
          ("Other Prolog systems", ["gplc", "gprolog", "swipl", "scryer", "trealla"])]
SHORT = {"gcc": "GCC -O2", "clang": "Clang -O2",
         "aquarius64a": "Aquarius, analyze", "aquarius64": "Aquarius",
         "gplc": "GNU Prolog, native", "gprolog": "GNU Prolog, byte code",
         "swipl": "SWI-Prolog", "scryer": "Scryer", "trealla": "Trealla"}

rows = list(csv.DictReader(open(results / "results.tsv"), delimiter="\t"))
data = {}
for r in rows:
    d = data.setdefault(r["system"], {"id": r["system"], "label": r["label"],
                                      "short": SHORT[r["system"]]})
    d[r["benchmark"]] = {"median": float(r["median_s"]), "lo": float(r["round_min_s"]),
                         "hi": float(r["round_max_s"])}


def geomean_ratio(s, ref="gcc", net=False):
    def t(x, b):
        v = data[x][b]["median"]
        return v - data[x]["null"]["median"] if net else v
    return math.exp(statistics.mean(math.log(t(s, b) / t(ref, b)) for b in BENCHMARKS))


for s in data:
    data[s]["xgcc"] = geomean_ratio(s)
    data[s]["xgcc_net"] = geomean_ratio(s, net=True)
groups = [{"name": g, "systems": sorted(ids, key=lambda s: data[s]["xgcc"])} for g, ids in GROUPS]
machine = (results / "machine.txt").read_text().split("\n")
rounds = rows[0]["rounds"]

aq, aqn = data["aquarius64a"], data["aquarius64"]
tiles = [
    (f"{aq['xgcc']:.1f}×", "GCC's run time", "Aquarius with analysis, geometric mean of the four benchmarks"),
    (f"{data['gplc']['xgcc'] / aq['xgcc']:.1f}×", "faster than GNU Prolog native",
     "the other Prolog system here that compiles to machine code"),
    (f"{data['swipl']['xgcc'] / aq['xgcc']:.0f}×", "faster than SWI-Prolog", "SWI-Prolog 10.0.2 with -O"),
    (f"{100 * (1 - aq['xgcc'] / aqn['xgcc']):.0f}%", "less time with analysis",
     "the compiler's global dataflow analysis, against the same program without it"),
]

# Instruction counts (bench/run.sh count pass), when present: user-space
# instructions per benchmark, and the geometric mean ratio to GCC net of each
# system's start-up count. Systems missing from counts.tsv are left out.
counts = {}
if (results / "counts.tsv").exists():
    for r in csv.DictReader(open(results / "counts.tsv"), delimiter="\t"):
        counts.setdefault(r["system"], {})[r["benchmark"]] = int(r["instructions"])
    counts = {s: c for s, c in counts.items() if all(b in c for b in BENCHMARKS + ["null"])}
    if "gcc" in counts:
        for s, c in counts.items():
            c["xgcc_net"] = math.exp(statistics.mean(
                math.log((c[b] - c["null"]) / (counts["gcc"][b] - counts["gcc"]["null"])) for b in BENCHMARKS))
    else:
        counts = {}
count_groups = [{"name": g["name"], "systems": [s for s in g["systems"] if s in counts]} for g in groups]
count_groups = [g for g in count_groups if g["systems"]]

payload = json.dumps({"benchmarks": BENCHMARKS, "groups": groups, "systems": data,
                      "counts": counts, "countGroups": count_groups})
tile_html = "\n".join(
    f'<div class="tile"><div class="tile-value">{v}</div><div class="tile-label">{l}</div>'
    f'<div class="tile-note">{n}</div></div>' for v, l, n in tiles)

html = f"""<title>Appendix F Benchmarks</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=IBM+Plex+Mono:wght@400;500&family=IBM+Plex+Sans:wght@400;500;600&family=IBM+Plex+Serif:ital,wght@1,500&display=swap">
<style>
/* Layout: one reading column; stat row, then a 2x2 grid of dot plots on a shared
   log time axis, then the full table and method notes. */
:root {{
  --bg: #f7f7f5; --surface: #fcfcfb; --fg: #17181a; --fg-2: #4f504d; --fg-3: #77786f;
  --rule: #dddcd6; --grid: #ebeae5;
  --accent: #2a78d6; --mark: #807f77; --mark-soft: #c4c3bb;
  --sans: "IBM Plex Sans", "Helvetica Neue", Arial, sans-serif;
  --mono: "IBM Plex Mono", ui-monospace, "SFMono-Regular", Menlo, monospace;
  --serif: "IBM Plex Serif", Georgia, serif;
}}
@media (prefers-color-scheme: dark) {{ :root:not([data-theme="light"]) {{
  --bg: #141515; --surface: #1a1a19; --fg: #f1f0ec; --fg-2: #c3c2b7; --fg-3: #92918a;
  --rule: #33332f; --grid: #262624; --accent: #3987e5; --mark: #9a9890; --mark-soft: #55554f;
  color-scheme: dark; }} }}
:root[data-theme="dark"] {{
  --bg: #141515; --surface: #1a1a19; --fg: #f1f0ec; --fg-2: #c3c2b7; --fg-3: #92918a;
  --rule: #33332f; --grid: #262624; --accent: #3987e5; --mark: #9a9890; --mark-soft: #55554f;
  color-scheme: dark; }}
body {{ background: var(--bg); color: var(--fg); font: 15px/1.55 var(--sans); }}
.page {{ max-width: 1040px; margin: 0 auto; padding-inline: 20px; padding-block: 40px 64px; }}
h1, h2 {{ text-wrap: balance; font-weight: 600; margin: 0; }}
h1 {{ font-size: 2rem; line-height: 1.15; letter-spacing: -0.01em; }}
h2 {{ font-size: 1.15rem; }}
.eyebrow {{ font: 500 0.75rem var(--mono); letter-spacing: 0.06em; text-transform: uppercase; color: var(--fg-3); }}
.lede {{ max-width: 68ch; color: var(--fg-2); margin: 12px 0 0; }}
.question {{ font: italic 500 1.05rem var(--serif); color: var(--fg-2); margin: 10px 0 0; }}
header {{ display: grid; gap: 4px; }}
section {{ display: grid; gap: 14px; margin-top: 40px; }}
.tiles {{ display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 12px; margin-top: 28px; }}
.tile {{ background: var(--surface); border: 1px solid var(--rule); border-radius: 6px; padding: 14px 16px; display: grid; gap: 2px; align-content: start; }}
.tile-value {{ font: 600 2rem/1.1 var(--sans); }}
.tile-label {{ font-weight: 500; }}
.tile-note {{ font-size: 0.8rem; color: var(--fg-3); }}
.tile:first-child .tile-value {{ color: var(--fg); }}
.legend {{ display: flex; flex-wrap: wrap; gap: 6px 20px; font-size: 0.8rem; color: var(--fg-2); }}
.legend span {{ display: inline-flex; align-items: center; gap: 6px; }}
.panels {{ display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 16px; }}
@media (max-width: 760px) {{ .panels {{ grid-template-columns: minmax(0, 1fr); }} }}
.panel {{ background: var(--surface); border: 1px solid var(--rule); border-radius: 6px; padding: 14px 14px 8px; min-width: 0; }}
.panel h3 {{ margin: 0 0 2px; font: 600 0.95rem var(--sans); }}
.panel .what {{ font-size: 0.78rem; color: var(--fg-3); margin: 0 0 6px; }}
.panel svg {{ display: block; width: 100%; height: auto; overflow: visible; }}
.legend svg {{ flex: none; width: 12px; height: 12px; }}
svg text {{ font-family: var(--sans); }}
.tip {{ position: fixed; pointer-events: none; background: var(--surface); color: var(--fg); border: 1px solid var(--rule);
  border-radius: 6px; padding: 8px 10px; font-size: 0.8rem; line-height: 1.45; box-shadow: 0 4px 16px rgb(0 0 0 / 0.12);
  max-width: 260px; z-index: 5; }}
.tip b {{ font-weight: 600; }}
.tip .num {{ font-family: var(--mono); }}
.table-wrap {{ overflow-x: auto; background: var(--surface); border: 1px solid var(--rule); border-radius: 6px; }}
table {{ border-collapse: collapse; width: 100%; font-size: 0.85rem; }}
th, td {{ padding: 7px 12px; text-align: right; white-space: nowrap; border-bottom: 1px solid var(--grid); }}
th:first-child, td:first-child {{ text-align: left; }}
thead th {{ font: 500 0.72rem var(--mono); letter-spacing: 0.05em; text-transform: uppercase; color: var(--fg-3); }}
td {{ font-family: var(--mono); font-variant-numeric: tabular-nums; }}
td:first-child {{ font-family: var(--sans); }}
tr.group td {{ font: 600 0.75rem var(--sans); color: var(--fg-3); letter-spacing: 0.04em; text-transform: uppercase; background: var(--bg); }}
tr.hl td:first-child {{ font-weight: 600; }}
.notes {{ max-width: 72ch; color: var(--fg-2); font-size: 0.9rem; padding-left: 1.2em; margin: 0; display: grid; gap: 6px; }}
code {{ font: 0.85em var(--mono); }}
.machine {{ font: 0.8rem var(--mono); color: var(--fg-3); }}
</style>

<div class="page">
<header>
  <div class="eyebrow">Van Roy 1990 · Appendix F · re-run in 2026</div>
  <h1>Appendix F Benchmarks</h1>
  <p class="question">“Can logic programming execute as fast as imperative programming?”</p>
  <p class="lede">The four benchmarks from the thesis appendix (tak, fib, hanoi, quicksort), each as C and as
  Prolog, timed on one machine: the Aquarius 1.0 compiler ported to 64-bit and LLVM, five other Prolog
  configurations, and GCC and Clang on the C versions. Times are whole-process wall-clock medians, start-up included.</p>
</header>

<div class="tiles">
{tile_html}
</div>

<section>
  <h2>Run time per benchmark</h2>
  <div class="legend" aria-hidden="true">
    <span><svg width="12" height="12"><circle cx="6" cy="6" r="5" fill="var(--accent)"/></svg>Aquarius 1.0 → LLVM</span>
    <span><svg width="12" height="12"><circle cx="6" cy="6" r="5" fill="var(--mark)"/></svg>C and other Prolog systems</span>
    <span><svg width="12" height="12"><rect x="5" y="1" width="2" height="10" fill="var(--mark-soft)"/></svg>start-up time (empty program)</span>
  </div>
  <div class="panels" id="panels"></div>
  <p class="machine">Log scale. Each dot is the median of {rounds} rounds; the thin line through it spans the round medians’ range.
  Hover a row for details; every value is also in the table below.</p>
</section>

<section>
  <h2>All results</h2>
  <div class="table-wrap"><table id="table"></table></div>
</section>

<section id="counts-section" hidden>
  <h2>Instructions executed</h2>
  <p class="lede">User-space instructions per run, counted with <code>perf stat</code> (mean of 5 runs), start-up included.
  The last column is the geometric mean ratio to GCC with each system's start-up count subtracted. Counts barely change
  between runs, so they show small code-generation changes that timing noise hides.</p>
  <div class="table-wrap"><table id="counts"></table></div>
</section>

<section>
  <h2>How this was measured</h2>
  <ul class="notes">
    <li>Each program is a separate process, timed with <code>hyperfine</code> (3 warm-up runs, then 10–30 runs).
      Each system's start-up is measured on an empty program; the second ratio column subtracts it.</li>
    <li>{rounds} rounds, each in a freshly shuffled order, with a 0.5&nbsp;s busy loop before every measurement.
      The machine uses the <code>powersave</code> frequency governor; without this, whichever system ran first after
      idle was up to 3× slower.</li>
    <li>Every program's output is checked before timing. The Prolog sources are unmodified. The C sources were
      modernised (prototypes, <code>int main</code>); <code>hanoi.c</code> counts its calls in a <code>volatile</code>
      variable so the compiler cannot delete the recursion, and <code>quicksort.c</code> gained the sentinel its partition
      loop assumed.</li>
    <li>Aquarius is built with <code>aqpc -O2</code>; “analyze” adds <code>:- option(analyze).</code>, the compiler's global
      dataflow analysis. BAM registers live in memory in this proof of concept (no register pinning yet).</li>
    <li>GNU Prolog needs larger stacks for tak and fib (<code>LOCALSZ=524288 TRAILSZ=65536 GLOBALSZ=262144</code>): it indexes
      only on the first argument, so the <code>X =&lt; Y</code> / <code>X &gt; Y</code> clauses leave a choicepoint per call.
      SWI-Prolog runs with <code>-O</code>. YAP was left out: it does not build in the pinned nixpkgs.</li>
    <li>Instruction counts come from a separate pass after the timing rounds:
      <code>perf stat -e instructions:u,cycles:u,branch-misses:u -r 5</code>, user space only, child processes included.</li>
    <li>Reproduce: <code>nix build &amp;&amp; nix develop -c bench/run.sh &amp;&amp; bench/report.py</code>.</li>
  </ul>
  <p class="machine">{machine[1]} · {machine[0]} · {machine[2][:10]}</p>
</section>
</div>

<div class="tip" id="tip" hidden></div>

<script>
const D = {payload};
const fmt = s => s >= 1 ? s.toFixed(2) + " s" : s >= 0.01 ? (s * 1000).toFixed(0) + " ms" : (s * 1000).toFixed(1) + " ms";
const order = D.groups.flatMap(g => g.systems);
const isAq = id => id.startsWith("aquarius");
const XMIN = 0.0002, XMAX = 2.5, TICKS = [0.001, 0.01, 0.1, 1];
const TICKLABEL = {{ 0.001: "1 ms", 0.01: "10 ms", 0.1: "100 ms", 1: "1 s" }};
const W = 460, LABW = 138, PADR = 44, ROWH = 22, GAPH = 14, TOP = 6, AXH = 26;

function panel(bench) {{
  const ns = "http://www.w3.org/2000/svg";
  const nRows = order.length, nGaps = D.groups.length - 1;
  const H = TOP + nRows * ROWH + nGaps * GAPH + AXH;
  const x = v => LABW + (Math.log10(v) - Math.log10(XMIN)) / (Math.log10(XMAX) - Math.log10(XMIN)) * (W - LABW - PADR);
  const svg = document.createElementNS(ns, "svg");
  svg.setAttribute("viewBox", `0 0 ${{W}} ${{H}}`);
  svg.setAttribute("role", "img");
  svg.setAttribute("aria-label", `${{bench}} run times on a log scale; values in the table below`);
  const el = (tag, attrs, parent = svg) => {{ const e = document.createElementNS(ns, tag);
    for (const k in attrs) e.setAttribute(k, attrs[k]); parent.appendChild(e); return e; }};
  const plotBottom = H - AXH;
  for (const t of TICKS) {{
    el("line", {{ x1: x(t), x2: x(t), y1: TOP - 2, y2: plotBottom, stroke: "var(--grid)", "stroke-width": 1 }});
    el("text", {{ x: x(t), y: plotBottom + 16, "text-anchor": "middle", "font-size": 11, fill: "var(--fg-3)" }}).textContent = TICKLABEL[t];
  }}
  let y = TOP;
  D.groups.forEach((g, gi) => {{
    if (gi) y += GAPH;
    for (const id of g.systems) {{
      const s = D.systems[id], m = s[bench], cy = y + ROWH / 2, aq = isAq(id);
      const row = el("g", {{ class: "row", tabindex: 0 }});
      el("rect", {{ x: 0, y, width: W, height: ROWH, fill: "transparent" }}, row);
      el("text", {{ x: LABW - 10, y: cy + 4, "text-anchor": "end", "font-size": 12,
        "font-weight": aq ? 600 : 400, fill: aq ? "var(--fg)" : "var(--fg-2)" }}, row).textContent = s.short;
      el("rect", {{ x: x(s.null.median) - 1, y: cy - 6, width: 2, height: 12, fill: "var(--mark-soft)", rx: 1 }}, row);
      el("line", {{ x1: x(m.lo), x2: x(m.hi), y1: cy, y2: cy, stroke: aq ? "var(--accent)" : "var(--mark)", "stroke-width": 2 }}, row);
      el("circle", {{ cx: x(m.median), cy, r: 5, fill: aq ? "var(--accent)" : "var(--mark)", stroke: "var(--surface)", "stroke-width": 2 }}, row);
      if (aq || id === "gcc")
        el("text", {{ x: x(m.median) + 10, y: cy + 4, "font-size": 11, fill: "var(--fg-2)" }}, row).textContent = fmt(m.median);
      const show = e => tip(e, s, bench);
      row.addEventListener("mousemove", show); row.addEventListener("focus", show);
      row.addEventListener("mouseleave", hide); row.addEventListener("blur", hide);
      y += ROWH;
    }}
  }});
  return svg;
}}

const tipEl = document.getElementById("tip");
function tip(e, s, bench) {{
  const m = s[bench], g = D.systems.gcc[bench].median;
  tipEl.innerHTML = `<b>${{s.label}}</b> · ${{bench}}<br>median <span class="num">${{fmt(m.median)}}</span>` +
    `<br>rounds <span class="num">${{fmt(m.lo)}} – ${{fmt(m.hi)}}</span>` +
    `<br>start-up <span class="num">${{fmt(s.null.median)}}</span>` +
    `<br><span class="num">${{(m.median / g).toFixed(1)}}×</span> GCC's time`;
  tipEl.hidden = false;
  const r = e.clientX !== undefined ? {{ x: e.clientX, y: e.clientY }} : (() => {{ const b = e.target.getBoundingClientRect(); return {{ x: b.left + 140, y: b.top }}; }})();
  const w = tipEl.offsetWidth, h = tipEl.offsetHeight;
  tipEl.style.left = Math.min(r.x + 14, innerWidth - w - 8) + "px";
  tipEl.style.top = Math.max(8, Math.min(r.y + 14, innerHeight - h - 8)) + "px";
}}
function hide() {{ tipEl.hidden = true; }}

const WHAT = {{ tak: "tak(24,16,8): deep integer recursion", fib: "fib(30): about 2.7 million calls",
  hanoi: "hanoi with 20 discs: 2 million calls, no output", quicksort: "sort 50 integers, 10,000 times" }};
const panels = document.getElementById("panels");
for (const b of D.benchmarks) {{
  const p = document.createElement("div"); p.className = "panel";
  p.innerHTML = `<h3>${{b}}</h3><p class="what">${{WHAT[b]}}</p>`;
  p.appendChild(panel(b)); panels.appendChild(p);
}}

const t = document.getElementById("table");
t.innerHTML = `<thead><tr><th>System</th>${{D.benchmarks.map(b => `<th>${{b}}</th>`).join("")}}<th>start-up</th>` +
  `<th>× GCC</th><th>× GCC, net of start-up</th></tr></thead><tbody>` +
  D.groups.map(g => `<tr class="group"><td colspan="8">${{g.name}}</td></tr>` + g.systems.map(id => {{
    const s = D.systems[id];
    return `<tr class="${{isAq(id) ? "hl" : ""}}"><td>${{s.label}}</td>${{D.benchmarks.map(b => `<td>${{fmt(s[b].median)}}</td>`).join("")}}` +
      `<td>${{fmt(s.null.median)}}</td><td>${{s.xgcc.toFixed(1)}}</td><td>${{s.xgcc_net.toFixed(1)}}</td></tr>`;
  }}).join("")).join("") + `</tbody>`;

const fmtI = n => n >= 1e9 ? (n / 1e9).toFixed(2) + " G" : n >= 1e6 ? (n / 1e6).toFixed(1) + " M" : (n / 1e3).toFixed(0) + " k";
if (D.countGroups.length) {{
  document.getElementById("counts-section").hidden = false;
  document.getElementById("counts").innerHTML = `<thead><tr><th>System</th>${{D.benchmarks.map(b => `<th>${{b}}</th>`).join("")}}` +
    `<th>start-up</th><th>× GCC, net of start-up</th></tr></thead><tbody>` +
    D.countGroups.map(g => `<tr class="group"><td colspan="7">${{g.name}}</td></tr>` + g.systems.map(id => {{
      const c = D.counts[id];
      return `<tr class="${{isAq(id) ? "hl" : ""}}"><td>${{D.systems[id].label}}</td>${{D.benchmarks.map(b => `<td>${{fmtI(c[b])}}</td>`).join("")}}` +
        `<td>${{fmtI(c.null)}}</td><td>${{c.xgcc_net.toFixed(1)}}</td></tr>`;
    }}).join("")).join("") + `</tbody>`;
}}
</script>
"""
out.write_text(html)
print(f"wrote {out}")
