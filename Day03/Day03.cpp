#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<utility>
using namespace std;
long long countSquares(const vector<string>&grid,bool rotated){
    int h=grid.size(),w=grid[0].size();
    vector<pair<int,int>>trees;
    for(int r=0;r<h;r++){
        for(int c=0;c<w;c++){
            if(grid[r][c]=='#')trees.push_back({r,c}); // Store tree coordinates
        }
    }
    auto isTree=[&](int r,int c){
        return r>=0&&r<h&&c>=0&&c<w&&grid[r][c]=='#'; // Check bounds and tree
    };
    long long count=0;
    for(auto [r,c]:trees){
        for(auto [rr,cc]:trees){
            int dr=rr-r,dc=cc-c; // Calculate displacement vector
            if(dr<0||dc<=0)continue; // Prevent duplicate squares
            if(!rotated&&dr!=0)continue; // Exclude rotated squares for Part 1
            int r3=r+dc,c3=c-dr; // Rotate vector by 90 degrees
            int r4=rr+dc,c4=cc-dr; // Calculate fourth corner
            if(isTree(r3,c3)&&isTree(r4,c4))count++; // Check remaining corners
        }
    }
    return count;
}
int main(){
    ifstream file("input_03.txt");
    vector<string>grid;
    string line;
    while(getline(file,line)){
        if(!line.empty())grid.push_back(line);
    }
    if(grid.empty())return 1;
    cout<<"Part 1 solution: "<<countSquares(grid,false)<<endl;
    cout<<"Part 2 solution: "<<countSquares(grid,true)<<endl;
    return 0;
}
