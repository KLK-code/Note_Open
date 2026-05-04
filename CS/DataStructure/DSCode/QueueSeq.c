#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int Data;
const size_t init_capacity = 10;

typedef struct SeqQueue{
    // 声明一个指针，利用动态数组实现队列数据存储
    Data* data;
    // 队尾指针r，指向队尾（仅仅只是个索引，不是真的指针）
    int r;
    // 队首指针f
    int f;
    // 存储队列的数组的容量
    size_t capacity;
}SeqQueue;

// 初始化队列
SeqQueue init_queue(){
    SeqQueue q;
    q.capacity = init_capacity;
    q.data = (Data*)malloc(sizeof(Data) * q.capacity);
    q.r = -1;
    q.f = 0;
    // 这样子用值传递和返回值来实现的原理是这样的
    // 返回的是个结构体，外部可以拿到q这个结构体里面数据也就是r，f，capacity，还有data这个指针
    // 于是外部的SeqQueue结构体就被赋值成初始化状态了
    return q; 
}
// 判空
bool is_empty(SeqQueue* q){
    return q->r == q->f - 1;
}

// 判满
bool is_full(SeqQueue* q){
    return q->r == q->capacity-1;
}


// 入队
void seq_queue_append(SeqQueue *q, Data k){
    if (is_full(q)){
        printf("队列已经满了，无法加载\n");
        return;
    }
    q->data[++q->r] = k;
}

// 出队
void seq_queue_pop(SeqQueue *q){
    if(is_empty(q)){
        printf("队列已空，没元素可以出队\n");
        return;
    }
    q->f++;
}
// 获取队首数据
Data get_first(SeqQueue q){
    if(is_empty(&q)){
        return 114514;
    }
    return q.data[q.f];
}

// 获取队尾数据
Data get_rear(SeqQueue q){
    if (is_empty(&q)){
        return 114514;
    }
    return q.data[q.r];
}

// 打印队首队尾数据
void print_f_and_r(SeqQueue q){
    Data first_data = get_first(q);
    Data rear_data = get_rear(q);
    if(first_data == 114514){
        printf("队列已空，队首队尾没有数据\n");
        return;
    }
    printf("队首元素是%d\n", first_data);
    printf("队尾元素是%d\n", rear_data);
}

int main(){
    SeqQueue queue1 = init_queue();
    seq_queue_append(&queue1, 10);
    seq_queue_append(&queue1, 20);
    seq_queue_append(&queue1, 30);
    seq_queue_append(&queue1, 40);
    seq_queue_append(&queue1, 50);
    seq_queue_append(&queue1, 60);
    seq_queue_append(&queue1, 70);
    seq_queue_append(&queue1, 80);
    seq_queue_append(&queue1, 90);
    seq_queue_append(&queue1, 100);
    seq_queue_append(&queue1, 1140);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    seq_queue_append(&queue1, 1140);
    print_f_and_r(queue1);
    seq_queue_append(&queue1, 1140);

    return 0;
}