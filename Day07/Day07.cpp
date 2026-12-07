#include<bits/stdc++.h>
#include<boost/multiprecision/cpp_int.hpp>
using namespace std;
using Q=boost::multiprecision::cpp_rational;
using R=map<int,Q>;
void add(R&r,int i,Q v){if((r[i]+=v)==0)r.erase(i);}
int main(){
ifstream f("input_07.in");
unordered_map<string,int>m{{"X",2},{"SHOVEL",3}}; // Target variables
vector<R>p(4);
auto id=[&](const string&s){auto[i,b]=m.try_emplace(s,p.size());if(b)p.emplace_back();return i->second;};
string a,b,c,d,e;
while(f>>a>>b>>c>>d){
R r;
add(r,id(a),c=="between"?2:1);
if(c=="between"){f>>b>>e;add(r,id(d),-1);add(r,id(e),-1);} // Midpoint
else{
if(c!="at"){f>>e;add(r,id(e),-1);d=c;} // Relative position
auto k=d.find(',');
add(r,0,stoll(d.substr(0,k)));
add(r,1,stoll(d.substr(k+1)));
}
while(!r.empty()&&r.rbegin()->first>1){ // Sparse elimination
int j=r.rbegin()->first;
Q k=r.rbegin()->second;
if(p[j].empty()){if(k!=1)for(auto&[i,v]:r)v/=k;p[j]=move(r);break;} // Store pivot
for(auto&[i,v]:p[j])add(r,i,-k*v);
}
}
if(p[2].empty()||p[3].empty())return 1;
R s=p[3],x=p[2];
Q k=s[2];
for(auto&[i,v]:x)add(s,i,-k*v); // Back substitution
cout<<"Part 1 solution: "<<s[0]<<','<<s[1]<<'\n';
cout<<"Part 2 solution: "<<x[0]<<','<<x[1]<<'\n';
}