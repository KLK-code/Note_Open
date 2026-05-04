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
    LinkedList L = NULL;
    printf("========== 双向循环链表 极限测试 ==========\n\n");

    // 1. 初始化
    L = init_linked_list();
    printf("[1] 初始化链表\n");
    // 检查循环特性: 头结点的 next 和 pre 都应该指向自己
    if(L->next == L && L->pre == L) 
        printf("     成功: 空链表自循环正常 (Head->next==Head)\n");
    else 
        printf("     失败: 链表未闭环\n");

    // 2. 头插法测试
    printf("\n[2] 头插法测试 (插入 1, 2, 3)\n");
    L = head_insert(L, 1);
    L = head_insert(L, 2);
    L = head_insert(L, 3);
    printf("    预期输出: 3\t2\t1\n");
    printf("    实际输出: ");
    show(L);
    
    // 检查头插后的循环完整性 (关键点)
    // 现在的尾巴应该是 1，L->pre 应该指向 1
    if(L->pre->data == 1 && L->next->data == 3)
        printf("     循环指针检查通过 (Head->pre 指向尾部 1)\n");
    else
        printf("     循环指针断裂! Head->pre 应该指向 1，实际指向 %d\n", L->pre->data);


    // 3. 尾插法测试
    printf("\n[3] 尾插法测试 (插入 4, 5)\n");
    L = tail_insert(L, 4);
    L = tail_insert(L, 5);
    printf("    预期输出: 3\t2\t1\t4\t5\n");
    printf("    实际输出: ");
    show(L);
    // 检查尾插后的循环完整性
    if(L->pre->data == 5)
        printf("     尾指针更新正确 (Head->pre 指向 5)\n");
    else
        printf("     尾指针更新失败\n");


    // 4. 任意位置插入测试
    printf("\n[4] 任意插入测试 (在 1 后面插入 99)\n");
    L = any_insert(L, 1, 99);
    printf("    预期输出: 3\t2\t1\t99\t4\t5\n");
    printf("    实际输出: ");
    show(L);
    // 检查双向连接是否断裂
    Node* p99 = find_node(L, 99);
    if(p99 != L && p99->pre->data == 1 && p99->next->data == 4)
        printf("     双向链接正常 (1 <-> 99 <-> 4)\n");
    else
        printf("     双向链接断裂!\n");


    // 5. 修改测试
    printf("\n[5] 修改测试 (把 3 改为 33)\n");
    L = update_node(L, 3, 33);
    show(L);


    // 6. 删除测试 (覆盖三种情况)
    printf("\n[6] 删除测试\n");
    
    // 6.1 删除中间节点
    printf("    -> 删除中间节点 99\n");
    delete_node(L, 99);
    
    // 6.2 删除头节点 (33) - 这是一个容易崩的地方
    printf("    -> 删除第一个数据节点 33\n");
    delete_node(L, 33);
    
    // 6.3 删除尾节点 (5) - 如果尾指针没维护好，这里会出错
    printf("    -> 删除尾节点 5\n");
    delete_node(L, 5);

    printf("    预期输出: 2\t1\t4\n");
    printf("    实际输出: ");
    show(L);

    // 7. 最终循环闭环检查
    printf("\n[7] 最终结构体检\n");
    // 此时链表应该是: Head <-> 2 <-> 1 <-> 4 <-> Head
    // 检查 Head->pre 是否是 4
    if(L->pre->data == 4 && L->next->data == 2)
        printf("     完美! 链表首尾相接正常。\n");
    else
        printf("     警告: 链表结构已损坏。\n");
        

    return 0;
    // printf("==========  BUG 验证现场 ==========\n\n");

    // // 1. 初始化
    // LinkedList L = init_linked_list();
    
    // // 给头结点一个特殊的标记值，方便识别
    // // (注意：您的init没有初始化data，这里手动赋值以便观察)
    // L->data = -999; 

    // // 2. 插入第一个元素
    // printf("[步骤1] 执行 head_insert(L, 1)...\n");
    // L = head_insert(L, 1);

    // // --- 验证时刻 ---
    // // 理论上：双向循环链表里，Head的前驱(pre)应该是刚刚插入的节点(1)
    // // 实际上：您的代码漏了更新 L->pre，它还指着自己(-999)
    
    // Node* tail = L->pre; // 获取头结点认为的“尾巴”

    // printf("    -> 正向检查 (Head->next): %d\t[OK]\n", L->next->data);
    // printf("    -> 反向检查 (Head->pre) : %d\t", tail->data);

    // if (tail->data == 1) {
    //     printf("[OK] 指针正确！\n");
    // } else {
    //     printf("[ERROR]  严重错误！\n");
    //     printf("       预期是指向尾节点 (1)\n");
    //     printf("       实际指向了头结点本身 (%d)\n", tail->data);
    //     printf("       (原因：head_insert 中没有更新头结点的 pre 指针)\n");
    // }

    // printf("\n------------------------------------------------\n");

    // // 3. 再次尝试尾插法
    // printf("[步骤2] 执行 tail_insert(L, 2)...\n");
    // L = tail_insert(L, 2);
    // // 此时链表应该是: HEAD <-> 1 <-> 2 <-> HEAD
    // // L->pre 应该是 2

    // tail = L->pre; // 再次获取头结点认为的“尾巴”
    
    // printf("    -> 反向检查 (Head->pre) : %d\t", tail->data);

    // if (tail->data == 2) {
    //     printf("[OK] 指针正确！\n");
    // } else {
    //     printf("[ERROR]  严重错误！\n");
    //     printf("       预期是指向新尾节点 (2)\n");
    //     printf("       实际指向了 (%d)\n", tail->data);
    //     printf("       (原因：tail_insert 中也没有更新 L->pre)\n");
    // }

    // printf("\n========== 测试结束 ==========\n");
    // return 0;
}
// 初始链表，带头结点
LinkedList init_linked_list(){
    Node* head = (Node *)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    head->next = head;
    head->pre = head;
    return head;
}

LinkedList head_insert(LinkedList L,int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    s->next = L->next;
    s->pre = L;
    // if(s->next != L) s->next->pre = s
    // 双向循环链表中不需要判断什么空不空的问题了，必须要执行 s->next->pre = s;
    s->next->pre = s;
    L->next = s;
    return L;
}

LinkedList tail_insert(LinkedList L, int k){
    Node* s = (Node*)malloc(sizeof(Node));
    // if(head == NULL) return NULL;
    s->data = k;
    Node* p = L;
    // 通过尾节点的指针域为头指针这个特性来找到尾节点
    while(p->next != L){
        p = p->next;
    }
    s->next = p->next;
    s->pre = p;
    s->next->pre = s;
    p->next = s;
    return L;
}

LinkedList any_insert(LinkedList L,int m, int k){
    Node *p = find_node(L,m);
    if(p == L) return L;
    Node *s = (Node*)malloc(sizeof(Node));
    s->data = k;
    s->next = p->next;
    s->pre = p;
    s->next->pre = s;
    p->next = s;
    return L;
}

LinkedList delete_node(LinkedList L, int k){
    Node * p = find_node(L,k);
    if(p == L) return L;
    p->pre->next = p->next;
    p->next->pre = p->pre;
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