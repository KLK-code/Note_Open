#include <stdio.h>
#include <stdlib.h>

typedef int Data;
const int capacity = 10;


typedef struct Stack{
    int top; // 这只是一个索引
    Data* data; // 动态数组
}Stack;

// 初始化栈
Stack init_stack(){
    Stack s;
    s.top = -1;
    s.data = (Data*)malloc(sizeof(Data) * capacity);
    return s;
}

// 入栈
void stack_push_back(Stack* s, Data data){ 
    if(s->top >= capacity - 1){
        printf("容量已满\n");
        return;
    }
    s->data[++s->top] = data;
}

// 出栈
void stack_pop_out(Stack *s){
    if(s->top == -1){
        printf("栈已空\n");
        return;
    }
    s->top--;

}

Data get_data(Stack s){
    if (s.top == -1) {
        printf("栈已空\n");
        return 114514; // 栈空则返回这个臭数字
    }
    printf("顶部元素是%d\n", s.data[s.top]);
    return s.data[s.top];
}

int main(){
    
    Stack s = init_stack();
    stack_push_back(&s, 1);
    stack_push_back(&s, 2);
    stack_push_back(&s, 3);
    stack_push_back(&s, 4);
    stack_push_back(&s, 5);
    stack_push_back(&s, 6);
    stack_push_back(&s, 7);
    stack_push_back(&s, 8);
    stack_push_back(&s, 9);
    stack_push_back(&s, 10);
    stack_push_back(&s, 111);
    get_data(s);

    return 0;
}