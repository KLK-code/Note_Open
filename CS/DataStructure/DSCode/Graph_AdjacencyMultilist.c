// 多重邻接表



#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


// 此代码以无向图为例。n个点 m条边 n<=100  0<=w<=10000
int n,m;
// inf则是无效权值,这里认为两点之间没有边就是无限远所以无效权值：则是最大有效值+1
const int inf = 10001;
bool is_visit[105];
typedef char GDada;


// 链表节点结构
typedef struct GNode{
    // 边的左顶点
    int left;
    // 指向左顶点的下一条的指针
    struct GNode*left_next;
    // 边的右顶点
    int right;
    // 指向右顶点的下一条的指针
    struct GNode*right_next;
    // 边的权值
    int w;
}GNode;
// Graph_AdjacencyMultilist.c
struct Graph_AdjacencyMultilist{
    // 图的节点数据
    GDada dian;
    //指向该节点的第一条边的指针
    GNode* first;
}g[105];

typedef struct Graph_AdjacencyMultilist GD;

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

GNode* create_bian(int l,int r,int w){
    GNode* new_bian = (GNode*)malloc(sizeof(GNode));
    new_bian->left = l;
    new_bian->right = r;
    new_bian->left_next = NULL;
    new_bian->right_next = NULL;
    new_bian->w = w;
    return new_bian;
}


int main(){

    scanf("%d %d", &n, &m);
    for(int i = 0; i < n; i++) {
        scanf(" %c", &g[i].dian); 
        g[i].first = NULL;
    }

    char x, y;
    int w;
    for(int i = 0; i < m; i++) {
        // 此处可以对比邻接表，无向图的邻接表存的是邻接点
        // 并且是实实在在占据两个节点空间的
        // 但是多重邻接表不能这样，多重邻接表的链表结构是存的边
        // 所以只能create一个节点，并让两个指针都指向这里
        getchar();
        scanf("%c %c %d", &x, &y, &w) == 3;
        int xi = find_index(x);
        int yi = find_index(y);
        GNode* p = create_bian(xi,yi,w);
        p->left_next = g[xi].first;
        g[xi].first = p;
        p->right_next = g[yi].first;
        g[yi].first = p;
        
    }
    for(int i = 0; i < n; i++){
        printf("%d是%c它的邻接点有:",i,g[i].dian);
        GNode* p = g[i].first;
        while (p){
            int ans_idx = 0;
            GNode* pre = p;
            if(i == p->left){
                ans_idx = p->right;
                p = p->left_next;
            }else{
                ans_idx = p->left;
                p = p->right_next;
            }
            printf("%c,权重是%d,",g[ans_idx].dian,pre->w);
        }
        printf("\n");
    }

    return 0;
}

// 我不行了，今天大失误，把几个数据搞混乱了，
// 首先节点结构存的是下标，所以比对的时候必须用下标比对
// 其次，必须要注意每次换行都要用getchar（）函数吞一下否则会引起不空估量的后果
// 


/*
4 5
ABCD
A B 3
A D 6
A C 0
B D 9
D C 4
*/