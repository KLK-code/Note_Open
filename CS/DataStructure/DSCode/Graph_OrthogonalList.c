// 十字链表



#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


// 此代码以有向图为例。n个点 m条边 n<=100  0<=w<=10000
int n,m;
// inf则是无效权值,这里认为两点之间没有边就是无限远所以无效权值：则是最大有效值+1
const int inf = 10001;
bool is_visit[105];
typedef char GDada;

// 注意，注意，注意！！！！
// 链表存的是对应节点在数组中的下表
// 链表节点结构Graph_OrthogonalList.c
typedef struct GNode{
    // 边的左顶点
    int t;
    // 指向左顶点的下一条的指针
    struct GNode*t_next;
    // 边的右顶点
    int r;
    // 指向右顶点的下一条的指针
    struct GNode*r_next;
    // 边的权值
    int w;
}GNode;

struct Graph_OrthogonalList{
    // 图的节点数据
    GDada dian;
    //指向该节点的第一条边的指针
    GNode* firstin;
    GNode* firstout;
}g[105];

typedef struct Graph_OrthogonalList GD;

int find_index(char x){
    int i = 0;
    for(; i < n; i++){
        if(g[i].dian == x){
            break;
        }
    }
    if(i >= n){
        printf("图中没有该数据");
        return -1;
    }
    return i;
}

GNode* create_bian(int t,int r,int w){
    GNode* new_bian = (GNode*)malloc(sizeof(GNode));
    new_bian->t = t;
    new_bian->r = r;
    new_bian->t_next = NULL;
    new_bian->r_next = NULL;
    new_bian->w = w;
    return new_bian;
}


int main(){
    // scanf("%d,%d",&n,&m);
    // getchar();
    // // 读取图的节点数据，并初始化图
    // for(int i = 0; i < n; i++){
    //     scanf("%c",&g[i].dian);
    //     // 初始没边
    //     g[i].first = NULL;
    // }
    // // 获取边数据，并添加边数据
    // char x,y;
    // int w;
    // getchar();

    scanf("%d %d", &n, &m);
    for(int i = 0; i < n; i++) {
        scanf(" %c", &g[i].dian); 
        g[i].firstin = NULL;
        g[i].firstout = NULL;
    }
    char x, y;
    int w;
    for(int i = 0; i < m; i++) {
        // 此处可以对比邻接表，无向图的邻接表存的是邻接点
        // 并且是实实在在占据两个节点空间的
        // 但是多重邻接表不能这样，多重邻接表的链表结构是存的边
        // 所以只能create一个节点，并让两个指针都指向这里
        getchar();
        // 弧头，弧尾，全重
        scanf("%c %c %d", &x, &y, &w) == 3;
        int t = find_index(x);
        int r = find_index(y);
        GNode* p = create_bian(t,r,w);
        p->t_next = g[t].firstin;
        g[t].firstin = p;
        p->r_next = g[r].firstout;
        g[r].firstout = p;  
    }


    for(int i = 0; i < n; i++){
        printf("%d是%c它的邻接点有:",i,g[i].dian);
        GNode* p = g[i].firstout;
        while (p){
            printf("%c,权重是%d,",g[p->t].dian,p->w);
            p = p->r_next;
        }
        printf("\n");
    }

    return 0;
}

// 我不行了，今天大失误，把几个数据搞混乱了，
// 首先节点结构存的是下标，所以比对的时候必须用下标比对
// 其次，必须要注意每次换行都要用getchar（）函数吞一下否则会引起不空估量的后果
// 

// 头，尾，权
/*
4 5
ABCD
B A 3
D A 6
C A 0
C B 9
C D 4
*/