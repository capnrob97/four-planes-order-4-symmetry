// M1 = one representative of each class under simultaneous renumbering; then rows of M2<M3<M4 (first rows ordered) jointly.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned long long u; typedef array<unsigned char,7> Mt;
int R[140][7],dp[140][140],pid[140][5040]; vector<Mt> all; int c1[7];
void rec1(int i,unsigned t,int*o){ if(i==7){Mt m;for(int k=0;k<7;k++)m[k]=c1[k];all.push_back(m);return;} for(int r=0;r<140;r++){ bool ok=1; for(int k=0;k<i&&ok;k++)ok=dp[r][c1[k]]==3; if(!ok)continue; int s[7];unsigned tt=t; for(int j=0;j<7&&ok;j++){s[j]=o[j]+(R[r][j]==1); if(s[j]>3)ok=0; if(R[r][j]==2){if(t>>j&1)ok=0; tt|=1u<<j;}} if(!ok)continue; c1[i]=r; rec1(i+1,tt,s);} }
struct Sol{Mt m[4];}; vector<Sol> sols; int code[2187]; int P3[7]={1,3,9,27,81,243,729};
struct S{ int ch[3][7]; u cnt=0,nodes=0; int one[3][7]; unsigned two[3]; u limit;
 void rec(int i,const Mt&A){ nodes++; if(nodes>limit)return; if(i==7){cnt++; Sol q; q.m[0]=A; for(int m=0;m<3;m++)for(int k=0;k<7;k++)q.m[m+1][k]=ch[m][k];
 #pragma omp critical(ss)
 sols.push_back(q); return;}
  int T[7]; for(int j=0;j<7;j++){T[j]=(i==j?2:3)-R[A[i]][j]; if(T[j]<0)return;}
  auto okr=[&](int m,int r){for(int k=0;k<i;k++)if(dp[r][ch[m][k]]!=3)return false; for(int j=0;j<7;j++){if(R[r][j]==2&&(two[m]>>j&1))return false; if(R[r][j]==1&&one[m][j]==3)return false;} return true;};
  static thread_local vector<int> L[7][3]; for(int m=0;m<3;m++){L[i][m].clear(); for(int r=0;r<140;r++){bool ok=1;for(int j=0;j<7;j++)if(R[r][j]>T[j])ok=0; if(ok&&okr(m,r))L[i][m].push_back(r);} if(L[i][m].empty())return;}
  static thread_local bool in[7][140]; memset(in[i],0,140); for(int r:L[i][2])in[i][r]=1;
  auto put=[&](int m,int r,int d){ch[m][i]=r;for(int j=0;j<7;j++){if(R[r][j]==1)one[m][j]+=d; if(R[r][j]==2)two[m]^=1u<<j;}};
  for(int a:L[i][0]){ int U[7];for(int j=0;j<7;j++)U[j]=T[j]-R[a][j]; for(int b:L[i][1]){ if(i==0&&b<=a)continue; int c=0;bool ok=1; for(int j=0;j<7;j++){int v=U[j]-R[b][j]; if(v<0||v>2){ok=0;break;} c+=v*P3[j];} if(!ok)continue; c=code[c]; if(c<0||!in[i][c]||(i==0&&c<=b))continue; put(0,a,1);put(1,b,1);put(2,c,1); rec(i+1,A); put(0,a,-1);put(1,b,-1);put(2,c,-1);} } } };
int main(int ac,char**av){ int n=0; fill(code,code+2187,-1); for(int t=0;t<7;t++)for(int s=0;s<128;s++)if(__builtin_popcount(s)==3&&!(s>>t&1)){int c=0;for(int j=0;j<7;j++){R[n][j]=j==t?2:(s>>j&1);c+=R[n][j]*P3[j];} code[c]=n++;}
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)for(int j=0;j<7;j++)dp[a][b]+=R[a][j]*R[b][j]; int z[7]={0}; rec1(0,0,z); printf("matrices %zu\n",all.size());
 vector<array<int,7>> pm; array<int,7>p{0,1,2,3,4,5,6}; do pm.push_back(p); while(next_permutation(p.begin(),p.end()));
 for(size_t q=0;q<pm.size();q++)for(int r=0;r<n;r++){int c=0;for(int j=0;j<7;j++)c+=R[r][j]*P3[pm[q][j]]; pid[r][q]=code[c];}
 sort(all.begin(),all.end()); vector<char> seen(all.size()); vector<Mt> rep; vector<int> sz; 
 for(size_t i=0;i<all.size();i++)if(!seen[i]){int k=0; for(size_t q=0;q<pm.size();q++){Mt m;for(int r=0;r<7;r++)m[pm[q][r]]=pid[all[i][r]][q]; size_t w=lower_bound(all.begin(),all.end(),m)-all.begin(); if(!seen[w]){seen[w]=1;k++;}} bool dg=1; for(int r=0;r<7;r++)if(R[all[i][r]][r]>2)dg=0; if(dg){rep.push_back(all[i]);sz.push_back(k);}}
 printf("classes %zu\n",rep.size()); fflush(stdout); unsigned long long tot=0; 
 #pragma omp parallel for schedule(dynamic) num_threads(10) reduction(+:tot)
 for(size_t q=0;q<rep.size();q++){ int M[7][7]; for(int i=0;i<7;i++)for(int j=0;j<7;j++)M[i][j]=R[rep[q][i]][j]; int X[7][7]; int occ[7][7]; memset(occ,0,sizeof occ); u found=0;
  auto dif=[](int a,int b){int r=0;for(int x=0;x<3;x++)if(a>>x&1)for(int y=0;y<3;y++)if(b>>y&1)r+=1<<(2*((y-x+3)%3));return r;};
  auto go=[&](auto&&self,int p)->void{ if(p==49){found++;return;} int i=p/7,j=p%7; for(int a=0;a<8;a++)if(__builtin_popcount(a)==M[i][j]){ if(i==0&&j>0&&M[0][j]==1&&a!=1)continue; // three of the shifts normalized: factor 27
    bool ok=1; int add[7]; for(int k=0;k<i&&ok;k++){ add[k]=dif(X[k][j],a); int t=occ[k][i]+add[k]; if(t&0b101010)ok=0; for(int d=0;d<3&&ok;d++)if((occ[k][i]>>(2*d)&1)&&(add[k]>>(2*d)&1))ok=0;} if(!ok)continue; X[i][j]=a; for(int k=0;k<i;k++)occ[k][i]+=add[k]; self(self,p+1); for(int k=0;k<i;k++)occ[k][i]-=add[k]; } };
  go(go,0); int w=1; for(int j=1;j<7;j++)if(M[0][j]==1)w*=3; tot+=found*w*(u)sz[q]; }
 printf("ALL invariant planes with 7 cycles: %llu\n",tot); }
