#include<bits/stdc++.h>
using namespace std;
using L=long long;
using P=pair<L,L>;
struct I{L x,y;char c;bool r;};
int main(){
ifstream f("input_11.in");
if(!f)return 1;
vector<I>v;
string s,a,b,d;
L p=2026,n=0;
while(getline(f,s)){
istringstream t(s);
if(!(t>>a>>a>>b>>a>>d))continue;
bool r=b!="acc";
L x=stoll(r?b:d),y=0;
char c=0;
t>>a>>a>>c>>y;
v.push_back({x,y,c,r}); // Store instruction
if(!c||(c=='<'?p<y:p>y))p=r?x-p:p+x; // Execute forwards
}
cout<<"Part 1 solution: "<<p<<'\n';
vector<P>w={{2026,2026}}; // Part 2
reverse(v.begin(),v.end());
for(auto[x,y,c,r]:v){
vector<P>t;
auto add=[&](L l,L h,bool run){
if(c=='<'){if(run)h=min(h,y-1);else l=max(l,y);}
if(c=='>'){if(run)l=max(l,y+1);else h=min(h,y);}
if(l<=h)t.emplace_back(l,h); // Retain valid interval
};
for(auto[l,h]:w){
if(c)add(l,h,false); // Skipped instruction
if(r)add(x-h,x-l,true);
else add(l-x,h-x,true); // Reverse instruction
}
sort(t.begin(),t.end());
w.clear();
for(auto[l,h]:t){
if(w.empty()||l>w.back().second+1)w.emplace_back(l,h);
else w.back().second=max(w.back().second,h); // Merge intervals
}
}
for(auto[l,h]:w)n+=h-l+1;
cout<<"Part 2 solution: "<<n<<'\n';
}