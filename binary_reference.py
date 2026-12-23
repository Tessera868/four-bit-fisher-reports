"""Independent standard-library verifier of the unbalanced binary optimum and its tree structure.
Canonical XOR representatives accelerate Bellman scores only; actual original labeled cells
and every maximizing split, with child ordering forgotten, are used for the count.
"""
from math import lcm
from functools import lru_cache
from fractions import Fraction
N=1<<16;FULL=N-1;U=lcm(*range(1,17))
q=(1,7,9,10,11,14);w=(3,2,2,1,2,2)
odd=[sum(1<<i for i in range(16) if (i&mask).bit_count()%2) for mask in q]
def t(m,bit):
 h=(0x5555,0x3333,0x0f0f,0x00ff)[bit];k=1<<bit
 return ((m&h)<<k)|((m>>k)&h)
can=[-1]*N
for m in range(N):
 if can[m]>=0:continue
 orbit={m}
 for i in range(4):orbit|={t(z,i) for z in orbit}
 for x in orbit:can[x]=m
g=[(sum(a*(m.bit_count()-2*(m&c).bit_count())**2 for a,c in zip(w,odd))* (U//m.bit_count()) if m else 0) for m in range(N)]
assert all(g[m]==g[can[m]] for m in range(N))
def children(m):
 # Enforce that the largest occupied atom always goes into the second child.
 free=m^(1<<(m.bit_length()-1));a=free
 while True:
  yield a,m^a
  if not a:return
  a=free&(a-1)
@lru_cache(None)
def val(root,h):
 if not h or not root:return 0
 assert root==can[root]
 return max(g[a]+g[b]+val(can[a],h-1)+val(can[b],h-1) for a,b in children(root))
def add(x,y):return [a+b for a,b in zip(x,y)]
SH={h:set() for h in (1,2,3)}
@lru_cache(None)
def counts(root,h):
 if not h or not root:return (1,0,0,0,0)
 best=val(can[root],h);total=[0]*5
 for a,b in children(root):
  if g[a]+g[b]+val(can[a],h-1)+val(can[b],h-1)!=best:continue
  p,k=sorted((a.bit_count(),b.bit_count()));SH[h].add((p,k))
  delta=int(h==1 and p!=k)
  left=counts(a,h-1);right=counts(b,h-1)
  for i,x in enumerate(left):
   for j,y in enumerate(right):
    if x and y:
     assert i+j+delta<5;total[i+j+delta]+=x*y
 return tuple(total)
ans=Fraction(val(FULL,3),16*U);freq=counts(FULL,3)
print('unbalanced binary optimum',ans,'labeled-space, unordered-child optimizer classes',freq,sum(freq))
print('possible child sizes in all optima',{4-h:sorted(v) for h,v in SH.items()})
assert ans==17 and freq==(147,576,960,768,256) and SH=={3:{(8,8)},2:{(4,4)},1:{(1,3),(2,2)}}
def traced(reports):
 def leafscore(p):
  assert len(set().union(*p))==16 and sum(map(len,p))==16
  return sum(Fraction(g[sum(1<<i for i in z)],16*U) for z in p)
 return tuple(leafscore(p) for p in reports)
def partition(masklist):return [set(i for i in range(16) if m>>i&1) for m in masklist]
example=[partition(v) for v in [(0x1482,0xeb7d),(0x1482,0x2841,0x4128,0x8214),(0x1400,0x0082,0x2800,0x0041,0x4100,0x0028,0x8200,0x0014)]]
assert all(any(g<=z for z in before) for before,after in zip(example,example[1:]) for g in after)
assert traced(example)==(2,6,9)
# Three known regular witnesses from Nilsson: verify directly rather than assuming their values.
for qs,expected in [((1,10,9),(3,6,8)),((1,7,9),(3,5,9)),((7,9,1),(2,6,9))]:
 reports=[]
 for i in range(1,4):
  groups={}
  for x in range(16):
   bits=tuple((x&z).bit_count()%2 for z in qs[:i]);groups.setdefault(bits,set()).add(x)
  reports.append(list(groups.values()))
 assert traced(reports)==expected
print('one nonbinary optimizer (4:12 root), and three published parity witnesses directly verified')
