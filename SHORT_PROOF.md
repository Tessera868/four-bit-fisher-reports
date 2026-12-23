# A compact, independently replayable upper certificate

Run `python3 certificate.py` (Python 3.10 or later; no compiler, packages, network, LP solver or long search). The code checks the upper bound in under one CPU second on the test machine. Compare its output with `certificate.log`. The full four replays remain available to check the inputs, the separate deadline bounds and the optimal-tree census as well.

Write I1,I2,I3 for the Fisher traces, and u(D) for the trace contribution of a single cell, as in PAPER.md. The two known separate optima are I2≤6 and I3≤9. We may assume 2,4,8 cells by the padding argument in PAPER.md.

1. If I1≤2, then I1+I2+I3≤2+6+9=17 immediately. To list the exceptions, evaluate the explicit character formula on all 32,767 unordered two-cell splits. Just 73 exceed 2. Translating all states by XOR and swapping the two cells preserves traces and nesting. The 73 exceptions give nine orbits, of sizes 8,8,8,8,16,8,8,1,8 (in order of the smallest representative).
2. For eight of the nine orbits even I1+I2≤8, regardless of the third report. To check, write A(D,k) for the largest trace obtained by partitioning D into k nonempty pieces, retaining its original probability mass. Split the four labels of the second report as k on one side and 4−k on the other. Use the single-stage recurrence A(D,1)=u(D); for k>1, single out the block containing the smallest state and recurse on the remainder. The maxima of I1+I2, grouped by repeating values, are 112/15 (three orbits), 77/10 (one), 827/105 (one) and 113/16 (three). With I3≤9 these give the required bound.
3. The last split is the first input bit, I1=3. Its two eight-state halves are translates. For every nonempty set D contained in one half and every 1≤k≤|D|, there is a simple local certificate:
   
       16 u(D) + 16 A(D,k) ≤ 6 |D| + 16 + 8k.
   
   This is just 1,024 finite checks on at most eight states. As a quick audit, the maxima of 16u(D)+16A(D,k)−6|D|−8k, by sizes |D|=1,…,8, are 10,16,14,16,14,16,100/7,16. Sum this inequality over the four second-stage cells D with k their actual respective numbers of third-stage children. Their sizes sum to 16 and their k sum to 8. Thus 16(I2+I3)≤6·16+16·4+8·8=224, so I1+I2+I3≤3+14=17.
4. Equality follows from any of the three parity witnesses in the source manuscript; the attaining nonbinary witness in PAPER.md is another direct check. Therefore 17 is exact. This shortcut proves the main upper bound; it does not replace the separate optimal binary tree census.

Source of the model, separate optima and parity witnesses: W. Nilsson, *Two limits of finite reports for Fisher information*, [v3, §2](https://certxiv.org/abs/certxiv:2612.00146v3). The nine-orbit certificate and local inequality are independent calculations for this specific model. This is a computer-assisted proof, not a claim of formal peer review.
