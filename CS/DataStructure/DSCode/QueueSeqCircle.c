#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int Data;
const size_t init_capacity = 10;

typedef struct SeqCicleQueue
{
    // 声明一个指针，利用动态数组实现队列数据存储
    Data *data;
    // 队尾指针r，指向队尾（仅仅只是个索引，不是真的指针）
    int r;
    // 队首指针f
    int f;
    // 存储队列的数组的容量
    size_t capacity;
} SeqCicleQueue;

// 初始化队列
SeqCicleQueue init_queue()
{
    SeqCicleQueue q;
    q.capacity = init_capacity;
    q.data = (Data *)malloc(sizeof(Data) * q.capacity);
    q.r = 0;
    q.f = 0;
    // 这样子用值传递和返回值来实现的原理是这样的
    // 返回的是个结构体，外部可以拿到q这个结构体里面数据也就是r，f，capacity，还有data这个指针
    // 于是外部的SeqQueue结构体就被赋值成初始化状态了
    return q;
}
// 判空
bool is_empty(SeqCicleQueue *q)
{
    return q->f == q->r;
}

// 判满
bool is_full(SeqCicleQueue *q)
{
    return ((q->r + 1) % q->capacity) == q->f;
}

// 本次代码实现认为r指向真正右端的下一个节点
// 入队
void seq_queue_append(SeqCicleQueue *q, Data k)
{
    if (is_full(q))
    {
        printf("队列已经满了，无法加载\n");
        return;
    }
    q->data[q->r] = k;
    q->r = (q->r + 1) % q->capacity;
}

// 出队
void seq_queue_pop(SeqCicleQueue *q)
{
    if (is_empty(q))
    {
        printf("队列已空，没元素可以出队\n");
        return;
    }
    q->f = (q->f + 1) % q->capacity;
}
// 获取队首数据
Data get_first(SeqCicleQueue q)
{
    if (is_empty(&q))
    {
        return 114514;
    }
    return q.data[q.f];
}

// 获取队尾数据
Data get_rear(SeqCicleQueue q)
{
    if (is_empty(&q))
    {
        return 114514;
    }
    // return q.data[q.r-1];
    // 如果直接返回q.r-1会有无符号整形溢出问题，同时也无法访问到真正的数据
    // 例如现在r循环了一整圈r = 0，但是r - 1实际上是想访问capacity - 1（首尾相接）
    return q.data[((q.r - 1 + q.capacity) % q.capacity)];
}

// 打印队首队尾数据
void print_f_and_r(SeqCicleQueue q)
{
    Data first_data = get_first(q);
    Data rear_data = get_rear(q);
    if (first_data == 114514)
    {
        printf("队列已空，队首队尾没有数据\n");
        return;
    }
    printf("队首元素是%d\n", first_data);
    printf("队尾元素是%d\n", rear_data);
}

int main()
{
    SeqCicleQueue queue1 = init_queue();
    seq_queue_append(&queue1, 10);
    seq_queue_append(&queue1, 20);
    seq_queue_append(&queue1, 30);
    seq_queue_append(&queue1, 40);
    seq_queue_append(&queue1, 50);
    seq_queue_append(&queue1, 60);
    seq_queue_append(&queue1, 70);
    seq_queue_append(&queue1, 80);
    seq_queue_append(&queue1, 90);
    // seq_queue_append(&queue1, 100);
    // seq_queue_append(&queue1, 1140);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    // seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    seq_queue_pop(&queue1);
    print_f_and_r(queue1);
    seq_queue_append(&queue1, 90);
    seq_queue_append(&queue1, 70);
    seq_queue_append(&queue1, 80);
    printf("queue1.r = %d\n",queue1.r);
    printf("queue1.f = %d\n",queue1.f);
    print_f_and_r(queue1);
    return 0;
}