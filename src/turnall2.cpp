// Claude's own exhaustive search, order 3 turning three colors. turnall norm_21_f.txt FROM STEP THREADS  |  turnall 13
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned U; typedef unsigned long long u;
int N,K; int g[21],g2[21]; 
struct Tab{ U t[3][128]; U operator()(U x)const{return t[0][x&127]|t[1][x>>7&127]|t[2][x>>14];} } G1,G2;
void mk(){ for(int a=0;a<3;a++)for(int x=0;x<128;x++){U r1=0,r2=0;for(int i=0;i<7;i++)if(x>>i&1&&7*a+i<N){r1|=1u<<g[7*a+i];r2|=1u<<g2[7*a+i];}G1.t[a][x]=r1;G2.t[a][x]=r2;} }
#define PC __builtin_popcount
struct Ent{U a,b,c;}; // rows r, g r, g g r of A
struct Dom{ int r; bool fix; vector<U> key; vector<int> st; vector<Ent> e; };
void build(Dom&d,U V){ d.key.clear();d.st.clear();d.e.clear(); int v[21],n=0; for(int i=0;i<N;i++)if(V>>i&1)v[n++]=i; 
 if(d.fix){ // V is a union of cycles of g
  vector<int> c; U s=0; for(int i=0;i<n;i++)if(!(s>>v[i]&1)){ if(g[v[i]]==v[i])return; c.push_back(v[i]); s|=1u<<v[i]|1u<<g[v[i]]|1u<<g2[v[i]]; } if((int)c.size()!=K)return; int T=1;for(int i=0;i<K;i++)T*=3; for(int t=0;t<T;t++){U m=0;int x=t;for(int i=0;i<K;i++){int y=c[i];for(int k=x%3;k--;)y=g[y];x/=3;m|=1u<<y;} d.key.push_back(m);d.st.push_back(d.e.size());d.e.push_back({m,m,m});} d.st.push_back(d.e.size()); return; }
 vector<U> sub; for(U m=(1u<<K)-1;m<1u<<n;){U s=0;for(U q=m;q;q&=q-1)s|=1u<<v[__builtin_ctz(q)];sub.push_back(s);U c=m&-m,r=m+c;m=(((r^m)>>2)/c)|r;}
 // T0=row r of A, T1=g(row g^-1 r), T2=g^2(row g^-2 r): rows: r:T0, g^-1 r = g2 r: g^-1 T1, g^-2 r = g r: g^-2 T2 = g T2
 vector<U> gi(sub.size()),gg(sub.size()); for(size_t i=0;i<sub.size();i++){gi[i]=G2(sub[i]);gg[i]=G1(sub[i]);}
 for(size_t i=0;i<sub.size();i++){ size_t b0=d.e.size(); for(size_t j=0;j<sub.size();j++)if(!(sub[i]&sub[j])&&PC(sub[i]&gi[j])==1){ U T2=V&~sub[i]&~sub[j]; U x=G1(T2); if(PC(sub[i]&x)==1&&PC(gi[j]&x)==1)d.e.push_back({sub[i],x,gi[j]}); } if(d.e.size()>b0){d.key.push_back(sub[i]);d.st.push_back(b0);} } d.st.push_back(d.e.size()); }
struct Se{ vector<Dom> D; vector<Ent> ch; u nodes=0,sol=0; int deep=0; vector<Ent> first;
 static bool okk(const Ent&e,U k){return PC(e.a&k)==1&&PC(e.b&k)==1&&PC(e.c&k)==1;}
 void go(vector<vector<Ent>>&L,U used,int dep){ nodes++; if(dep>deep)deep=dep; int nd=D.size(); if(dep==nd){sol++;if(first.empty())first=ch;return;} int b=-1; for(int i=0;i<nd;i++)if(!(used>>i&1)&&(b<0||L[i].size()<L[b].size()))b=i; if(L[b].empty())return;
  for(auto&e:L[b]){ vector<vector<Ent>> M(nd); bool ok=1; for(int i=0;i<nd&&ok;i++)if(!(used>>i&1)&&i!=b){ for(auto&x:L[i])if(okk(e,x.a)&&okk(e,x.b)&&okk(e,x.c))M[i].push_back(x); if(M[i].empty())ok=0; } if(!ok)continue; ch[b]=e; go(M,used|1u<<b,dep+1); } }
 void run(){ int nd=D.size(); ch.assign(nd,{}); int b=0; for(int i=0;i<nd;i++){ if(D[i].e.empty())return; if(D[i].e.size()<D[b].e.size())b=i; }
  // turning A: rows (a,b,c) of cycle b -> g A; keep only the smallest of three
  for(auto&e:D[b].e){ // e=(row r,row gr,row ggr). g A: row r = g(row ggr), ...
   Ent t1=D[b].fix?Ent{G1(e.a),0,0}:Ent{G1(e.c),0,0}, t2=D[b].fix?Ent{G2(e.a),0,0}:Ent{G2(e.b),0,0}; if(t1.a<e.a||t2.a<e.a)continue;
   vector<vector<Ent>> L(nd); bool ok=1; vector<int> od; for(int i=0;i<nd;i++)if(i!=b)od.push_back(i); sort(od.begin(),od.end(),[&](int x,int y){return D[x].e.size()<D[y].e.size();});
   vector<vector<Ent>> P(1,vector<Ent>{e}); int lev=1; // partial choices, extended list by list
   for(int i:od){ Dom&d=D[i]; auto&Li=L[i]; for(size_t k=0;k<d.key.size();k++){U ky=d.key[k]; if(okk(e,ky))for(int q=d.st[k];q<d.st[k+1];q++)if(okk(e,d.e[q].b)&&okk(e,d.e[q].c))Li.push_back(d.e[q]);}
    vector<vector<Ent>> Q; for(auto&p:P)for(auto&x:Li){ bool z=1; for(size_t t=1;t<p.size()&&z;t++)z=okk(p[t],x.a)&&okk(p[t],x.b)&&okk(p[t],x.c); if(z){Q.push_back(p);Q.back().push_back(x);} } P.swap(Q); nodes+=P.size(); if(P.empty())break; lev++; }
   if(lev>deep)deep=lev; if(!P.empty()&&lev==nd){ sol+=P.size(); if(first.empty()){ch[b]=e;for(size_t t=0;t<od.size();t++)ch[od[t]]=P[0][t+1];first=ch;} } } } };
bool verify(const Se&s,vector<U>&A){ A.assign(N,0); for(size_t i=0;i<s.D.size();i++){int r=s.D[i].r;A[r]=s.first[i].a;if(!s.D[i].fix){A[g[r]]=s.first[i].b;A[g2[r]]=s.first[i].c;}} for(int i=0;i<N;i++){if(PC(A[i])!=K)return 0;for(int j=0;j<i;j++)if(PC(A[i]&A[j])!=1)return 0;} vector<U> X(N),Y(N); for(int i=0;i<N;i++){X[g[i]]=G1(A[i]);Y[g2[i]]=G2(A[i]);} for(int i=0;i<N;i++)if((A[i]&X[i])||(A[i]&Y[i])||(X[i]&Y[i])||((A[i]|X[i]|Y[i])>>i&1))return 0; return 1; }
void doms(Se&s,const vector<U>&B){ U seen=0; for(int r=0;r<N;r++)if(!(seen>>r&1)){ seen|=1u<<r|1u<<g[r]|1u<<g2[r]; Dom d; d.r=r; d.fix=g[r]==r; build(d,((1u<<N)-1)&~B[r]&~(1u<<r)); s.D.push_back(move(d)); } }
int main(int c,char**v){ if(string(v[1])=="13"||string(v[1])=="7"){ N=atoi(v[1]);K=N==13?4:3; int f=1; if(N==7){puts("7: 3 planes need 9 columns, skip");return 0;} for(int i=0;i<N;i++){g[i]=i<f?i:f+(i-f)/3*3+((i-f)%3+1)%3;} for(int i=0;i<N;i++)g2[i]=g[g[i]]; mk(); Se s; doms(s,vector<U>(N,0)); for(auto&d:s.D)printf("list %zu ",d.e.size()); s.run(); vector<U> A; printf("\nsolutions (up to turning) %llu nodes %llu check %d\n",s.sol,s.nodes,s.sol?(int)verify(s,A):-1); return 0; }
 ifstream in(v[1]); int m; in>>N>>m; K=5; vector<int> h(N); for(int&x:h)in>>x; vector<array<int,5>> L(N); for(auto&l:L)for(int&x:l)in>>x; vector<vector<int>> U0(m,vector<int>(N)); for(auto&w:U0)for(int&x:w)in>>x; for(int i=0;i<N;i++)g[i]=h[i]; for(int i=0;i<N;i++)g2[i]=g[g[i]]; mk();
 vector<U> lm(N); map<U,int> li; for(int j=0;j<N;j++){for(int x:L[j])lm[j]|=1u<<x; li[lm[j]]=j;} auto lp=[&](const vector<int>&w){vector<int> r(N);for(int j=0;j<N;j++){U q=0;for(int x:L[j])q|=1u<<w[x];r[j]=li.at(q);}return r;}; vector<int> hl=lp(h); vector<vector<int>> UL; for(auto&w:U0)UL.push_back(lp(w));
 vector<int> rp; {U s=0;for(int i=0;i<N;i++)if(!(s>>i&1)){rp.push_back(i);s|=1u<<i|1u<<g[i]|1u<<g2[i];}}
 vector<array<signed char,21>> reps; u good=0,csum=0; array<signed char,21> mt; mt.fill(-1);
 function<void(int,U)> gen=[&](int i,U used){ if(i==(int)rp.size()){ good++; int st=0; for(int k=0;k<m;k++){ int cmp=0; // image m'(u P)=u(m P); compare in order of points
     static thread_local array<signed char,21> im; for(int p=0;p<N;p++)im[U0[k][p]]=UL[k][mt[p]]; for(int p=0;p<N&&!cmp;p++)cmp=im[p]-mt[p]; if(cmp<0)return; if(!cmp)st++; } reps.push_back(mt); csum+=m/st; return; }
  int p=rp[i]; bool fx=g[p]==p; for(int l=0;l<N;l++)if(!(used>>l&1)&&(hl[l]==l)==fx){ int l1=hl[l],l2=hl[l1]; if(lm[l]>>p&1||lm[l1]>>g[p]&1||lm[l2]>>g2[p]&1)continue; mt[p]=l;mt[g[p]]=l1;mt[g2[p]]=l2; gen(i+1,used|1u<<l|1u<<l1|1u<<l2); } };
 gen(0,0); printf("good matchings %llu classes %zu sum of class sizes %llu\n",good,reps.size(),csum); fflush(stdout);
 size_t from=atoi(v[2]),step=atoi(v[3]); int th=atoi(v[4]); u nodes=0,sol=0,done=0; map<int,int> dp; double t0=omp_get_wtime();
 #pragma omp parallel for schedule(dynamic) num_threads(th)
 for(size_t q=from;q<reps.size();q+=step){ vector<U> B(N,0); for(int col=0;col<N;col++)for(int r=0;r<N;r++)if(lm[reps[q][col]]>>r&1)B[r]|=1u<<col; Se s; doms(s,B); if(q==from){
   #pragma omp critical
   {for(auto&d:s.D)printf("list %zu%s ",d.e.size(),d.fix?"f":"");puts("");fflush(stdout);} } s.run();
  #pragma omp critical
  {nodes+=s.nodes;sol+=s.sol;done++;dp[s.deep]++; if(s.sol){vector<U> A; bool ok=verify(s,A); printf("!!! FOUND class %zu solutions %llu check %d\n",q,s.sol,ok); FILE*F=fopen("turn_found.txt","a"); for(int r=0;r<N;r++){U X=G1(A[g2[r]]),Y=G2(A[g[r]]);for(int j=0;j<N;j++)fprintf(F,"%d ",A[r]>>j&1?1:X>>j&1?2:Y>>j&1?3:B[r]>>j&1?4:0);fprintf(F,"\n");}fprintf(F,"\n");fclose(F);} if(done%500==0||s.sol){printf("done %llu nodes %llu time %.0f\n",done,nodes,omp_get_wtime()-t0);fflush(stdout);} } }
 printf("FINISHED %s from %zu step %zu: classes done %llu solutions %llu nodes %llu time %.0f; deepest: ",v[1],from,step,done,sol,nodes,omp_get_wtime()-t0); for(auto&x:dp)printf("%d:%d ",x.first,x.second); puts(""); }
