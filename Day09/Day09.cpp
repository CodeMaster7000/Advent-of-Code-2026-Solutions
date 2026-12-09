
#include<bits/stdc++.h>
using namespace std;
int W,N,D[4],C[16]={0,0,0,11,0,2,5,0,0,13,3,0,7};
int pc(int x){return __builtin_popcount(x);}
struct S{
vector<int>a,b,m,s,q;
bool loop=0;
S(int n):a(n),b(n),m(n),s(n,1){iota(m.begin(),m.end(),0);}
bool ban(int u){ // Prevent premature closed loops
if(s[u]==N)return 1;
for(int d=0;d<4;d++)
if(u+D[d]==m[u]&&((a[u]^b[u])>>d&1))return put(u,d,0);
return 1;
}
bool put(int u,int d,bool v){ // Update both ends of a connection
int k=1<<d,w=u+D[d],l=1<<(d^2);
if(a[u]&k)return v;
if(!(b[u]&k))return !v;
if(v){
if(pc(a[u])==2||pc(a[w])==2)return 0;
a[u]|=k;a[w]|=l;
if(m[u]==w){if(s[u]!=N)return 0;}
else{
int x=m[u],y=m[w],z=s[u]+s[w];
m[x]=y;m[y]=x;s[x]=s[y]=z;
if(loop&&!ban(x))return 0;
}
}else{
b[u]^=k;b[w]^=l;
if(pc(b[u])<2||pc(b[w])<2)return 0;
}
q.push_back(u);q.push_back(w);
return 1;
}
bool run(){ // Propagate forced connections
while(!q.empty()){
int u=q.back();q.pop_back();
if(pc(b[u])<2)return 0;
if(pc(a[u])!=2&&pc(b[u])!=2)continue;
int t=a[u]^b[u],v=pc(a[u])!=2;
while(t){
int d=__builtin_ctz(t);t&=t-1;
if(!put(u,d,v))return 0;
}
}
return 1;
}
bool solve(){ // Backtrack only if deductions stall
if(!run())return 0;
int u=-1;
for(int i=0;i<(int)a.size();i++)
if(a[i]!=b[i]&&(u<0||pc(b[i]^a[i])<pc(b[u]^a[u])))u=i;
if(u<0)return 1;
int d=__builtin_ctz(a[u]^b[u]);
S t=*this;
if(t.put(u,d,1)&&t.solve()){*this=move(t);return 1;}
return put(u,d,0)&&solve();
}
long long total(){ // Calculate weighted print time
long long t=0;
for(int u=0;u<(int)a.size();u++)
t+=C[a[u]]*(u/W+1000LL*(u%W-1));
return t;
}
};
int main(){
ifstream f("input_09.txt");
vector<string>g;string t;
while(f>>t)g.push_back(t);
if(g.empty())return 1;
W=g[0].size()+2;
D[0]=-W;D[1]=1;D[2]=W;D[3]=-1;
string G(W,'#'); // Pad grid to eliminate boundary checks
for(auto&r:g)G+='#'+r+'#';
G+=string(W,'#');
S x(G.size());
for(int u=0;u<(int)G.size();u++)if(G[u]!='#'){
N++;x.q.push_back(u);
for(int d=0;d<4;d++)
if(G[u+D[d]]!='#')x.b[u]|=1<<d;
}
string T="|-F7LJ";
int M[]={5,10,6,12,3,9};
for(int u=0;u<(int)G.size();u++)
if(G[u]!='#'&&G[u]!='.'){
int k=M[T.find(G[u])];
for(int d=0;d<4;d++)
if(!x.put(u,d,k>>d&1))return 1;
}
if(!x.run())return 1;
cout<<"Part 1 solution: "<<x.total()<<'\n';
x.loop=1; // Enable single-circuit constraint
for(int u=0;u<(int)G.size();u++)
if(G[u]!='#'&&pc(x.a[u])<2&&!x.ban(u))return 1;
if(!x.solve())return 1;
cout<<"Part 2 solution: "<<x.total()<<'\n';
}