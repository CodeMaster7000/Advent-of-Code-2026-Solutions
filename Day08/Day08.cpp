#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int main(){
ifstream in("input_08.in");
string seed,label;
ll start,len;
getline(in,label,':');in>>seed;
getline(in,label,':');in>>start;
getline(in,label,':');in>>len;
string s=seed; // Part 1 begins here
for(ll n=1;s.size()<start+len-1;n++){
string t=s.substr(n-1,n); // Extract N letters
reverse(t.begin(),t.end()); // Reverse letters
s+=t;
}
cout<<"Part 1 solution: "<<s.substr(start-1,len)<<'\n';
string ans; // Part 2 begins here 
ll m=seed.size(),a=start+100000000000000LL;
for(ll p=a;p<a+len;p++){
ll x=p;
while(x>m){
ll k=x-m;
ll n=(sqrtl(8.L*k+1)-1)/2; // Find generating step
while(n*(n+1)/2<k)n++; // Correct rounding
ll prev=m+n*(n-1)/2; // Previous string length
x=2*n-x+prev; // Trace position backwards
}
ans+=seed[x-1];
}
cout<<"Part 2 solution: "<<ans<<'\n';
}