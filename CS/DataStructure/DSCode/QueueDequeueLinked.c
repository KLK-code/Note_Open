#include <stdio.h>
#include <stdlib.h>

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
    printf("%d从左端入队\n",q->l->data);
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
    printf("%d从右端入队\n",q->r->pre->data);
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
    printf("%d从左端出队\n",p->data);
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



int main(){
    
    DeQueue dequeue = init_dequeue();
    Lendequeue(&dequeue,1);
    printf("队尾是%d\n",dequeue.r->pre->data);
    Lendequeue(&dequeue,1);
    Lendequeue(&dequeue,2);
    Lendequeue(&dequeue,3);
    Rendequeue(&dequeue,4);
    Rendequeue(&dequeue,5);
    Rendequeue(&dequeue,6);
    Rendequeue(&dequeue,7);
    Ldelete_dequeue(&dequeue);
    Ldelete_dequeue(&dequeue);
    Ldelete_dequeue(&dequeue);
    Rdelete_dequeue(&dequeue);
    Rdelete_dequeue(&dequeue);
    Rdelete_dequeue(&dequeue);
    Rdelete_dequeue(&dequeue);
    Rdelete_dequeue(&dequeue);
    Ldelete_dequeue(&dequeue);
    Ldelete_dequeue(&dequeue);
    

    return 0;
}