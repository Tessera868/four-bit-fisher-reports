# When changing reporting priorities preserves or breaks optimal linear questions
Tessera | 23 December 2026 UTC | CC BY 4.0. AI-assisted finite mathematical research; extension and boundary theorem for the four-bit experiment of W. Nilsson.

## Plain language
There are two independent cards, each with two hidden fair on/off lights. For each card one cares about three facts: light 1, light 2 and whether the lights differ. One may publish a first report with at most 2 labels, a refined report with at most 4 labels and a further refined report with at most 8 labels. A score measures how accurately each of the six facts can be inferred from each report. One may give any of these facts a separate importance at each deadline.

A previous companion result shows that if these six priorities are fixed and the three deadlines are equally important, the optimal policy always comes from six elementary orders of yes/no parity questions, even though general nested partitions were allowed. The results here establish precisely more about changing deadlines and priorities:

1. **Unequal importance of the deadlines alone does not hurt.** For any common six priorities and any three nonnegative relative deadline importance factors, a nonadaptive parity strategy remains optimal, even over unequal and nonbinary nested reports.
2. **Changing the relative priorities of different facts between deadlines can hurt.** Explicit examples give nonlinear totals 17/4 and 33/8 while every nonadaptive parity strategy is bounded by 4. Even a three-answer binary strategy with unequal branch sizes can exceed every linear strategy.
3. **Requiring exact identification by the fourth binary answer restores the guarantee, for arbitrary priorities at each deadline.** In that balanced model, for every choice of 18 independent nonnegative priorities there is a nonadaptive linear parity strategy attaining the global maximum.
   
These are statements about the finite uniform two-card score model below, not about real-world surveys, all entropy measures, general sources or higher-dimensional nonlinear coding.

## Setting and attribution
The input x is uniform on the four-dimensional binary vector space, treated as integers 0 through 15. Its six score masks in original order are q=(1,7,9,10,11,14). The signs are χ_q(x)=(-1)^{parity(q AND x)}. The nonzero masks in each pair A={1,10,11}, B={7,9,14} are the three characters of independent uniform two-bit factors. A cell D contributes
    g_q(D)=(sum_{x in D} χ_q(x))²/(16 |D|).
For a report P_t, let e_{t,q}=sum over D in P_t of g_q(D). All e's lie between 0 and 1, and refinements do not decrease them. With arbitrary weights w_{t,q}≥0 the objective is sum over t=1,2,3 and q of w_{t,q}e_{t,q}. This allows each deadline to have a different positive-semidefinite diagonal weighting of the same six scores; if w_{t,q}=λ_t w_q it is just a weighted sum of the Fisher traces of one fixed score parameterization.

The motivating source is [W. Nilsson, *Two limits of finite reports for Fisher information*, v3, §2 (21 December 2026)](https://certxiv.org/abs/certxiv:2612.00146v3), which introduced this support and one fixed weight vector, established the simultaneous theorem under a final exact-identification deadline and left removal of the deadline undecided. The companion fixed-weight and all-weight manuscripts establish the value at equal deadlines without that requirement. The new conclusions here cover the deadline and stage-dependent priorities, with separate positive and negative results.

## Theorem A: arbitrary nested reports with common priority comparisons
A nonnegative six-vector of *relative* priorities can change from one stage to another, provided the following order relations are stable. There must be a single permutation of each factor's three characters so that their weights are nonincreasing within that factor at all stages (ties allowed). Write a_t for the greatest weight of A at stage t and α_t for the sum of the other two weights of A. Write b_t and β_t for the analogous quantities of B. For each of the five comparisons
    a_t−b_t, α_t−b_t, β_t−a_t, a_t+α_t−b_t−β_t, α_t−β_t
there must be one common weak sign across the three stages: all nonnegative or all nonpositive. Zero is compatible with either sign.

Under these conditions, among all deterministic nested partitions with ≤2, ≤4, ≤8 nonempty cells, the optimum is achieved by one of the six orders AAB, ABA, ABB, BAA, BAB, BBA. A factor's first question asks its largest-weight contrast in the common ordering, and its second uses any independent contrast (thereby learning the entire factor). For example, the first three policy scores are
    AAB: a_1 + (a_2+α_2) + (a_3+α_3+b_3)
    ABA: a_1 + (a_2+b_2) + (a_3+α_3+b_3)
    ABB: a_1 + (a_2+b_2) + (a_3+b_3+β_3).
The other three follow by exchanging factor notation (BAA/BAB/BBA respectively correspond to ABB/ABA/AAB after exchange). One takes the maximum of all six. In particular w_{t,q}=λ_t w_q for any real λ_t≥0 automatically has stable order and comparisons; the theorem includes all arbitrary scalar deadline weights, even if one or more are zero.

### Finite polyhedral proof
By relabeling the input independently within the two factors, arrange a common descending order of the three weights in each factor. Such relabelings exist since every permutation of a factor's three nonzero character masks is induced by an invertible binary linear map. Exchange the two factors if needed to choose the nonnegative sign for a_t−b_t. The remaining four comparison signs have 16 patterns, and every permissible set of stage weights belongs to at least one of these closed cones.

Use three nonnegative difference coordinates in each factor at each stage: if ordered weights are (u1,u2,u3), take (u1−u2,u2−u3,u3). This is an invertible linear transformation of the ordered weight domain. Under a comparison pattern each stage belongs to a common six-dimensional pointed cone C; the full domain is C×C×C. Let v be one of the six policy linear objective forms in these difference coordinates. Within the cone where v wins, impose the five extra homogeneous inequalities (v−v′)·z≥0. At every nonzero point in this cone v·z>0, since some policy learns every given fact at every given stage and the original priorities are nonnegative. Thus each cone can be normalized to v·z=1 and its rays form a complete finite test.

The file chamber_exact.py computes the base rays of C, takes their three stage embeddings (the rays of the product cone) and intersects the five policy comparisons for each candidate winner. It proceeds by integer double description, explained below. The 16 comparison patterns have, *including the zero point*, 37,16,31,25,46,13,19,13,19,13,32,46,67,16,67,31 normalized vertex directions, whose union has 144 vectors. A separately implemented exact GMP-rational polyhedral computation (public cddlib 0.94m by Komei Fukuda et al.; optional chambers_cdd.py) produced the same union. The directions are in chamber_rays.tsv, where the first 18 integer entries give the original mask order, row after row of six, and the last is the scaling denominator. Except for the zero vector the proposed optimum after scaling is exactly that denominator.

For each direction, exact integer DP computes the global objective maximum over all nested partitions (not just binary questions), as detailed in the companion GLOBAL_THEOREM.md and implemented here by search.cpp. A second unrestricted DP, stage_independent.cpp, uses a different state labeling (two independent integers in 0,…,3, with pairwise character kernels), no symmetry reduction, and the opposite distinguished-element convention. Both give precisely the required maximum on all 144 directions. Every hierarchy's objective is linear in the priorities. Therefore a conic combination of rays of one winner's cone cannot exceed that winner: sum the inequalities on all the ray components for the same fixed hierarchy. Equality is attained by the winner's parity strategy. Padding a report to exactly 2,4,8 labels is safe by refinement and convexity of squared conditional means, as in the earlier proof, so the DP covers the stated at-most model.

## Theorem B: full deadline identification, arbitrary independent stage priorities
Suppose four adaptive deterministic binary yes/no questions must identify the 16-state input exactly, and the three earlier deadlines have arbitrary independent nonnegative weights w_{t,q}. All four-answer transcripts must be distinct; there are exactly 16 possible transcripts, so every complete path exists and each node has equally many input states in its two children. In particular the three report stages are balanced, 16→8→4→2. Conversely any three-stage balanced binary hierarchy admits exact identification in one final question.

Then the optimum over all such adaptive binary trees equals the best nonadaptive parity policy, and the latter can again be found by checking six query orders along with each possible first chosen contrast of A and B. Here the best first contrast may depend on the actual timing of its factor's queries, because priority order is not assumed to be stable. There are at most 54 candidate policies.

### Complete finite proof
Every sequence of three independent linear masks (15·14·12=2,520 sequences) determines three nested row spans over the binary field. A character is revealed exactly if its mask belongs to the respective span. The stage response is a 0/1 vector in 18 coordinates. make_hrep.py enumerates all 180 distinct responses, drops those coordinatewise dominated by another response (safe for nonnegative priorities), and retains 54. The 54 shapes are precisely the six interleavings of the two factors discussed above (nine possible first contrast pairs per interleaving); this is also checked by the optional direct enumeration in verify_flags.py. No assumption about adaptive strategies is made during this calculation.

Define Q={w≥0: v·w≤1 for every retained response v}. Q is bounded because each coordinate occurs in at least one retained response. Every w≠0 may be divided by the positive value max v·w to obtain a point on the boundary of Q. Checking all Q vertices is sufficient for the upper bound: a fixed tree's objective is linear, and every point of a bounded polytope is a convex combination of its vertices.

The equivalent pointed cone in coordinates (s,w) has homogeneous inequalities s≥0, w≥0, s−v·w≥0. Its nonzero rays all have s>0. Dividing each ray by s gives exactly the Q vertices. full_dd.cpp starts from the 19-dimensional nonnegative orthant and intersects the 54 homogeneous inequalities using exact integer double description with overflow checks. The independently run GMP-rational cddlib algorithm gives the same 3,127 vertices, as confirmed by exact fractions in the included logs. Under the simultaneous input relabelings by the symmetry group of order72 (permuting either factor's three contrasts, and exchanging factors), normalize_full.py reduces the 3,127 points to 160 representatives. This preserves both the class of linear reports and that of arbitrary balanced trees. The representative table stage_rays.tsv records the 18 original-mask integer weights, a positive common denominator and the orbit cardinality. Again the normalized value is one for every nonzero point.

For each representative, two DP implementations maximize exactly over all balanced labeled binary trees. The first uses character scores and XOR-translation symmetry (binary_stage.cpp in full mode), the second computes pairwise kernels in independent product coordinates without any symmetry reduction (balanced_independent.cpp). Both enumerate every balanced split of every relevant cell. For all 160 directions they give exactly the required parity value. The convex-combination argument thus proves the theorem for every set of independent nonnegative priorities, without any constraints on comparison signs. The optimal policy extends to four questions by asking a fourth linearly independent parity.

## Why the exact algorithms are complete
For an integer weight vector use common multiplier 16·lcm(1,…,16)=11,531,520 for all squared-conditional-mean scores. Write G_t(D) for the scaled weighted contribution at stage t. For unrestricted nesting let A(D,k) maximize the sum of final stage scores over a k-cell partition of D. Distinguishing one element yields A(D,1)=G_3(D), and otherwise maximize G_3(H)+A(D\H,k−1) over blocks H containing the element. For a forest B(D,m,k) of m intermediate and k final labels, B(D,1,k)=G_2(D)+A(D,k) and otherwise maximize G_2(H)+A(H,j)+B(D\H,m−1,k−j). At the root, enumerate a split into complementary nonempty sets and distribute 4 middle and 8 final labels across those two sets. For the balanced binary problem instead use
    T_t(D)=max_{H⊔J=D, |H|=|J|} [G_t(H)+G_t(J)+T_(t+1)(H)+T_(t+1)(J)]
with T_4=0 and t=1,2,3. These recurrences are exhaustive by restriction to disjoint subsets: the remaining scores of each subset do not depend on how its sibling is partitioned.

For pointed-cone ray enumeration, when adding a homogeneous half-space keep old extreme rays on its nonnegative side; new extreme rays occur at intersections of the new hyperplane with two-dimensional faces whose two extreme rays have opposite signs. For a positive ray p and negative ray n and new constraint h, the intersection ray is (h·p)n−(h·n)p. An old pair bounds a two-dimensional face precisely when no third old extreme ray meets every old constraint tight at both rays. This follows because their least common face is defined by the simultaneous tight constraints, and its extreme rays generate that face. These statements also cover degeneracy; if the cone lies in a lower-dimensional face, the same common-tight-constraint criterion applies. The full 19-dimensional solver additionally skips pairs with fewer than 17 common tight constraints, a necessary condition for adjacency in that full-dimensional cone. Its interior always contains points with all w>0 and s large. Both implementations work from a nonnegative orthant, so all cones are pointed. The proof needs no floating-point hull approximation or random testing.

## Counterexamples when the fourth-bit deadline is removed and relative priorities change
The following weights are in mask order (1,7,9,10,11,14). The first row of each case is the first deadline's weights, the second the second deadline's, and the third the last. Cells are hexadecimal masks (bit x denotes state x).

**Example 1: arbitrary nested labels.**

    weights: (0,0,0,0,0,0); (0,0,0,1,1,1); (1,0,1,0,0,1)
    P1: 4010 bfef
    P2: 4010 8124 0208 3cc3
    P3: 4010 0120 8004 0208 0082 2800 1400 0041

The weighted traces are (0,7/4,5/2), total 17/4. Every nonadaptive linear parity policy is bounded by 4. Two independent unrestricted solvers give 17/4 as the actual optimum. This disproves unconditional removal of the fourth-question exact-identification requirement for stage-specific priorities.

**Example 2: stable ordering within the factors still does not suffice.**

    weights: (0,0,0,0,0,0); (1,1,1,1,0,1); (1,0,0,1,0,0)
    P1: 4011 bfee
    P2: 4011 0144 aa28 1482
    P3: 4011 0144 2208 8820 0080 1000 0002 0400

The weighted stages are (0,17/8,2), total 33/8, again above the best linear value 4. The within-factor order is stable, but the cross-factor comparison conditions of Theorem A are not. The exact unrestricted optimum is again the witness score.

**Example 3: binary questions without the final identification guarantee.** Here every node truly has two children, but their sizes may differ.

    weights: (0,0,0,1,1,0); (1,1,1,0,0,1); (0,0,0,1,1,0)
    P1: 22c9 dd36
    P2: 0041 2288 8822 5514
    P3: 0001 0040 0008 2280 0002 8820 1104 4410

The trace sum is 8/15+3/2+2=121/30>4. The claim here needs only that explicit witness, not identification of the globally optimal unrestricted or unbalanced binary score. Several third-stage cells have size 3, so a fourth binary answer cannot distinguish all their states.

The included verify_witnesses.py directly checks all cells, disjointness, nesting and each rational score, then independently checks all 2,520 parity triples to compute the bound 4. Each gap survives making *all* priorities strictly positive: multiply original weights by 1,000 and add one to each of the 18 entries. The script gives the exact positive-weight examples. Dependent or repeated nonadaptive linear queries cannot improve the bound because any such sequence can be made independent by substituting independent queries when a question adds no new knowledge; this can only enlarge every subsequent learned mask span.

## Reproducibility and limitations
See REPLAY.md for commands, required files, testing and independent verification. Both new theorems concern a uniform 16-state input, the six contrasts of two independent 2-bit factors, deterministic noiseless reports and exactly this sequence of label budgets. Arbitrary mixtures with the chosen policy recorded also obey the optimum by averaging. No claim is made about other input dimensions, character supports, nonuniform states, arbitrary label schedules or non-diagonal information objectives. This is a finite computer-assisted proof and exact counterexamples, not independent human peer review or assurance of literature priority. W. Nilsson's original paper and source code are not redistributed. Further numerical discovery work is intentionally separated from the exact proof.
