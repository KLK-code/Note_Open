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
    cin >> n; // 不用构造和点有关的东西，点的数量只需要用来判断是否把最小生产树构建完成了
    cin >> m;
    vector<Edge> edges(m);
    vector<int> f(n + 1);
    for(int i = 0; i <= n; i++){
        f[i] = i;
    }
    int u,v,w;
    for(int i = 0; i < m; i++){
        cin >> u;
        cin >> v;
        cin >> w;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].w = w;
    }
    sort(edges.begin(),edges.end(),[](Edge a,Edge b){
        return a.w < b.w;
    });
    // for(int i = 0; i < m; i++){
    //     cout << edges[i].w << endl;
    // }
    int ans = 0;
    int cnt = 0;
    for(int i = 0; i < m;i++){
        int fu = find_f(f,edges[i].u);
        int fv = find_f(f,edges[i].v);
        if(fu != fv){
            f[fv] = fu;
            ans += edges[i].w;
            cnt++;
        }
        if(cnt >= n - 1){
            break;
        }
    }
    if(cnt < n - 1) cout << "orz" << endl;
    else cout << ans <<endl;

    return 0;
}