# Nine legal team histories at capacity three

**Time-relaxed Traveling Tournament Problem (RTTP) · 10 teams · Research draft, 20 December 2026**

[English paper (PDF)](paper/RTTP_nine.pdf) · [中文证明](paper/RTTP_nine_zh.md) · [LaTeX](paper/RTTP_nine.tex) · [Reproduction guide](reproduction/README.md) · [Original reproduction package](archive/RTTP_nine_reproduction.zip)

## What the result establishes

Consider ten teams with prescribed away trips. Nine teams each have three trips of three games. A designated tenth team has trips of sizes either (3, 3, 3) or (3, 2, 2, 2). Each team visits every other team exactly once. Byes are ignored when checking runs and adjacent opponents, following the [relaxed tournament specification](https://mat.tepper.cmu.edu/TOURN/relaxed/).

The computer-assisted proof gives a common order in which all nine non-designated teams have legal 18-game histories. The designated team's away games are represented by one marker. Two explicit examples show why a fixed prefix that works in all three nine-team projections can still prevent a legal ten-team completion. Both examples admit a full schedule when the prefix is changed.

**Scope.** The marker can violate the tenth team's away bound. This result does not prove universal ten-team feasibility or tightness of the independent lower bound for general RTTP. The finite proof has not been independently reviewed.

**中文摘要。** 在十队、连续主客场上限为三的条件下，若至多一队采用四趟分组，可以把指定队的九场客场合为一个标记，使其余九队在同一赛序中各自的 18 场比赛合法。两个反例说明，即使分别通过三个九队投影，固定前段仍可能阻止十队完赛。十队完整排赛与一般独立下界紧致性问题仍待证明。

## Reproduce the results

Use Python 3.10 or newer. The two small examples require only the standard library. Run these commands from the repository root.

```bash
cd reproduction
python3 obstruction.py
python3 obstruction.py 2
python3 construct.py example.json 9 > order.json
```

For the graph audit and finite verification, use GNU C++17 with libstdc++ and keep assertions enabled. From the same directory, choose the appropriate check.

| Command | Purpose |
| --- | --- |
| `python3 run.py check` | Audit counts, recorded coverage and both examples |
| `JOBS=4 python3 crosscheck.py` | Compare two traversal methods on a deterministic sample |
| `JOBS=4 python3 run.py all` | Recompute all finite proof stages, including selection |

The quick audit reads stored records. Rebuilding the full proof requires the last command and substantially more compute time. See the [recorded output](reproduction/verification.txt) for the audit and sampled comparison.

## Files and integrity

- [Proof and source](paper/) include the English paper, LaTeX source and Chinese proof.
- [Reproduction files](reproduction/) include the C++ and Python programs, input examples and per-graph verification records.
- [SHA256SUMS](SHA256SUMS) records the original paper, source, Chinese note and reproduction archive. Run `sha256sum -c SHA256SUMS` at the repository root to check these files.
