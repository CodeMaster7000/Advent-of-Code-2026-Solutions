
#include<bits/stdc++.h>
using namespace std;
using ll=long long;using P=pair<ll,ll>;using E=tuple<P,P,ll>;
struct Graph{
map<P,int>id;vector<P>pos;vector<vector<pair<int,ll>>>g;
int node(P p){
if(!id.count(p)){id[p]=pos.size();pos.push_back(p);g.push_back({});}
return id[p];
}
void add(P p,P q,ll w){
int a=node(p),b=node(q);g[a].push_back({b,w});g[b].push_back({a,w});
}
vector<E>solve(ll n,bool last=false){
vector<E>out;vector<ll>d(g.size(),LLONG_MAX);vector<int>used;vector<bool>boundary;
for(auto[x,y]:pos)boundary.push_back(x==0||y==0||x==n-1||y==n-1);
priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>>q;
for(int s=0;s<(int)g.size();s++){
if(last){for(int i=0;i<(int)g.size();i++)if(pos[i].second==0)d[i]=0,q.push({0,i});}
else{if(!boundary[s])continue;d[s]=0;q.push({0,s});used.push_back(s);}
while(!q.empty()){
auto[w,u]=q.top();q.pop();if(w!=d[u])continue;
if(last&&pos[u].second==n-1){cout<<"Solution: "<<w<<'\n';return {};}
if(!last&&boundary[u]&&u>s)out.push_back({pos[s],pos[u],w});
for(auto[v,c]:g[u])if(w+c<d[v]){
if(d[v]==LLONG_MAX)used.push_back(v);
d[v]=w+c;q.push({d[v],v}); // New distance = previous distance + edge length
}}
if(last){cout<<"Solution: -1\n";return {};}
for(int u:used)d[u]=LLONG_MAX;used.clear();
}
return out;
}};
int main(){
ifstream f("input_12.txt");
string a,b,s;map<char,vector<string>>pattern;map<char,vector<E>>rooms;ll size=0;
while(f>>a>>b>>s){
char c=b[1];int n=s.size();vector<string>r(n),m;r[0]=s;
for(int i=1;i<n;i++)f>>r[i];pattern[c]=r;
f>>s;size=s.size();m.resize(size);m[0]=s;
for(int i=1;i<size;i++)f>>m[i];Graph g;
for(int i=0;i<size;i++)for(int j=0;j<size;j++)if(m[i][j]=='.'){
if(i+1<size&&m[i+1][j]=='.')g.add({i,j},{i+1,j},1);
if(j+1<size&&m[i][j+1]=='.')g.add({i,j},{i,j+1},1);
}
rooms[c]=g.solve(size);
}
for(int k=0;k<9;k++){
map<char,vector<E>>next;ll n=pattern.at('T').size();
for(auto&[c,r]:pattern){
if(k==8&&c!='T')continue;Graph g;
for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(auto[p,q,w]:rooms.at(r[i][j]))
g.add({p.first+i*size,p.second+j*size},{q.first+i*size,q.second+j*size},w); // Coordinate translation
for(auto[x,y]:g.pos){
if((x+1)%size==0&&g.id.count({x+1,y}))g.add({x,y},{x+1,y},1);
if((y+1)%size==0&&g.id.count({x,y+1}))g.add({x,y},{x,y+1},1);
}
next[c]=g.solve(n*size,k==8); // Calculate shortest doorway distances
}
rooms.swap(next);size*=n; // Width increases by a factor of n
}}
