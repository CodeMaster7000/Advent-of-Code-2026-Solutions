#include <cstdio>
#include <climits>
int main(){
    FILE*f=fopen("input_01.in","rb");
    if(!f)return 1;
    int cnt[1002]={},x=0;
    bool reading=false;
    char buf[65536];
    size_t n;
    while((n=fread(buf,1,sizeof(buf),f))){
        for(size_t i=0;i<n;++i){
            if(buf[i]>='0'&&buf[i]<='9'){
                x=x*10+buf[i]-'0';
                reading=true;
            }else if(reading){
                ++cnt[x];
                x=0;
                reading=false;
            }
        }
    }
    if(reading)++cnt[x];
    fclose(f);
    cnt[1001]=INT_MAX;
    int hi[3]={1000,1000,1000},lo[3]={1001,1001,1001};
    for(int i=0;i<1000;++i){
        if(!cnt[i])continue;
        for(int j=0;j<3;++j){
            if(cnt[i]>cnt[hi[j]]){
                for(int k=2;k>j;--k)hi[k]=hi[k-1];
                hi[j]=i;
                break;
            }
        }
        for(int j=0;j<3;++j){
            if(cnt[i]<cnt[lo[j]]){
                for(int k=2;k>j;--k)lo[k]=lo[k-1];
                lo[j]=i;
                break;
            }
        }
    }
    printf("Part 1 solution: %lld\n",1LL*hi[0]*hi[1]*hi[2]);
    printf("Part 2 solution: %lld\n",1LL*lo[0]*lo[1]*lo[2]);
    return 0;
}
