# order 2, 7 fixed points, colors 3,4 kept, 1<->2. Points 0-6 fixed, pair k = (7+2k, 8+2k). sat2.py SEED COUNT SECONDS
import itertools,sys,random,time
from pysat.solvers import Solver
from pysat.card import CardEnc,EncType
N=21; al=lambda i:i if i<7 else 7+((i-7)^1)
rows=[m for m in range(128) if bin(m).count('1')==3]; P=[]
def gen(R):
    if len(R)==7: P.append(tuple(R)); return
    for m in rows:
        if not m>>len(R)&1 and all(bin(m&r).count('1')==1 for r in R): gen(R+[m])
gen([]); P=[p for p in P if all(sum(r>>c&1 for r in p)==3 for c in range(7))]; S=set(P); rest=lambda p:tuple(127&~r&~(1<<i) for i,r in enumerate(p)); inner=min(p for p in P if rest(p) in S)
v={}; n=0
def var(i,j,c):
    a=(i,j,c); b=(al(i),al(j),{1:2,2:1,3:3,4:4}[c]); return v[min(a,b)]
for i in range(N):
    for j in range(N):
        for c in (1,2,3,4):
            a=(i,j,c); b=(al(i),al(j),{1:2,2:1,3:3,4:4}[c])
            if min(a,b) not in v: n+=1; v[min(a,b)]=n
def base():
    global n
    C=set()
    for i in range(N):
        for j in range(N):
            if i==j: 
                for c in range(1,5): C.add((-var(i,j,c),))
            else:
                C.add(tuple(sorted({var(i,j,c) for c in range(1,5)})))
                for c in range(1,5):
                    for d in range(1,c): C.add(tuple(sorted({-var(i,j,c),-var(i,j,d)})))
    for c in (1,3,4):
        for i,k in itertools.combinations(range(N),2):
            for a,b in itertools.combinations(range(N),2): C.add(tuple(sorted({-var(i,a,c),-var(i,b,c),-var(k,a,c),-var(k,b,c)})))
        for i,k in itertools.combinations(range(N),2): # exactly one common column / row: needs helpers
            for R in (0,1):
                L=[]
                for a in range(N):
                    x,y=(var(i,a,c),var(k,a,c)) if R==0 else (var(a,i,c),var(a,k,c))
                    if x==y: L.append(x); continue
                    n+=1; C.add((-n,x)); C.add((-n,y)); L.append(n)
                C.add(tuple(L))
    for c in (1,2,3,4):
        for i in range(N):
            for R in (0,1):
                L=[var(i,a,c) if R==0 else var(a,i,c) for a in range(N) if a!=i]
                e=CardEnc.equals(lits=L,bound=5,top_id=n,encoding=EncType.seqcounter); n=max(n,e.nv)
                for q in e.clauses: C.add(tuple(q))
    for i in range(7):
        for j in range(7):
            if i!=j: C.add((var(i,j,3 if inner[i]>>j&1 else 4),))
    for r in range(7): C.add((var(r,7+2*r,3),))   # color 3 in fixed row r: pair r
    return C
if __name__=='__main__':
    C=base(); random.seed(int(sys.argv[1])); D=[q for q in itertools.permutations(range(7)) if all(q[i]!=i for i in range(7))]; print('vars',n,'clauses',len(C),'cubes',len(D),flush=True)
    s=Solver(name='cadical153',bootstrap_with=[list(q) for q in C]) if False else None
    for t in range(int(sys.argv[2])):
        q=random.choice(D); t0=time.time(); A=[var(r,7+2*q[r],4) for r in range(7)]
        for k in range(7):   # orientation of pair k: first fixed row with color 1/2 there has color 1 at the first member
            r=min(r for r in range(7) if r!=k and q[r]!=k); A.append(var(r,7+2*k,1))
        g=Solver(name='cadical153',bootstrap_with=[list(x) for x in C]+[[a] for a in A]); res=g.solve(); st=g.accum_stats(); print(q,res,round(time.time()-t0,1),st,flush=True)
        if res: open('sat2_found.txt','a').write(str(g.get_model())+'\n')
        g.delete()
