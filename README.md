# Erdős Problem #79 — exact counts of minimal dense obstructions, v ≤ 8

**Finite partial advance only.** This package does not solve Erdős
Problem #79, does not give an explicit minimally non-Ramsey-size-linear
graph other than K4, and is not prize-eligible.

## Problem and prior work (declared)

G is Ramsey size-linear if R(G,H) = O_G(e(H)) for every graph H with no
isolated vertices. Erdős–Faudree–Rousseau–Schelp (1993) observed K4 is
not Ramsey size-linear but every proper subgraph is, and asked whether
there are infinitely many such graphs. Wigderson (arXiv:2409.05931,
2024; Eur. J. Combin. 128 (2025) 104175) proved there are infinitely
many, non-constructively; an explicit example other than K4 remains
unknown (his Open Problem 5). Two facts from that literature are used
only as motivation: (i) e(G) ≥ 2v(G)−2 implies G is not Ramsey
size-linear (EFRS, Corollary 1, quoted as Lemma 3 by Wigderson);
(ii) whether every graph with e(S) ≤ 2|S|−3 for all subsets S is Ramsey
size-linear is Erdős Problem #566, open in general. Unrefereed 2026
preprints located in the novelty check (Preprints.org 202609.2254,
Sep 2026, claiming every K4-minor-free graph is Ramsey size-linear and
reducing #566 open cases on ≤8 vertices to 49 minimal graphs;
202611.0216, Nov 2026) are declared here and **not used**: no claim
below depends on them, and the enumeration below is a different,
purely density-based classification.

## Finite shadow and exact result

Call G a *minimal dense obstruction* if v(G) ≥ 4, e(G) = 2v(G)−2
(so G is not Ramsey size-linear by (i)), and every proper subset
S ⊂ V(G) with |S| ≥ 2 spans e(S) ≤ 2|S|−3 edges. Then every proper
subgraph of G satisfies the density hypothesis of #566; G would be
minimally non-Ramsey-size-linear if #566 held for all its proper
subgraphs, which is **not** claimed. Note e(G)=2v−2 is forced: if
e(G) ≥ 2v−1, deleting one edge gives a proper subgraph violating the
density bound; also minimum degree ≥ 3 is forced by deleting a vertex.

Exact labelled counts (vertices labelled 0..v−1), `data.csv`:

| v | e=2v−2 | labelled count | girth 3 | girth 4 |
|---|--------|---------------:|--------:|--------:|
| 4 | 6  | 1       | 1       | 0    |
| 5 | 8  | 15      | 15      | 0    |
| 6 | 10 | 537     | 537     | 0    |
| 7 | 12 | 30275   | 30240   | 35   |
| 8 | 14 | 2514060 | 2511540 | 2520 |

In particular no minimal dense obstruction on v ≤ 6 has girth ≥ 4,
and the first girth-4 examples occur at v=7 (35 labelled graphs).
No girth ≥ 5 example occurs for v ≤ 8. Counts are labelled; no
unlabelled (up to isomorphism) count is claimed.

## Novelty check (2026-12-26)

Checked before computing: erdosproblems.com/79 statement and status
(via indexed copies; board at erdosproblemaday.com dated 2026-12-26
lists #79 PROVED, no December 2026 finite-enumeration submission
located); Wigderson's paper (explicit example other than K4 open);
Zenodo/DataCite and web search for December 2026 claims on #79
(the two unrefereed preprints above located and declared; no exact
labelled-count table located); OEIS search by the terms
1, 15, 537, 30275 and by description (no matching sequence located,
hence no b-file/Links match could be checked — this limitation is
declared). Absence of a located source is not proof none exists;
no priority claim is made. This problem is not untouched in
substance: it was solved non-constructively in 2024/2025.

## Method and verification (adversarial)

- `enum79.c`: backtracking over edges in lexicographic order with
  subset-density pruning (partial edge count inside every proper
  S, |S|≥2, never exceeds 2|S|−3) and minimum-degree feasibility
  pruning; girth by BFS from every vertex.
- `enum79b.c`: independent second implementation — Gosper's-hack
  iteration over all C(v(v−1)/2, 2v−2) edge subsets, degree and
  subset-density checks by bitmask popcounts at the leaf. It
  reproduces every labelled count v=4..8.
- `verify_independent.py`: third implementation in pure Python
  (itertools.combinations + definition-level checks) reproducing
  counts and girth distributions for v ≤ 7, with negative controls
  (K4 accepted; K4 minus an edge rejected; a v=5, e=8 graph
  containing a K4 rejected by the subset-density condition).
- `./run.sh` runs all three (nice -n 10), then `sha256sum -c`.
  Clean-copy run: PASS (see logs in the batch record; run.sh is
  self-contained).

## Authorship and disclosure

- Author / submitter: David Balsa <davidbp87@gmail.com>
- Publication consent: yes
- AI disclosure: produced with AI assistance, Muse (Meta) Spark 1.3.
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

## Correction / citation (reviewer note, Erdős Problem a Day review, 2026-12-27, submission h784wm: VERIFIED)

The "minimal dense obstructions" counted above are the spanning
circuits of the planar rigidity (Laman) matroid; Berg–Jordán (2003)
gives their structure (reviewer, 2026-12-27). That literature must be
checked for counts before these numbers are presented as new, and no
priority over the rigidity-matroid literature is claimed here; the
counts stand as an exact labelled enumeration. Still finite/partial,
no prize.
