#include<bits/stdc++.h>
using namespace std;
using U=uint64_t;
struct Bot{vector<array<int,4>>go;int t;}; // Movement table and shelter
struct Pattern{ // Exact distances for subsets of robots
vector<int>ids,mul,dist;
Pattern(const vector<Bot>&b,vector<int>v):ids(move(v)),mul(ids.size()){
int n=1,t=0;
for(int j=0;j<ids.size();j++){mul[j]=n;t+=b[ids[j]].t*n;n*=b[ids[j]].go.size();} // Encode joint positions
dist.assign(n,-1);vector<int>q{t};dist[t]=0;
vector<int>x(ids.size()),p(1<<ids.size());
for(size_t h=0;h<q.size();h++){ // Reverse BFS
int z=q[h];
for(int j=0;j<ids.size();j++)x[j]=z/mul[j]%b[ids[j]].go.size(); // Decode positions
for(int d=0;d<4;d++){
p[0]=0;int k=1;
for(int j=0;j<ids.size()&&k;j++){ // Generate predecessor states
auto&g=b[ids[j]].go;
int a=x[j],r=g[a][d^1],m=mul[j];
bool stay=g[a][d]==a;
if(r!=a&&stay){for(int i=0;i<k;i++){p[i+k]=p[i]+r*m;p[i]+=a*m;}k*=2;}
else if(r!=a||stay){int add=(r!=a?r:a)*m;for(int i=0;i<k;i++)p[i]+=add;}
else k=0;
}
for(int i=0;i<k;i++)if(dist[p[i]]<0){dist[p[i]]=dist[z]+1;q.push_back(p[i]);} // Record shortest distances
}
}
}
int get(const vector<int>&x)const{int z=0;for(int j=0;j<ids.size();j++)z+=x[ids[j]]*mul[j];return dist[z];} // Look up distance
};
pair<int,int>solve(const vector<string>&a){
int H=a.size(),W=a[0].size(),N=H*W;
for(auto&r:a)if(r.size()!=W)throw runtime_error("Invalid grid");
vector<int>dr{1,-1,0,0},dc{0,0,1,-1},id(N,-1);
vector<Bot>b;
int part1=0;
auto next=[&](int u,int d){int r=u/W+dr[d],c=u%W+dc[d];return r>=0&&r<H&&c>=0&&c<W&&a[r][c]!='#'?r*W+c:u;}; // Move unless blocked
for(int u=0;u<N;u++)if(a[u/W][u%W]=='@'){
if(id[u]>=0)throw runtime_error("Shared robot area");
vector<int>q{u};id[u]=0;int t=-1;
for(size_t h=0;h<q.size();h++){ // Find robot's connected area
int v=q[h];
if(a[v/W][v%W]=='S'){if(t!=-1)throw runtime_error("Multiple shelters");t=h;}
for(int d=0;d<4;d++){int w=next(v,d);if(id[w]<0){id[w]=q.size();q.push_back(w);}}
}
if(t<0)throw runtime_error("Missing shelter");
Bot x;x.t=t;x.go.resize(q.size());
for(size_t j=0;j<q.size();j++)for(int d=0;d<4;d++)x.go[j][d]=id[next(q[j],d)]; // Precompute moves
b.push_back(move(x));
}
int n=b.size();
if(!n)return{0,0};
vector<int>x(n),y(n);
vector<U>mul(n);
U total=1,goal=0;
for(int i=0;i<n;i++){
mul[i]=total;
if(total>ULLONG_MAX/b[i].go.size())throw runtime_error("State space overflow");
total*=b[i].go.size();
goal+=mul[i]*b[i].t;
part1+=Pattern(b,{i}).dist[0]; // Part 1: independent shortest paths
}
if(n==1)return{part1,part1};
vector<int>all(n);iota(all.begin(),all.end(),0);
if(n<=5&&total<=2000000)return{part1,Pattern(b,all).get(x)}; // Direct BFS for small state spaces
vector<Pattern>ps;
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
ps.emplace_back(b,vector<int>{i,j}); // Two-robot pattern
for(int k=j+1;k<n;k++)if(U(b[i].go.size())*b[j].go.size()*b[k].go.size()<=200000)ps.emplace_back(b,vector<int>{i,j,k}); // Three-robot pattern
}
auto heur=[&](const vector<int>&v){int h=0;for(auto&p:ps){int z=p.get(v);if(z<0)return -1;h=max(h,z);}return h;}; // Admissible A* heuristic
using Node=tuple<int,int,U>;
priority_queue<Node,vector<Node>,greater<Node>>pq;
unordered_map<U,int>best;
int h=heur(x);
if(h<0)throw runtime_error("No solution");
pq.emplace(h,0,0);best[0]=0;
while(!pq.empty()){ // Part 2: A* search
auto[f,ng,z]=pq.top();pq.pop();
int g=-ng;
if(best.at(z)!=g)continue; // Ignore outdated states
if(z==goal)return{part1,g}; // All robots sheltered
for(int i=0;i<n;i++)x[i]=z/mul[i]%b[i].go.size();
for(int d=0;d<4;d++){
U w=0;
for(int i=0;i<n;i++){y[i]=b[i].go[x[i]][d];w+=mul[i]*y[i];} // Broadcast movement
auto it=best.find(w);
if(it!=best.end()&&it->second<=g+1)continue;
int h=heur(y);
if(h<0)continue;
best[w]=g+1;
pq.emplace(g+1+h,-g-1,w); // Prioritise promising states
}
}
throw runtime_error("No solution");
}
int main(){
ifstream in("input_10.txt");
if(!in)throw runtime_error("Cannot open input");
vector<string>a;
string s;
U p1=1,p2=1;
auto run=[&](){if(a.empty())return;auto[x,y]=solve(a);if(y<0)throw runtime_error("No solution");p1*=x;p2*=y;a.clear();}; // Multiply regional solutions
while(getline(in,s)){
if(!s.empty()&&s.back()=='\r')s.pop_back();
if(s.empty())run();else a.push_back(s);
}
run();
cout<<"Part 1 solution: "<<p1<<'\n';
cout<<"Part 2 solution: "<<p2<<'\n';
}