# the whole kind (7 fixed points, 1<->2) at once; and a control without color 4 being a plane
import sat2,time,sys
from sat2 import *
C=base(); 
D=[q for q in itertools.permutations(range(7)) if all(q[i]!=i for i in range(7))]
def go(cl,extra):
    g=Solver(name='cadical153',bootstrap_with=[list(x) for x in cl]+extra); t=time.time(); r=g.solve(); return r,round(time.time()-t,1),g.accum_stats(),g
orient=[]  # the first fixed row r with color 1 or 2 at (r,pair k) has color 1 at its first member
for k in range(7):
    R=[r for r in range(7) if r!=k][:2]; orient+=[[-var(R[0],7+2*k,2)],[var(R[0],7+2*k,1),var(R[0],7+2*k,3),var(R[0],7+2*k,4)]]  # first row: not color 2 at first member
r=go(C,orient); print('all at once:',r[:3],flush=True)
