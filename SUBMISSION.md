# Submission — Erdős Problem #79 (finite partial advance)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-26
- Publication consent: yes
- AI disclosure: prepared with AI assistance (Muse (Meta) Spark 1.3).
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

Exact labelled counts of minimal dense obstructions (e=2v−2, every
proper subset S with |S|≥2 spanning ≤2|S|−3 edges) for v=4..8:
1, 15, 537, 30275, 2514060, with girth distributions in data.csv
(first girth-4 examples at v=7; none of girth ≥5 for v≤8).
Such a graph is not Ramsey size-linear by Erdős–Faudree–Rousseau–
Schelp; it is NOT claimed to be minimally non-Ramsey-size-linear,
and no explicit example other than K4 is claimed. #79 was already
solved non-constructively by Wigderson (2024/2025).

Claim, prior work and novelty check: see README.md.
Verification: `./run.sh` (two independent C enumerators, a third
pure-Python implementation for v≤7, negative controls).
This is a finite partial advance only; it does not solve Erdős
Problem #79 and no prize eligibility is claimed.

Repository: https://github.com/davidbp87-droid/erdos-79-minimal-dense-obstructions
