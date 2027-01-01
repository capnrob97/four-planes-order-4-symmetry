# Claude's own count (held back): matchings commuting with h, good ones, classes (orbit count by Burnside over the normalizer)
import itertools,sys
def run(n,D):
    k=len(D); L=[frozenset((j+d)%n for d in D) for j in range(n)]; idx={l:i for i,l in enumerate(L)}; join={}
    for i,l in enumerate(L):
        for a in l:
            for b in l:
                if a!=b: join[a,b]=i
    def ext(im): # im: dict from 4 points; close under joins/meets
        P=dict(im); Q={}
        ch=True
        while ch:
            ch=False
            ps=list(P)
            for a in ps:
                for b in ps:
                    if a<b:
                        l=join[a,b]
                        if P[a]==P[b]: return None
                        m=join[P[a],P[b]]
                        if l not in Q: Q[l]=m; ch=True
                        elif Q[l]!=m: return None
            qs=list(Q)
            for a in qs:
                for b in qs:
                    if a<b:
                        p,=L[a]&L[b]
                        if Q[a]==Q[b]: return None
                        r,=L[Q[a]]&L[Q[b]]
                        if p not in P: P[p]=r; ch=True
                        elif P[p]!=r: return None
        return P
    frame=None
    for c in itertools.combinations(range(n),4):
        if all(len(set(x)&l)<3 for x in [c] for l in L): frame=c; break
    # closure from a frame gives only the prime subplane for order 4: add one more point on a line of the frame
    import itertools as it
    G=[]; base=ext({p:p for p in frame}); extra=None
    if len(base)<n: extra=min(p for p in L[join[frame[0],frame[1]]] if p not in base)
    for c in it.permutations(range(n),4):
        if any(len(set(c)&l)>2 for l in L): continue
        im=dict(zip(frame,c))
        for e in ([None] if extra is None else [p for p in L[join[c[0],c[1]]] if p not in c]):
            j=dict(im); 
            if e is not None: j[extra]=e
            P=ext(j)
            if P and len(P)==n and len(set(P.values()))==n: G.append(tuple(P[i] for i in range(n)))
    G=list(set(G)); print('n',n,'symmetries',len(G))
    line=lambda u:tuple(idx[frozenset(u[x] for x in l)] for l in L)
    seen=set(); inv=lambda u:tuple(sorted(range(n),key=lambda i:u[i])); mul=lambda a,b:tuple(a[b[i]] for i in range(n)); e=tuple(range(n))
    o3={}
    for u in G:
        if u!=e and mul(u,mul(u,u))==e: o3.setdefault(sum(u[i]==i for i in range(n)),u)
    from functools import lru_cache
    for f,h in sorted(o3.items()):
        hi=inv(h); hl=line(h); Nn=[u for u in G if mul(u,h) in (mul(h,u),mul(hi,u))]
        cyc=[]; s=set()
        for i in range(n):
            if i not in s:
                c=[i]
                while h[c[-1]]!=i: c.append(h[c[-1]])
                cyc.append(c); s|=set(c)
        tot=[0,0]
        lc=[]; s=set()
        for i in range(n):
            if i not in s:
                c=[i]
                while hl[c[-1]]!=i: c.append(hl[c[-1]])
                lc.append(c); s|=set(c)
        # good matchings = permanent-like count
        for w in (0,1):
            @lru_cache(None)
            def per(i,used):
                if i==len(cyc): return 1
                r=0
                for a,c in enumerate(lc):
                    if used>>a&1 or len(c)!=len(cyc[i]): continue
                    m=len(c) if not w else sum(cyc[i][0] not in L[x] for x in c)
                    if m: r+=m*per(i+1,used|1<<a)
                return r
            tot[w]=per(0,0)
        # Burnside: matchings good and fixed by u (u normalizes <h>): count matchings commuting with group <h,u>
        def fixed(u):
            ul=line(u); 
            gens=[(h,hl),(u,ul)]
            # orbits of points, for each choose image line of base point compatible
            seenp=set(); orb=[]
            for p in range(n):
                if p in seenp: continue
                O=[p]; seenp.add(p)
                for x in O:
                    for g,_ in gens:
                        if g[x] not in seenp: seenp.add(g[x]); O.append(g[x])
                orb.append(O)
            opts=[]
            for O in orb:
                R=[]
                for l in range(n):
                    m={O[0]:l}; st=[O[0]]; ok=O[0] not in L[l]
                    while st and ok:
                        x=st.pop()
                        for g,gl in gens:
                            y,z=g[x],gl[m[x]]
                            if y in m: ok=ok and m[y]==z
                            else:
                                if y in L[z]: ok=False
                                m[y]=z; st.append(y)
                    if ok and len(set(m.values()))==len(O): R.append(sum(1<<v for v in m.values()))
                opts.append(R)
            opts.sort(key=len)
            @lru_cache(None)
            def go(i,used): return 1 if i==len(opts) else sum(go(i+1,used|m) for m in opts[i] if not m&used)
            return go(0,0)
        open(f'norm_{n}_{f}.txt','w').write('\n'.join(' '.join(map(str,r)) for r in [(n,len(Nn)),h]+[tuple(sorted(l)) for l in L]+Nn)); cnt=0; print(' order 3, fixed',f,'normalizer',len(Nn),'matchings',tot[0],'good',tot[1],'classes',cnt/len(Nn)); sys.stdout.flush()
run(21,(3,6,7,12,14))
