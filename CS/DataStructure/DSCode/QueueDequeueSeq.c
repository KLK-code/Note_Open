#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int Data;
const size_t init_capacity = 10;

typedef struct DeQueueSeq{
    // 声明一个指针，利用动态数组实现队列数据存储
    Data *data;
    // 队列的左端指针r，指向队尾（仅仅只是个索引，不是真的指针）
    int r;
    // 队列的左端指针f
    int l;
    int size;
    // 存储队列的数组的容量
    size_t capacity;
} DeQueueSeq;

// 初始化队列
DeQueueSeq init_queue(){
    DeQueueSeq q;
    q.capacity = init_capacity;
    q.data = (Data *)malloc(sizeof(Data) * q.capacity);
    q.r = 0;
    q.l = 0;
    q.size = 0; // 初始时size是0
    return q;
}
// 判空
bool is_empty(DeQueueSeq *q){
    return q->l == q->r;
}

// 判满
bool is_full(DeQueueSeq *q){
    return q->size == q->capacity;
}

// 本次代码实现认为r指向真正右端的下一个节点，l指向真正的左端
// 左端入队
void Lendequeue_seq(DeQueueSeq *q, Data k){
    if (is_full(q)){
        printf("队列已经满了，无法加载\n");
        return;
    }
    q->l = (q->l - 1 + q->capacity) % q->capacity;
    q->data[q->l] = k;
}

// 右端入队
void Rendequeue_seq(DeQueueSeq *q, Data k){
    if (is_full(q)){
        printf("队列已经满了，无法加载\n");
        return;
    }
    q->data[q->r] = k;
    q->r = (q->r + 1 + q->capacity) % q->capacity;
}

// 左端出队
void Lddequeue_seq(DeQueueSeq *q){
    if (is_empty(q)){
        printf("队列已空，没元素可以出队\n");
        return;
    }
    printf("%d从左端入队\n",q->data[q->l]);
    q->l = (q->l + 1 + q->capacity) % q->capacity;
}

// 右端出队
void Rddequeue_seq(DeQueueSeq *q){
    if (is_empty(q)){
        printf("队列已空，没元素可以出队\n");
        return;
    }
    printf("%d从右端入队\n",q->data[(q->r - 1 + q->capacity) %q->capacity]);
    q->r = (q->r - 1 + q->capacity) % q->capacity;
}
// 获取左端数据
Data get_l(DeQueueSeq q){
    if (is_empty(&q)){
        return 114514;
    }
    return q.data[q.l];
}

// 获取右端数据
Data get_r(DeQueueSeq q){
    if (is_empty(&q)){
        return 114514;
    }
    // return q.data[q.r-1];
    // 如果直接返回q.r-1会有无符号整形溢出问题，同时也无法访问到真正的数据
    // 例如现在r循环了一整圈r = 0，但是r - 1实际上是想访问capacity - 1（首尾相接）
    return q.data[((q.r - 1 + q.capacity) % q.capacity)];
}


int main()
{
    DeQueueSeq dequeueseq = init_queue();
    Lendequeue_seq(&dequeueseq, 10);
    Lendequeue_seq(&dequeueseq, 20);
    Lendequeue_seq(&dequeueseq, 30);
    Lendequeue_seq(&dequeueseq, 40);
    Lendequeue_seq(&dequeueseq, 50);
    Rendequeue_seq(&dequeueseq, 60);
    Rendequeue_seq(&dequeueseq, 70);
    Rendequeue_seq(&dequeueseq, 80);
    Rendequeue_seq(&dequeueseq, 90);
    Lddequeue_seq(&dequeueseq);
    Lddequeue_seq(&dequeueseq);
    Lddequeue_seq(&dequeueseq);
    Lddequeue_seq(&dequeueseq);
    Lddequeue_seq(&dequeueseq);
    Lddequeue_seq(&dequeueseq);
    Rddequeue_seq(&dequeueseq);
    Rddequeue_seq(&dequeueseq);
    Rddequeue_seq(&dequeueseq);
    Rddequeue_seq(&dequeueseq);
    

    return 0;
}