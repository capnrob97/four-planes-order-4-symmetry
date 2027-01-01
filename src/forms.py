# number of size solutions up to renumbering (held back), by explicit classes
import itertools,subprocess,re,sys
import numpy as np
src=open('lift3.cpp').read(); i=src.index(' u total=0,nl=0;'); open('dumps.cpp','w').write(src[:i]+' FILE*f=fopen("sols286.txt","w"); for(auto&q:sols){for(int c=0;c<4;c++)for(int i=0;i<7;i++)for(int j=0;j<7;j++)fprintf(f,"%d ",R[q.m[c][i]][j]);fprintf(f,"\\n");} fclose(f);}\n')
subprocess.run('g++ -O2 -march=native -fopenmp -o dumps dumps.cpp && ./dumps >/dev/null',shell=True,check=True)
S=np.loadtxt('sols286.txt',dtype=np.int64).reshape(-1,4,7,7); P=np.array(list(itertools.permutations(range(7))))
w=3**np.arange(24,dtype=np.int64); w2=3**np.arange(25,dtype=np.int64); F={}
for s in S:
    k=[]
    for M in s:
        X=M[P[:,:,None],P[:,None,:]].reshape(len(P),49); k.append(np.stack([X[:,:24]@w,X[:,24:]@w2],1))
    A=np.stack(k,1); rows=[tuple(sorted(map(tuple,a))) for a in A.tolist()]; m=min(rows); F[m]=len(P)//rows.count(m)
print('solutions',len(S),'normal forms',len(F),'sum of class sizes',sum(F.values()))
