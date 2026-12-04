#include <bits/stdc++.h>
using namespace std;
int minimum(string const&s){
int n=s.size();
for(int k=1;k<=n;k++){ // Test pattern lengths in ascending order
string p(k,'?');
bool valid=true;
for(int i=0;i<n;i++){
if(s[i]=='?')continue; // Ignore unknown colours
int j=i%k; // Position within repeating pattern
if(p[j]!='?'&&p[j]!=s[i]){
valid=false; // Conflicting colours
break;
}
p[j]=s[i];
}
if(valid)return k; // First valid length is the minimum
}
return 0;
}
int main(){
ifstream f("input_04.in");
string s,barcode;
long long total=0;
while(f>>s){
total+=minimum(s);
barcode+=s;
}
cout<<"Part 1 solution: "<<total<<endl;
cout<<"Part 2 solution: "<<minimum(barcode)<<endl;
return 0;
}
