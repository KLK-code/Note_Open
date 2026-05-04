#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/// @brief 队列的结构 ////
typedef int Data;

typedef struct DQNode{
    Data data;
    struct DQNode* next;
    struct DQNode* pre;
}QNode;

typedef struct DeQueue{
    QNode* l; // 头
    QNode* r; // 尾部
}DeQueue;

// 初始化队列
DeQueue init_dequeue(){
    // 声明队列
    DeQueue q;
    // 声明一个头结点
    QNode* h = (QNode*)malloc(sizeof(QNode));
    // 初始状态链表的头和尾都指向同一个位置
    h->next = NULL;
    h->pre = NULL;
    q.l = h;
    q.r = h;
    return q;
}
// 本次代码实现认为r指向真正右端的下一个节点，l指向真正的左端
// 左端入队
void Lendequeue(DeQueue* q, Data k){
    // 创建新节点
    QNode* new_node = (QNode*)malloc(sizeof(QNode));
    new_node->data = k;
    new_node->next = q->l;
    new_node->pre = NULL;
    // 将新节点插到队列左侧
    q->l->pre = new_node;
    q->l = new_node;
    // printf("%d从左端入队\n",q->l->data);
}

// 右端入队
void Rendequeue(DeQueue* q, Data k){
    q->r->data = k;
    // 创建新节点
    QNode* new_node = (QNode*)malloc(sizeof(QNode));
    new_node->next = NULL;
    new_node->pre = q->r;
    // 将新节点插到队列右侧
    q->r->next = new_node;
    q->r = new_node;
    // printf("%d从右端入队\n",q->r->pre->data);
}

// 左端出队
void Ldelete_dequeue(DeQueue* q){
    if(q->r == q->l){
        printf("队列已空,无法出队\n");
        return;
    }
    QNode* p = q->l;
    q->l = q->l->next;
    q->l->pre = NULL;
    // printf("%d从左端出队\n",p->data);
    free(p);
    p = NULL;
}

// 右端出队
void Rdelete_dequeue(DeQueue* q){
    if(q->r == q->l){
        printf("队列已空,无法出队\n");
        return;
    }
    QNode* p = q->r;
    q->r = q->r->pre;
    q->r->next = NULL;
    printf("%d从右端出队\n",p->pre->data);
    free(p);
    p = NULL;
}

Data get_l(DeQueue* q){
    if(q->l == q->r){
        printf("队列为空没有元素\n");
        return 114514;
    }
    return q->l->data;
}

Data get_r(DeQueue* q){
    if(q->l == q->r){
        printf("队列为空没有元素\n");
        return 114514;
    }
    return q->r->pre->data;
}

bool is_empty(DeQueue *q){
    if(q->l == q->r){
        printf("队列为空没有元素\n");
        return true;
    }
    return false;
}


// ----------------------队列的结构---------------------


// 此代码以无向图为例。n个点 m条边 n<=100  0<=w<=10000
int n,m;
// inf则是无效权值,这里认为两点之间没有边就是无限远所以无效权值：则是最大有效值+1
const int inf = 10001;
char v[105];
int g[105][105];
int capacity = 105; // 初始容量
int is_visit[105]; // 用于判断是否该节点是否已经访问过 

int find_index(char x){
    int i = 0;
    for(; i < n; i++){
        if(v[i] == x){
            break;
        }
    }
    if(i > n){
        printf("图中没有该数据");
        return -1;
    }
    return i;
}

void BFS(int index){
    
    DeQueue q = init_dequeue();
    Rendequeue(&q,index);// 队尾入队
    is_visit[index] = 1;
    while (!is_empty(&q)){
        int x = get_l(&q);
        Ldelete_dequeue(&q); // 队首出队
        printf("%c",v[x]);
        for(int j = 0; j < n; j++){
            if(g[x][j] != inf && is_visit[j] == 0){
                // 如果！= inf说明有边,同时is_visit[j] == 0说明没有被访问过
                Rendequeue(&q,j);
                is_visit[j] = 1;
            }
        }
    }

}

int main(){
    scanf("%d %d",&n,&m);
    getchar();
    for(int i = 0; i < n; i++){
        scanf("%c",&v[i]);
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            g[i][j] = inf;
        }
    }
    for(int i = 0; i < n; i++){
        for(int j = 1; j <= n; j++){
            printf("%d ",g[i][j]);
        }
        printf("\n");
    }
    char x,y;
    int w;
    
    for(int i = 0; i < m; i++){
        getchar();
        scanf("%c %c %d",&x,&y,&w);
        int xi = find_index(x);
        int yi = find_index(y);
        g[xi][yi] = g[yi][xi] = w;
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%d\t",g[i][j]);
        }
        printf("\n");
    }
    for(int i = 0; i < n;i++){
        if(is_visit[i] == 0){
            BFS(i);
        }
    }

    return 0;
}
/*
4 5
ABCD
A B 3
A D 6
A C 0
B D 9
D C 4
*/


/*
50 65
ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwx
A B 10
B C 5
C D 2
D A 7
A E 12
E F 3
F G 8
G H 4
H I 9
I J 1
J A 6
B K 11
K L 13
L M 14
M N 15
N O 16
O P 17
P Q 18
Q R 19
R S 20
S T 21
T U 22
U V 23
V W 24
W X 25
X Y 26
Y Z 27
Z a 28
a b 29
b c 30
d e 1
e f 2
f g 3
g h 4
h i 5
i j 6
j k 7
k l 8
l m 9
m n 10
n o 11
o p 12
p q 13
q r 14
s t 1
t u 2
u v 3
v w 4
w s 5
A C 100
B D 100
E G 100
F H 100
I K 100
L N 100
O Q 100
R T 100
U W 100
X Z 100
a c 100
d f 100
g i 100
j l 100
m o 100
p r 100
 */

