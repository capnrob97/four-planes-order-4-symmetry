// Claude's own step 2 (independent of Clyde's step2.cpp): quad FILE p f ; masks over cell orbits; first plane up to the normalizer
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned __int128 W; typedef unsigned long long u;
int main(int c,char**v){ int p=atoi(v[2]),f=atoi(v[3]),N=21,q=(N-f)/p; vector<int> g(N); for(int i=0;i<N;i++)g[i]=i<f?i:f+(i-f)/p*p+((i-f)%p+1)%p;
 vector<int> id(441,-1); int n=0; vector<int> rp; for(int x=0;x<441;x++)if(id[x]<0){rp.push_back(x);int a=x/21,b=x%21;while(id[a*21+b]<0){id[a*21+b]=n;a=g[a];b=g[b];}n++;}
 vector<char> dg(n); for(int i=0;i<21;i++)dg[id[22*i]]=1; W full=0; for(int o=0;o<n;o++)if(!dg[o])full|=(W)1<<o;
 vector<W> P; ifstream in(v[1]); string s; while(in>>s){ if(s!="PLANE")continue; W m=0; int cnt=0; for(int i=0;i<21;i++){in>>s;for(int j=0;j<21;j++)if(s[j]=='1'){m|=(W)1<<id[21*i+j];cnt++;}} if(m&~full||cnt!=105){puts("BAD");return 1;} P.push_back(m);} sort(P.begin(),P.end()); P.erase(unique(P.begin(),P.end()),P.end());
 printf("orbits %d planes %zu\n",n,P.size()); fflush(stdout);
 // normalizer: permute cycles, common slope b, shifts (one fixed point at most)
 vector<vector<unsigned char>> U; vector<int> pr(q); iota(pr.begin(),pr.end(),0); int S=1; for(int i=0;i<q;i++)S*=p; do for(int b=1;b<p;b++)for(int t=0;t<S;t++){ vector<int> h(21); for(int i=0;i<f;i++)h[i]=i; int tt=t; for(int k=0;k<q;k++){int sh=tt%p;tt/=p;for(int x=0;x<p;x++)h[f+k*p+x]=f+pr[k]*p+(b*x+sh)%p;} vector<unsigned char> o(n); for(int k=0;k<n;k++)o[k]=id[h[rp[k]/21]*21+h[rp[k]%21]]; U.push_back(o);} while(next_permutation(pr.begin(),pr.end()));
 sort(U.begin(),U.end()); U.erase(unique(U.begin(),U.end()),U.end());
 vector<char> seen(P.size()); vector<pair<int,int>> rep; for(size_t i=0;i<P.size();i++)if(!seen[i]){ vector<int> ob; for(int o=0;o<n;o++)if(P[i]>>o&1)ob.push_back(o); vector<size_t> w(U.size());
  #pragma omp parallel for num_threads(8)
  for(size_t k=0;k<U.size();k++){W m=0;for(int o:ob)m|=(W)1<<U[k][o]; auto it=lower_bound(P.begin(),P.end(),m); w[k]=it!=P.end()&&*it==m?it-P.begin():(size_t)-1;}
  int k=0; for(size_t x:w){ if(x==(size_t)-1){puts("image missing");return 1;} if(!seen[x]){seen[x]=1;k++;}} rep.push_back({(int)i,k}); }
 printf("actions %zu classes %zu\n",U.size(),rep.size()); fflush(stdout); u pairs=0,trip=0,quad=0; size_t done=0;
 #pragma omp parallel for schedule(dynamic) num_threads(8) reduction(+:pairs,trip,quad)
 for(size_t r=0;r<rep.size();r++){ W A=P[rep[r].first]; vector<W> L; for(W m:P)if(!(m&A))L.push_back(m); W need=full&~A; vector<int> co(n); for(W m:L)for(int o=0;o<n;o++)if(m>>o&1)co[o]++; int bo=-1; for(int o=0;o<n;o++)if(need>>o&1&&(bo<0||co[o]<co[bo]))bo=o; u z=rep[r].second; pairs+=z*L.size();
  if(co[bo])for(W B:L)if(B>>bo&1){ vector<W> K; for(W m:L)if(!(m&B))K.push_back(m); trip+=z*K.size(); W nd=need&~B; for(W C:K)if(binary_search(K.begin(),K.end(),nd&~C)){quad+=z;
   #pragma omp critical
   {FILE*g=fopen("quad_found.txt","a");for(W m:{A,B,C,(W)(nd&~C)})fprintf(g,"%016llx%016llx ",(u)(m>>64),(u)m);fprintf(g,"\n");fclose(g);puts("!!! FOUND");fflush(stdout);} } }
  #pragma omp critical
  if(++done%20==0){printf("done %zu\n",done);fflush(stdout);} }
 printf("FINISHED p=%d ordered pairs %llu, triples through the chosen place %llu, solutions %llu\n",p,pairs,trip,quad); }
