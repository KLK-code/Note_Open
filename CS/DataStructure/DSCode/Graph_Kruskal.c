#include <stdio.h>

typedef struct
{
    // 左右端点
    int r,l;
    // 权重
    int w;
}Edge;

void maopao_sort(Edge* e,int m){
    Edge t;
    for(int i = 0; i < m; i++){
        for(int j = 0; j < m - 1; j++){
            if(e[j].w > e[j+1].w){
                t = e[j];
                e[j] = e[j+1];
                e[j+1] = t;
            }
        }
    }
}

int find_f(int* f, int x){
    if(f[x] != x){

        f[x] = find_f(f,f[x]); // 不要忘记了！！！！！要赋值,而且是更改父亲的值！！！！！
    }
    return x;
}

int Kruskal(Edge* e, int n,int m){//
    int cnt = 0;
    int sum = 0;
    int f[105]; // 并查集用的数组
    for (int i = 0; i < n; i++){
        f[i] = i;
    }
    for(int i = 0; i < m; i++){
        int fl = find_f(f,e[i].l);
        int fr = find_f(f,e[i].r);
        if(fr != fl){
            printf("选 %d和%d之间 边权为%d的边\n", e[i].r, e[i].l, e[i].w);
            f[fr] = f[fl];// 注意是更新最底部的集合的根的父亲才叫合并（可以把这个点当作这个集合的标记）
            sum += e[i].w;
            cnt++;
        }
        if(cnt == n-1){
            break;
        }
    }
    return sum;
}

int main(){
    Edge edges[10005];
 
    int n; // 点数目
    int m; // 边数目
    scanf("%d %d",&n,&m);
    int x,y; int w_val;
    for(int i = 0; i < m; i++){
        scanf("%d %d %d",&x,&y,&w_val);
        edges[i].l = x;
        edges[i].r = y;
        edges[i].w = w_val;
    }
    maopao_sort(edges,m);
    for(int i = 0; i < m;i++){
        printf("%d\t", edges[i].w);
    }
    printf("\n");
    int sum = Kruskal(edges,n,m);
    printf("最小生成树的边权和为:%d\n",sum);

    return 0;
}

/*
9 15
0 1 3
0 5 4
1 6 6
6 5 7
1 2 8
1 8 5
2 8 2
2 3 12
8 3 11
6 3 14
6 7 9
5 4 18
3 7 6
7 4 1
3 4 10
*/