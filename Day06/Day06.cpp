#include<bits/stdc++.h>
using namespace std;
int main(){
ifstream in("input_06.in");
map<int,vector<int>>g;
for(string l;getline(in,l);){
for(char&c:l)if(c=='-'||c==',')c=' ';
stringstream ss(l);
int u,v;
if(ss>>u)while(ss>>v)g[u].push_back(v),g[v].push_back(u);
} // Build undirected graph
int s=sqrt(g.size())-1,a=0,b=0;
for(auto&[u,v]:g)if(v.size()==2){a=u;break;}
auto bfs=[&](int a){
map<int,int>d{{a,0}};
queue<int>q;
q.push(a);
while(!q.empty()){
int u=q.front();q.pop();
for(int v:g[u])if(!d.count(v))d[v]=d[u]+1,q.push(v);
}
return d;
}; // Calculate shortest distances
auto d=bfs(a);
for(auto&[u,v]:g)if(v.size()==2&&d[u]==s){b=u;break;}
auto e=bfs(b); // BFS from adjacent corner
auto p=[&](int u){
int x=(d[u]-e[u]+s)/2;
return pair{x,d[u]-x};
}; // Reconstruct coordinates
for(auto&[u,v]:g)if(d[u]==s&&e[u]==s)cout<<"Part 1 solution: "<<u<<'\n';
for(int t:{0,1})for(int i:{-1,1})for(int j:{-1,1}){
auto f=[&](int u){
auto[x,y]=p(u);
auto[X,Y]=p(1);
x-=X;y-=Y;
if(t)swap(x,y);
return pair{47+i*x,30+j*y};
}; // Rotate, reflect and translate
if(f(2)==pair{29,59}&&f(3)==pair{56,35}){
auto[x,y]=f(2026);
cout<<"Part 2 solution: ("<<x<<','<<y<<")\n";
return 0;
}
}
}