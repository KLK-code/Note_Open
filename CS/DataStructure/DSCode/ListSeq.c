#include <stdio.h>
#include <stdlib.h>

#define ININIT_CAPACITY 10
#define INVALID_INDEX (size_t) - 1
typedef int Data;

// 顺序表结构体的定义
typedef struct ArrayList{
    // 使用指针+malloc实现动态数组
    Data* m_data;
    size_t m_size;
    size_t m_capacity;
} ArrayList;

// 初始化顺序表
void init_arraylist(ArrayList* arr, size_t new_capacity);

// 尾部添加元素
void append_arraylist(ArrayList* arr, Data data);

// 重新分配内存的辅助函数
void resize_arraylist(ArrayList* arr, size_t new_capacity);

// 找到指定元素
size_t find_arraylist(ArrayList *arr, Data data);

// 任意位置插入元素
// index 介于0～size，否则无效
void insert_arraylist(ArrayList *arr, size_t index, Data data);

// 删除指定元素
void delete_arraylist(ArrayList *arr, Data data);

// 修改指定元素
void update_arraylist(ArrayList *arr, Data old_data, Data new_data);

// 打印数组
void show_array(ArrayList* arr);

// 销毁数组
void destroy_array(ArrayList* arr);


int main(){
    ArrayList arr1;
    // 初始化顺序表
    init_arraylist(&arr1,10);

    insert_arraylist(&arr1, 0, 114514);
    printf("---------------测试append函数--------------\n\n");

    append_arraylist(&arr1, 1);
    insert_arraylist(&arr1, 1, 100000);
    append_arraylist(&arr1, 12);
    append_arraylist(&arr1, 123);
    append_arraylist(&arr1, 1234);
    append_arraylist(&arr1, 5);
    append_arraylist(&arr1, 6);
    append_arraylist(&arr1, 7);
    append_arraylist(&arr1, 8);
    append_arraylist(&arr1, 9);
    append_arraylist(&arr1, 10);
    append_arraylist(&arr1, 11);
    append_arraylist(&arr1, 12);

    // 现在正常触发扩容了
    show_array(&arr1);

    printf("---------------测试append函数--------------\n\n");

    printf("---------------测试find函数--------------\n\n");

    size_t index = find_arraylist(&arr1, 1234);
    printf("1234的索引是%zu\n",index);
    find_arraylist(&arr1,1234567);

    printf("---------------测试find函数--------------\n\n");

    printf("---------------测试insert函数--------------\n\n");

    insert_arraylist(&arr1, 4, 876);
    insert_arraylist(&arr1, 5, 116);
    insert_arraylist(&arr1, 6, 436);
    insert_arraylist(&arr1, 0, 99999);
    insert_arraylist(&arr1, 12345,12345999);
    show_array(&arr1);

    printf("---------------测试insert函数--------------\n\n");

    printf("---------------测试delete函数--------------\n\n");
    delete_arraylist(&arr1, 114514);
    delete_arraylist(&arr1, 99999);
    delete_arraylist(&arr1, 1);
    delete_arraylist(&arr1, 12);
    delete_arraylist(&arr1, 123);
    delete_arraylist(&arr1, 1234);

    show_array(&arr1);
    printf("arr1当前的容量为%zu\n\n", arr1.m_capacity);

    delete_arraylist(&arr1, 5);
    delete_arraylist(&arr1, 6);
    delete_arraylist(&arr1, 7);
    delete_arraylist(&arr1, 8);
    delete_arraylist(&arr1, 9);
    delete_arraylist(&arr1, 10);
    delete_arraylist(&arr1, 100000);
    delete_arraylist(&arr1, 12345999);
    show_array(&arr1);

    printf("arr1当前的容量为%zu\n",arr1.m_capacity);

    printf("---------------测试delete函数--------------\n\n");


    printf("---------------测试update函数--------------\n\n");

    update_arraylist(&arr1, 9, 999);
    update_arraylist(&arr1, 876, 678);
    show_array(&arr1);
    
    printf("---------------测试update函数--------------\n\n");

    destroy_array(&arr1);

    return 0;
}


void init_arraylist(ArrayList* arr, size_t new_capacity){
    if(new_capacity <= ININIT_CAPACITY) new_capacity = ININIT_CAPACITY;
    // 给顺序表分配内存
    arr->m_data = (Data *)malloc(sizeof(Data) * new_capacity);
    if(arr == NULL){
        printf("内存分配失败\n");
        return;
    }
    arr->m_capacity = new_capacity;
    arr->m_size = 0;
}

void append_arraylist(ArrayList* arr, Data data){
    // 首先需要判断容量是否足够
    if(arr->m_size >= arr->m_capacity){
        // 容量不足，开始扩容,执行resize函数
        resize_arraylist(arr,2 * arr->m_capacity);
    }
    arr->m_data[arr->m_size] = data;
    arr->m_size++;
}

void resize_arraylist(ArrayList *arr, size_t new_capacity){
    // 使用realloc函数实现重新分配内存从而实现扩容或者缩容
    Data* new_data = (Data *)realloc(arr->m_data, sizeof(Data) * new_capacity);
    if(new_data == NULL){
        printf("内存不足，扩容失败\n");
        return;
    }
    // 扩容成功，更新数据
    // woc,我真是傻逼，忘记吧new_data赋值给m_data了
    arr->m_data = new_data;
    // 不赋值，那么数据就丢失了啊，丢失了那就堆上的未初始化的数据的值默认就是0了
    arr->m_capacity = new_capacity;
}

void update_arraylist(ArrayList *arr, Data old_data, Data new_data){
    size_t index = find_arraylist(arr, old_data);
    if (index == INVALID_INDEX){
        printf("无法修改\n");
        return;
    }
    printf("成功将%d改为%d\n",old_data, new_data);
    arr->m_data[index] = new_data;
}

void show_array(ArrayList *arr){
    size_t count = 0;
    for(size_t i = 0; i < arr->m_size; i++){
        printf("%d\t",arr->m_data[i]);
        count++;
        if(count % 5 == 0){
            printf("\n");
        }
    }
    printf("\n");
}

size_t find_arraylist(ArrayList *arr, Data data){
    for(int i = 0; i < arr->m_size; i++){
        if(data == arr->m_data[i]){
            return i;
        }
    }
    printf("没有%d这个元素\n",data);
    return INVALID_INDEX;
}

void insert_arraylist(ArrayList *arr, size_t index, Data data){
    // 首先检查插入位置是否合法
    if(index > arr->m_size){
        printf("插入数据的位置非法！！！\n");
        return;
    }
    // 首先依旧检测容量是否足够
    if (arr->m_size >= arr->m_capacity){
        // 容量不足，开始扩容,执行resize函数
        resize_arraylist(arr, 2 * arr->m_capacity);
    }
    // 保证容量足够后，需要先将指定位置后面的元素都先往后面移一个单位

    // 若采用for(int i = arr->m_size - 1; i >= index; i--)
    // 当数组为空时会有问题,同时要把size_t类型的数据转换成int类型
    for(size_t i = arr->m_size; i > index; i--){
        arr->m_data[i] = arr->m_data[i - 1];
    }
    arr->m_data[index] = data;
    arr->m_size++;
}

void delete_arraylist(ArrayList *arr, Data data){
    size_t index = find_arraylist(arr,data);
    if(index == INVALID_INDEX){
        printf("无法删除元素 %d\n", data);
        return;
    }
    for(size_t i = index; i < arr->m_size; i++){
        arr->m_data[i] = arr->m_data[i + 1];
    }
    arr->m_size--;
    if(arr->m_size <= arr->m_capacity / 4){
        size_t new_capacity = ININIT_CAPACITY > (arr->m_capacity / 4) ? ININIT_CAPACITY : (arr->m_capacity / 4); resize_arraylist(arr,new_capacity);
    }
    printf("成功删除%d\n",data);
}

// 销毁数组
void destroy_array(ArrayList *arr){
    // 不能直接free要判断，同时还要防止悬空指针
    // free(arr->m_data);
    if(arr->m_data != NULL){
        free(arr->m_data);
    }
    arr->m_data = NULL;
}

