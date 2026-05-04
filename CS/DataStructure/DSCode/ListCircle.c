#include <stdio.h>
#include <stdlib.h>

typedef struct LNode
{
    int data;
    struct LNode* next;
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
   printf("========== 循环单链表 (CircleList) 极限测试 ==========\n");
    
    LinkedList L = NULL;
    L = init_linked_list();
    printf("初始化完成。\n");

    // [测试1] 只有头结点的循环特性
    if(L->next == L) printf("空链表自循环检查通过\n");

    // [测试2] 构造链表
    L = head_insert(L, 10);
    L = tail_insert(L, 20);
    L = tail_insert(L, 30);
    L = any_insert(L, 20, 25);
    show(L); // [10, 20, 25, 30]

    // [测试3] 删除不存在的元素 (原代码崩溃点测试)
    printf("\n--- [测试3] 删除不存在的元素 (999) ---\n");
    L = delete_node(L, 999); 
    // 如果这里没崩，说明修复生效了
    show(L);

    // [测试4] 删除尾节点
    printf("\n--- [测试4] 删除尾节点 (30) ---\n");
    L = delete_node(L, 30);
    show(L);

    // [测试5] 删除头节点
    printf("\n--- [测试5] 删除头节点 (10) ---\n");
    L = delete_node(L, 10);
    show(L);

    // [测试6] 循环打印测试（看是否无限循环）
    printf("\n--- [测试6] 循环特性验证 ---\n");
    Node* p = L->next;
    int limit = 0;
    while(p != L && limit < 10) {
        // printf("%d ", p->data); 
        p = p->next;
        limit++;
    }
    if(p == L) printf("遍历能够正常回到 Head\n");
    else printf("链表断裂！\n");
    printf("\n========== 测试结束 ==========\n");
    return 0;
}
// 初始链表，带头结点
LinkedList init_linked_list(){
    Node* head = (Node *)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    head->next = head;
    return head;
}

LinkedList head_insert(LinkedList L,int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    s->next = L->next;
    L->next = s;
    return L;
}

LinkedList tail_insert(LinkedList L, int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    Node* p = L;
    // 通过尾节点的指针域为空这个特性来找到尾节点
    while(p->next != L){
        p = p->next;
    }
    s->next = p->next;
    p->next = s;
    return L;
}

LinkedList any_insert(LinkedList L,int m, int k){
    Node *p = find_node(L,m);
    if(p == L) return L;
    Node *s = (Node*)malloc(sizeof(Node));
    s->data = k;
    s->next = p->next;
    p->next = s;
    return L;
}

LinkedList delete_node(LinkedList L, int k){
    Node * p = L;
    // 找到指定节点的前驱节点
    while(p->next != L && p->next->data != k){
        p = p->next;
    }
    if(p->next == L) return L;
    Node* q = p->next;
    p->next = q->next;
    free(q);
    // 防止野指针
    q = NULL;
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
    while(p != L&&p->data != k){
        p = p->next;
    }
    if(p != L){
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
    while(p != L){
        printf("%d\t",p->data);
        p = p->next;
        count++;
        if(count == 5){
            printf("\n");
        }
    }
    printf("\n");
}