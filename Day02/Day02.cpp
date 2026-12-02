#include<bits/stdc++.h>
using namespace std;
int main(){
string s;ifstream("input_02.in")>>s; // Read puzzle input
int a=0,b=0,p=0;
for(char c:s){
int q=string("roygbv").find(c); //Get colour index
a+=q<=p; // Count completed cycles
p=q; // Update position
b=max(b,(6-q)%6); // Maximum backwards displacement
}
cout<<"Part 1 solution: "<<6*a+p<<"\nPart 2 solution: "<<6*s.size()-b;
}
