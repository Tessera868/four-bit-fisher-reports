# Census of all optimal unrestricted hierarchies

“In unrestricted” here means that a cell may have any number of children, subject to at most 2, 4, 8 report labels. The state labels are fixed; reordering siblings is not counted as a different hierarchy. There are precisely **7,151** optimal nested hierarchies:

| (I1, I2, I3) | Number |
|---|---:|
| (2,6,9) | 7 |
| (3,5,9) | 61 |
| (3,11/2,17/2) | 854 |
| (3,6,8) | 6,229 |

Only eight distinct initial splits occur. Four hierarchies begin with a 4:12 split and 7,147 with an 8:8 split. In particular the three parity witnesses reported in the source are not the only possible trace **profiles**: an intermediate half-integer profile occurs too. It is the midpoint of two known profiles, not an improvement of the optimal tradeoff.

**Why smaller numbers of labels are not omitted.** A one-cell first report has zero information and the remaining traces sum to at most 15. At an optimum the second and third traces cannot coincide, since I1≤3 and I2≤6 would then imply a total at most 15. Thus some second-stage cell has third-stage children with different score means; choosing one child whose conditional mean differs from the parent's strictly increases the second trace while preserving nesting. If the second report had fewer than four labels this would contradict optimality. Finally the sixteen scores are pairwise distinct: the character masks span the four-dimensional binary vector space. In a nonsingleton third-stage cell, some singleton therefore has score different from the cell mean. Isolating it strictly raises the third trace, so fewer than eight labels cannot be optimal.

**First census.** In `arbitrary_count.py`, I2≤6 and I3≤9 imply I1≥2 at equality. Computing the root score on the finite state space leaves 109 labeled root splits, 18 classes under translations and exchange of halves. On each root, optimize by the single- and two-stage recurrences from PAPER.md; carry both the maximum and its number of attaining hierarchies. On ties add multiplicities and on disjoint subcells multiply them. Retaining also the score of the middle partition yields the table.

**Independent census.** `direct_census.cpp` uses the source's pair values for scores instead of character sums, uses no translation reduction, and enumerates set partitions directly by adding the next state to an existing block or creating a new final block. Among 2,882,729 middle partitions considered for the 109 labeled root splits, just 452 satisfy I1+I2≥8. For these it enumerates the actual finest partitions separately inside each middle block, for every feasible allocation of eight labels. It gives the same total, first-stage sizes and profile counts. The 2,707 optimal binary hierarchies from PAPER.md form a proper subset.

Replay: `python3 arbitrary_count.py` or `g++ -std=c++17 -O2 direct_census.cpp -o direct_census && ./direct_census`. Reference outputs are included. The compact upper certificate is not dependent on either census.
