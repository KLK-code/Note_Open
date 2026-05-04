#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 10

typedef int Data;

typedef struct{
    Data* data; // 指向存储数据的连续内存块（因为会用到malloc或者realloc来分配内存，所以是连续的内存块）；指向一个数组的手指地址（因为内存本身是连续的，同时[]会进行对于地址的计算，也就完美模拟出了一个数组）

    size_t size; // 元素个数

    size_t capacity; // 容量（内存空间）

}DynamicArray;

// ................函数声明.................

// 具体功能：创建并初始化一个动态数组   说白了就是根据给定的初始容量来分配内存
// 传入参数：size_t initial_capacity 即初始化容量
// 返回值：DynamicArray* arr 一个指向DynamicArray类型的指针
DynamicArray* create_array(size_t initial_capacity);


// 具体功能：销毁数组，释放内存   没什么好说的
// 传入参数：DynamicArray* arr   即要销毁的动态数组
// 返回值：void(无)
void destroy_array(DynamicArray* arr);

// ................辅助函数.................

// 一个内部辅助函数，如果采用分文件的形式编写应该加上static会更好
// 具体功能：重新分配内存，内存不足时用来扩容，占用内存过多时用来缩容
// 传入参数：DynamicArray *arr   需要重新分配内存的数组
//          size_t new_capacity 需要的新的容量
// 返回值：int  0 代表成功，-1 代表失败
int resize_array(DynamicArray *arr, size_t new_capacity);



// 1. 定义一个回调函数，告诉 print_array 怎么打印 int
void print_int(const void *data)
{
    // 强转为 int指针 并解引用
    printf("%d", *(const int *)data);
}

// ................辅助函数.................

// 具体功能：在数组末尾追加元素   类比链表中的尾插法
// 传入参数：DynamicArray* arr  要追加的元素的数组
//          Data value 该元素的值
// 返回值：int  0 代表成功，-1 代表失败
int array_append(DynamicArray* arr, Data value);

// 具体功能：读取(peek)指定的索引元素   没什么好说的
// 传入参数：DynamicArray* arr 要读取   的元素的数组
//          size_t index      要读取元素的索引
// 返回值: &(arr->data[index])   返回一个指针，以便能够检查是否成功，如果索引无效，返回NULL
Data *array_read(DynamicArray* arr,size_t index);


// 具体功能：更新指定的索引元素   说白了就是找到对应元素 直接覆盖
// 传入参数：DynamicArray* arr 要更新元素的数组
//          size_t index      要更新元素的索引
//          Data value        更新的值
// 返回值：int 类型 0表成功，-1表示失败
int array_update(DynamicArray *arr, size_t index, Data value);


// 具体功能：插入元素到指定索引位置
// 传入参数：DynamicArray* arr 要插入元素的数组
//          size_t index      要插入元素的索引
//          Data value        插入的值
// 返回值：int 类型 0表成功，-1表示失败
int array_insert(DynamicArray *arr, size_t index, Data value);


// 具体功能：删除指定的索引元素
// 传入参数：DynamicArray* arr 要删除元素的数组
//          size_t index      要删除元素的索引
// 返回值：int 类型 0表成功，-1表示失败
int array_delete(DynamicArray *arr, size_t index);

// 具体功能：打印数组
// 传入参数：const DynamicArray* arr 要打印的数组  只读不允许更改，所以用const
//          void (*print_func)(const void* data)  目前还不太懂，写完回来补
void print_array(const DynamicArray *arr, void (*print_func)(const void *data));



// ................函数声明.................



// ................main.................



// ................main 测试主逻辑.................

int main()
{
    printf("========== 1. 初始化数组 ==========\n");
    // 初始容量给小一点 (4)，方便观察扩容现象
    DynamicArray *my_array = create_array(4);
    print_array(my_array, print_int);

    printf("\n========== 2. 测试追加 (Append) & 自动扩容 ==========\n");
    // 插入 5 个元素，初始容量是 4，插入第 5 个时应该触发扩容 (4 -> 8)
    for (int i = 1; i <= 5; i++)
    {
        array_append(my_array, i * 10); // 10, 20, 30, 40, 50
        printf("追加 %d 成功 | ", i * 10);
        // 简单打印一下当前的容量变化
        printf("Size: %zu, Cap: %zu\n", my_array->size, my_array->capacity);
    }
    print_array(my_array, print_int);

    printf("\n========== 3. 测试读取 (Read) & 更新 (Update) ==========\n");
    // 读取索引 2 (应该 30)
    int *ptr = array_read(my_array, 2);
    if (ptr)
    {
        printf("索引 2 的值是: %d\n", *ptr);
    }

    // 更新索引 2 为 999
    printf("更新索引 2 的值为 999...\n");
    array_update(my_array, 2, 999);
    print_array(my_array, print_int);

    printf("\n========== 4. 测试插入 (Insert) ==========\n");
    // 头插
    printf("在索引 0 插入 5...\n");
    array_insert(my_array, 0, 5);

    // 中间插
    printf("在索引 3 插入 888...\n");
    array_insert(my_array, 3, 888);

    print_array(my_array, print_int); // 预期: 5, 10, 20, 888, 999, 40, 50

    printf("\n========== 5. 测试删除 (Delete) & 自动缩容 ==========\n");
    // 目前 Size 是 7，Capacity 应该还是 8

    printf("删除索引 0 (头部)...\n");
    array_delete(my_array, 0);
    print_array(my_array, print_int);

    printf("疯狂删除，触发缩容...\n");
    // 现在的元素: 10, 20, 888, 999, 40, 50 (共6个)
    // 我们删掉 4 个，剩 2 个。
    // 2 <= 8 / 4 (2 <= 2)，应该触发缩容，从 8 缩到 4 (如果你的INITIAL_CAPACITY是10，那可能卡在10不动，这里假设能缩)
    // *注意：如果你的 INITIAL_CAPACITY 是 10，这里怎么删都不会缩容到小于 10 哦！这是你的保护机制生效了！

    array_delete(my_array, 0);
    array_delete(my_array, 0);
    array_delete(my_array, 0);
    array_delete(my_array, 0); // 只剩 40, 50

    print_array(my_array, print_int);

    // 如果想要看缩容效果，你需要把 INITIAL_CAPACITY 宏改成 2 或者 4 试试看，
    // 否则你的保护机制(>10)会阻止它变小，这是正确的表现！

    printf("\n========== 6. 测试越界保护 (Robustness) ==========\n");
    if (array_read(my_array, 100) == NULL)
    {
        printf("读取越界检查: pass (返回了 NULL)\n");
    }
    if (array_insert(my_array, 100, 666) == -1)
    {
        printf("插入越界检查: pass (返回了 -1)\n");
    }

    printf("\n========== 7. 销毁数组 (Destroy) ==========\n");
    destroy_array(my_array);
    printf("数组已销毁，内存已释放，测试结束！喵！\n");

    return 0;
}

// ................main.................



// ................函数定义.................

DynamicArray* create_array(size_t initial_capacity){
    // 一个保护机制，不让容量为0
    if(initial_capacity <= 0){
        initial_capacity = INITIAL_CAPACITY;
    }
    // 先给DynamicArray数据类型分配内存
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    // 检查内存是否分配失败，分配失败arr = NULL !arr则为真
    if(!arr){
        return NULL;
    }
    // 程序可以走到这里说明内存分配成功了，开始给arr.data分配内存
    arr->data = (Data *)malloc(sizeof(Data) * initial_capacity);
    // 检查内存是否分配失败
    if (!arr->data){
        free(arr); // 为什么要free？不free会怎么样
        return NULL;
    }
    // 程序可以走到这里说明内存分配成功了，开始初始化数组的size和capacity
    arr->size = 0;
    arr->capacity = initial_capacity;

    return arr;
}

void destroy_array(DynamicArray* arr){
    if(arr){
        // 先释放动态数组中的data元素避免内存溢出
        free(arr->data);

        free(arr);
    }
}

int resize_array(DynamicArray *arr, size_t new_capacity){

    // realloc arr->data 老地皮的地址
    Data* new_data = (Data*)realloc(arr->data, sizeof(Data) * new_capacity);
    // 1. 最佳情况，原地扩容：地址没变，原先的老地址旁边正好有连续不断的空白地址
    // 2. 普通情况，搬家扩容：地址没变，原先的数据全部搬迁到新的地址，并且，清空原先的就地址的数据

    // 检查内存是否分配成功
    if (!new_data){
        return-1;
    }
    // realloc成功之后，才会用新的地址去更新结构体
    arr->data = new_data;
    arr->capacity = new_capacity;

    return 0;
}

int array_append(DynamicArray* arr, Data value){
    // 先判断是否需要扩容，如果size >= capacity则需要扩容
    if(arr->size > arr->capacity){
        // size_t new_capacity = arr->capacity * 2;
        // resize_array(arr,new_capacity);
        // 上面的只是普通的进行扩容
        // 下面的if判断则可以正常进行扩容同时还能检查是否扩容成功
        // 函数合约
        if (resize_array(arr, arr->capacity * 2) != 0){
            return -1;
        }
    }
    // 再增加元素
    // arr->data[arr->size]这个相当于真正的数组arr[size]
    // 因这个就是用指针来找的对应数组的末尾（size）的地址，然后修改这个地址上的value
    arr->data[arr->size] = value;
    arr->size++;
    return 0;
}

Data *array_read(DynamicArray* arr,size_t index){
    // 重点，判断index是否有效
    if(index >= arr->size){
        return NULL;
    }
    // 返回该元素的指针（地址）
    return &(arr->data[index]);
}

int array_update(DynamicArray *arr, size_t index, Data value){
    // 重点，判断index是否有效
    if (index >= arr->size){
        return -1;
    }
    arr->data[index] = value;
    return 0;
}

int array_insert(DynamicArray *arr, size_t index, Data value){
    // 重点，判断index是否有效
    if (index >= arr->size){
        return -1;
    }
    // 判断是否需要扩容
    if (arr->size >= arr->capacity){
        if (resize_array(arr, arr->capacity * 2) != 0){
            return -1;
        }
    }
    // i > index
    for(size_t i = arr->size; i > index; --i){
        arr->data[i] = arr->data[i - 1];
    }
    arr->data[index] = value;
    arr->size++;

    return 0;
}

int array_delete(DynamicArray *arr, size_t index){
    // 重点，判断index是否有效
    if (index >= arr->size){
        return -1;
    }
    // 先删除元素(直接覆盖掉)
    for (size_t i = index; i < arr->size - 1; ++i){
        arr->data[i] = arr->data[i + 1];
    }
    // 没有必要清零，因为这个内容size缩小后并不能取访问了
    // // 将末尾的元素清零
    // arr->data[arr->size] = 0;
    arr->size--;
    // 再判断是否需要缩容
    // 进行缩容需要：1.size <= capacity / 4 size确实足够小，比capacity的1/4还小
    //              2.capacity > INITIAL_CAPACITY capacity必须比最基本的容量大
    if(arr->size <= arr->capacity / 4&& arr->capacity > INITIAL_CAPACITY){
        if (resize_array(arr, arr->capacity / 2) != 0){
            return -1;
        }
    }
    return 0;
}

void print_array(const DynamicArray *arr, void (*print_func)(const void *data))
{

    if (!print_func)
    {

        printf("错误：未提供有效的打印函数!\n");

        return;
    }

    printf("Array (Size: %zu, Capacity: %zu): [\n", arr->size, arr->capacity);

    for (size_t i = 0; i < arr->size; i++)

    {

        printf("	");

        // 关键是，调用外部传入的函数指针，来打印每一个元素

        // 我们需要传递每个元素的地址 &arr->data[i]

        // 因为print_func接收一个void*指针

        print_func(&arr->data[i]);

        printf("\n");
    }

    printf("]\n");
}

// ................函数定义.................
