# general: n x n table, empty diagonal, colors 1..t, each a plane; symmetry: cell (i,j)->(a[i],a[j]) or, transposed, (i,j)->(a[j],a[i]); color c->g[c].
import itertools,sys,random,time
from pysat.solvers import Solver
from pysat.card import CardEnc,EncType
def cyc(n,f,p):
    return [i if i<f else f+(i-f)//p*p+((i-f)%p+1)%p for i in range(n)]
class Tab:
    def __init__(s,n,k,t,a,g,transposed=False,exact=True,diag=True):
        s.N,s.k,s.t,s.a,s.g,s.tr=n,k,t,a,g,transposed; s.v={}; s.n=0; s.C=set()
        for i in range(n):
            for j in range(n):
                for c in range(1,t+1):
                    if (i,j,c) in s.v: continue
                    s.n+=1; x=(i,j,c)
                    while x not in s.v: s.v[x]=s.n; x=s.img(x)
        s.x=lambda i,j,c:s.v[i,j,c]; N=n
        reps=[]; seen=set()
        for c in range(1,t+1):
            if c not in seen: reps.append(c); d=c
            while d not in seen: seen.add(d); d=g[d]
        s.reps=reps
        for i in range(N):
            for j in range(N):
                if i==j and diag:
                    for c in range(1,t+1): s.add(-s.x(i,j,c))
                elif i!=j or not diag:
                    if t*k==N-1 and diag: s.add(*[s.x(i,j,c) for c in range(1,t+1)])
                    for c,d in itertools.combinations(range(1,t+1),2): s.add(-s.x(i,j,c),-s.x(i,j,d))
        for c in reps:
            for i,h in itertools.combinations(range(N),2):
                for p,q in itertools.combinations(range(N),2): s.add(-s.x(i,p,c),-s.x(i,q,c),-s.x(h,p,c),-s.x(h,q,c))
                for R in (0,1):
                    L=[]
                    for p in range(N):
                        x,y=(s.x(i,p,c),s.x(h,p,c)) if R==0 else (s.x(p,i,c),s.x(p,h,c))
                        if x==y: L.append(x); continue
                        s.n+=1; s.add(-s.n,x); s.add(-s.n,y); L.append(s.n)
                    s.add(*L)
        for c in range(1,t+1):
            for i in range(N):
                for R in (0,1):
                    L=[s.x(i,p,c) if R==0 else s.x(p,i,c) for p in range(N)]
                    e=CardEnc.equals(lits=L,bound=k,top_id=s.n,encoding=EncType.seqcounter); s.n=max(s.n,e.nv)
                    for q in e.clauses: s.add(*q)
    def img(s,x):
        i,j,c=x; return (s.a[j],s.a[i],s.g[c]) if s.tr else (s.a[i],s.a[j],s.g[c])
    def add(s,*L):
        L=set(L)
        if not any(-x in L for x in L): s.C.add(tuple(sorted(L)))
    def solve(s,extra=(),name='cadical153'):
        g=Solver(name=name,bootstrap_with=[list(q) for q in s.C]+[list(q) for q in extra]); t0=time.time(); r=g.solve(); T=None
        if r: m=set(x for x in g.get_model() if x>0); T=[[next((c for c in range(1,s.t+1) if s.x(i,j,c) in m),0) for j in range(s.N)] for i in range(s.N)]
        st=g.accum_stats(); g.delete(); return r,T,round(time.time()-t0,1),st
def check(T,k,t):
    n=len(T)
    for c in range(1,t+1):
        R=[{j for j in range(n) if r[j]==c} for r in T]
        if any(len(r)!=k for r in R) or any(len(x&y)!=1 for x,y in itertools.combinations(R,2)): return False
    return True
if __name__=='__main__':
    n,k,t,f,p,tr=map(int,sys.argv[1:7]); g=dict(zip(range(1,t+1),map(int,sys.argv[7].split(',')))); B=Tab(n,k,t,cyc(n,f,p),g,bool(tr)); r,T,sec,st=B.solve(); print(sys.argv[1:],'vars',B.n,'clauses',len(B.C),'->',r,sec,'s',st,'check',check(T,k,t) if T else '',flush=True)
    if T: open('satgen_found.txt','a').write(' '.join(sys.argv[1:])+'\n'+'\n'.join(' '.join(map(str,r)) for r in T)+'\n\n')
