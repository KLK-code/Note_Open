#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node* next;
    struct Node* pre;
}Node, *LinkedList;

// 初始化链表，带头结点
LinkedList init_linked_list();
// 头插法
LinkedList head_insert(LinkedList L,int k);
// 尾差法
LinkedList tail_insert(LinkedList L, int k);
// 指定元素m后方插入元素k
LinkedList any_insert(LinkedList L,int m, int k);
// 删除指定元素k
LinkedList delete_node(LinkedList L, int k);
// 修改指定元素的值
LinkedList update_node(LinkedList L, int old, int new);
// 查找元素
Node * find_node(LinkedList L, int k);


// 打印链表
void show(LinkedList L);

int main(){
    printf("==========  双向链表 (DoublyLinkList) 极限测试 ==========\n");
    LinkedList L = init_linked_list();

    // [测试1] 构造链表
    L = head_insert(L, 10);
    L = tail_insert(L, 20);
    L = tail_insert(L, 30);
    L = any_insert(L, 20, 25);
    show(L); // [10, 20, 25, 30]

    // [测试2] 删除尾节点 (崩溃点测试)
    // 这是最危险的情况，如果没修复，这里会直接崩溃
    printf("\n--- [测试2] 删除尾节点 (30) ---\n");
    L = delete_node(L, 30);
    show(L); // 期望: 10 20 25

    // [测试3] 删除中间节点
    printf("\n--- [测试3] 删除中间节点 (20) ---\n");
    L = delete_node(L, 20);
    show(L); // 期望: 10 25

    // [测试4] 删除不存在的
    printf("\n--- [测试4] 删除不存在的 (999) ---\n");
    L = delete_node(L, 999);
    show(L);

    // [测试5] 双向指针完整性检查
    printf("\n--- [测试5] 双向指针回溯检查 ---\n");
    Node* p = L;
    while(p->next != NULL) p = p->next; // 走到尾部
    
    printf("反向遍历: ");
    while(p != NULL && p->pre != NULL){ // 不打印头结点的数据
        printf("%d <- ", p->data);
        p = p->pre;
    }
    printf("[HEAD]\n");

    printf("\n==========  测试结束 ==========\n");
    return 0;
}
// 初始链表，带头结点
LinkedList init_linked_list(){
    Node* head = (Node *)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    head->next = NULL;
    head->pre = NULL;
    return head;
}

LinkedList head_insert(LinkedList L,int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    s->next = L->next;
    s->pre = L;
    if(s->next != NULL) s->next->pre = s;
    L->next = s;
    return L;
}

LinkedList tail_insert(LinkedList L, int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    Node* p = L;
    // 通过尾节点的指针域为空这个特性来找到尾节点
    while(p->next != NULL){
        p = p->next;
    }
    s->next = p->next;
    s->pre = p;
    p->next = s;
    return L;
}

LinkedList any_insert(LinkedList L,int m, int k){
    Node *p = find_node(L,m);
    if(p == NULL) return L;
    Node *s = (Node*)malloc(sizeof(Node));
    s->data = k;
    s->next = p->next;
    s->pre = p;
    if(s->next != NULL) s->next->pre = s;
    p->next = s;
    return L;
}

LinkedList delete_node(LinkedList L, int k){
    Node * p = L;
    // 找到指定节点
    while(p != NULL && p->data != k){
        p = p->next;
    }
    if(p == NULL) return L;
    p->pre->next = p->next;
    if(p->next != NULL)p->next->pre = p->pre;
    free(p);
    p = NULL;

    return L;
}

LinkedList update_node(LinkedList L, int old, int new){
    Node*p = find_node(L, old);
    p->data = new;
    return L;
}

Node * find_node(LinkedList L, int k){
    Node* p = L->next;
    // 先判断p->next是否为空的好处是，既可以在链表为空时，不用额外单独考虑，
    // 其次就是在没找到时，也可以直接就跳出循环了，一举两得
    while(p != NULL&&p->data != k){
        p = p->next;
    }
    if(p != NULL){
        printf("找到%d了\n",k);
    }
    else{
        printf("没有元素%d\n",k);
    }
    return p;
}

void show(LinkedList L){
    Node* p = L->next;
    int count = 0;
    // 必须到p为空才能停止，如果是p->next为空停止的话，会刚好就是到了最后一个节点就不执行print了那样就没起到应有的效果
    while(p != NULL){
        printf("%d\t",p->data);
        p = p->next;
        count++;
        if(count == 5){
            printf("\n");
        }
    }
    printf("\n");
}