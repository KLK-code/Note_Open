#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef struct Edge{
    int u;
    int v;
    int w;
}Edge;

int find_f(vector<int> &f, int x){
    if(f[x] != x){
        f[x] = find_f(f,f[x]);
    }
    return  f[x];
}

int main(){
    int n,m;
    cin >> n; // 一样东西n元
    cin >> m; // 买m样东西
    int sum = m*(m-1)/2;
    vector<Edge> edges;
    vector<int> f(m + 1);
    for(int i = 0; i <= m; i++){
        f[i] = i;
    }
    for (int i = 1; i <= m; i++) {
        edges.push_back({0, i, n});
    }
    int u,v,w;
    int cnt = 0;
    for(int i = 1; i <= m; i++){ 
        for(int j = 1; j <= m;j++){
            cin >> w;
            if(j >= i+1 && w > 0){
                edges.push_back({i,j,min(w,n)});
                cnt++;
            }

        }
    }
    sort(edges.begin(),edges.end(),[](const Edge a,const Edge b){
        return a.w < b.w;
    });
    cnt = 0;
    int ans = 0;
    for(int i = 0; i < edges.size(); i++){
        int fu = find_f(f,edges[i].u);
        int fv = find_f(f,edges[i].v);
        if(fu != fv){
            f[fu] = fv;
            ans += edges[i].w;
            cnt++;
        }
        if(cnt >= m){
            break;
        }
    }
    cout << ans <<endl;

    return 0;
}