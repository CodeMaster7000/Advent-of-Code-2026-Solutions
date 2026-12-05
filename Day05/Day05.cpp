#include <bits/stdc++.h>
using namespace std;
vector<string> buttons;
long long press(long long n,string b){
    if(b=="bksp")return n/10; // Remove rightmost digit
    if(b=="oct"){ // Convert to octal
        stringstream s;
        s<<oct<<n;
        return stoll(s.str());
    }
    if(b[0]=='*')return n*stoll(b.substr(1)); // Multiply
    if(b[0]=='/')return n/stoll(b.substr(1)); // Integer division
    if(b.find("->")!=string::npos){ // Replace all occurrences
        int p=b.find("->");
        string s=to_string(n),a=b.substr(0,p),c=b.substr(p+2);
        size_t i=0;
        while((i=s.find(a,i))!=string::npos){
            s.replace(i,a.size(),c);
            i+=c.size();
        }
        return stoll(s);
    }
    return stoll(to_string(n)+b); // Append digits
}
long long solve(bool part2){
    set<long long> seen={0}; // Store distinct reachable numbers
    queue<pair<long long,int>> q;
    q.push({0,0}); // Initial value and number of presses
    while(!q.empty()){
        auto [n,d]=q.front();
        q.pop();
        if(!part2&&d==3)continue; // Maximum three presses
        for(string b:buttons){
            long long v=press(n,b);
            if(part2&&v>9999)continue; // Maximum four digits
            if(seen.insert(v).second)q.push({v,d+1}); // Explore unseen values
        }
    }
    return accumulate(seen.begin(),seen.end(),0LL); // Sum distinct values
}
int main(){
    ifstream f("input_05.in");
    string b;
    while(f>>b)buttons.push_back(b.substr(1,b.size()-2)); // Remove brackets
    cout<<"Part 1 solution: "<<solve(false)<<'\n';
    cout<<"Part 2 solution: "<<solve(true)<<'\n';
}
