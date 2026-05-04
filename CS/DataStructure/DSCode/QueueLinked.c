#include <stdio.h>
#include <stdlib.h>

typedef int Data;

typedef struct QNode{
    Data data;
    struct QNode* next;
}QNode;

typedef struct LinkedQueue{
    QNode* f; // 头
    QNode* r; // 尾部
}LinkedQueue;

// 初始化队列
LinkedQueue init_linked_queue(){
    // 声明队列
    LinkedQueue q;
    // 声明一个头结点
    QNode* h = (QNode*)malloc(sizeof(QNode));
    // 初始状态链表的头和尾都指向同一个位置
    h->next = NULL;
    q.f = h;
    q.r = h;
    return q;
}

// 入队
void en_linked_queue(LinkedQueue* q, Data k){
    QNode* new_node = (QNode*)malloc(sizeof(QNode));
    new_node->data = k;
    new_node->next = q->r->next;
    // 将新节点连到队尾
    q->r->next = new_node;
    // 更新尾指针
    q->r = new_node;
    // 完成入队操作，也就是尾差法，只不过是有尾指针的尾差法
}

// 出队
void de_linked_queue(LinkedQueue* q){
    if(q->f->next == NULL){
        printf("队列为空无法出队\n");
        return;
    }
    // 记录被删除的节点
    QNode* p = q->f->next;
    // 如果出队的元素是最后一个元素了，尾指针也要指向头了
    if(q->r == p){q->r = q->f;}
    // 这一步一定不能搞错是f指向的这个节点的指针域指向空或者指向下一个节点
    // f指向p指向的节点
    q->f->next = p->next;
    // 删除对应节点
    free(p);
    // 防止野指针
    p = NULL;
    // 完成出队操作也就是删除首元节点
}

Data get_first_data(LinkedQueue* q){
    if(q->f->next == NULL){
        printf("队列为空没有元素\n");
        return 114514;
    }
    return q->f->next->data;
}

Data get_rear_data(LinkedQueue* q){
    if(q->f->next == NULL){
        printf("队列为空没有元素\n");
        return 114514;
    }
    return q->r->data;
}

void printf_first_and_rear_data(LinkedQueue* q){
    Data first = get_first_data(q);
    Data rear = get_rear_data(q);
    if(first == 114514){
        printf("没有元素无法打印\n");
        return;
    }
    printf("队首元素是%d\n",first);
    printf("队尾元素是%d\n",rear);
}


int main(){
    LinkedQueue queue1 = init_linked_queue();
    en_linked_queue(&queue1,1);
    printf("队尾是%d\n",queue1.r->data);
    de_linked_queue(&queue1);
    printf_first_and_rear_data(&queue1);
    en_linked_queue(&queue1,1);
    en_linked_queue(&queue1,2);
    en_linked_queue(&queue1,3);
    en_linked_queue(&queue1,4);
    printf_first_and_rear_data(&queue1);
    de_linked_queue(&queue1);
    printf_first_and_rear_data(&queue1);
    de_linked_queue(&queue1);
    printf_first_and_rear_data(&queue1);
    de_linked_queue(&queue1);
    printf_first_and_rear_data(&queue1);
    de_linked_queue(&queue1);
    printf_first_and_rear_data(&queue1);

    return 0;
}