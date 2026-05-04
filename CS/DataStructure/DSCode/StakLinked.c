#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int Data;
typedef struct Node{
    // 链栈元素应该有数据域和指针域
    Data data;
    struct Node *next;
}SNode, *LinkStak;

// 初始化链式栈(带头节点)
LinkStak init_link_stack(){
    SNode* head = (SNode*)malloc(sizeof(SNode));
    head->next = NULL;
    return head;
}

// 入栈
LinkStak push(LinkStak L, Data data){
    SNode*s  = (SNode*)malloc(sizeof(SNode));
    s->data = data;
    s->next = L->next;
    L->next = s;
    return L;
}

// 判空
bool is_empty(LinkStak L){
    if(L->next == NULL){
        return true;
    }
    return false;
}

// 出栈
LinkStak pop(LinkStak L){
    if(is_empty(L)){
        printf("栈已空,无法出栈\n");
        return L;
    }
    SNode* s = L->next;
    L->next = s->next;
    free(s);
    s = NULL;
    return L;
}

Data get_top_data(LinkStak L){
    if(is_empty(L)){
        printf("栈已空,无法出栈\n");
        return 114514;
    }
    return L->next->data;
}

void print_top_data(LinkStak L){
    Data top_data = get_top_data(L);
    if (top_data == 114514){
        printf("栈已空，没有元素可打印\n");
        return;
    }
    printf("栈顶元素是%d\n", top_data);
}

int main()
{
    LinkStak stack = init_link_stack();
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    push(stack, 40);
    push(stack, 50);
    pop(stack);
    pop(stack);
    pop(stack);
    pop(stack);
    pop(stack);
    print_top_data(stack);

    return 0;
}