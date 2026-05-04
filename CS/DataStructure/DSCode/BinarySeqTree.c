// 二叉树的顺序存储

#include <stdio.h>
#include <stdlib.h>

typedef char Data;
const int init_capacity = 100;
int flag = 0;
enum condition{
    LEFT,
    RIGHT
};
//  left插入左孩子，right为1插入右孩子

typedef struct SeqBinaryTree{
    Data *data;
    int data_nums;
    int capacity;
}SeqBinaryTree;


SeqBinaryTree* init_seq_binary_tree(Data root){
    SeqBinaryTree* tree =  (SeqBinaryTree*)malloc(sizeof(SeqBinaryTree));
    tree->data = (Data*)malloc(init_capacity * sizeof(Data));
    tree->capacity = init_capacity;
    for (int i = 0; i < tree->capacity; i++){
        tree->data[i] = ' ';
    }
    tree->data[1] = root; 
    tree->data_nums++;
    return tree;
}

int find(SeqBinaryTree* tree,Data fx){
    for(int i = 0; i < (tree->capacity - 1); i++){
        if(fx == tree->data[i]){
            return i;
        }
    }
    return -1;
}

SeqBinaryTree* insert_seq_binary_tree(SeqBinaryTree* tree, Data x, Data fx,enum condition pos){
    int fi = find(tree,fx);
    if(fi == -1){
        printf("该节点父结点不存在,插入失败\n");
        return tree;
    }
    switch (pos){
    case LEFT:
        if(2*fi >= tree->capacity){
            printf("越界,插入失败\n");
            return tree;
        }
        tree->data[2*fi] = x;
        tree->data_nums++;
        break;
    case RIGHT:
        if(2*fi + 1 >= tree->capacity){
            printf("越界,插入失败\n");
        }
        tree->data[2*fi + 1] = x;
        tree->data_nums++;
        break;
    default:
        printf("flag输入无效\n");
        break;
    }
    
    return tree;
}

int main(){

    SeqBinaryTree* tree;
    tree = init_seq_binary_tree('A');
    tree = insert_seq_binary_tree(tree,'B', 'A', LEFT);
    tree = insert_seq_binary_tree(tree,'C', 'A', RIGHT);
    tree = insert_seq_binary_tree(tree,'D', 'B', LEFT);
    tree = insert_seq_binary_tree(tree,'E', 'B', RIGHT);
    tree = insert_seq_binary_tree(tree,'F', 'E', LEFT);
    tree = insert_seq_binary_tree(tree,'G', 'E', RIGHT);
    printf("数组第%d个位置中存储数据%c\n他没有父亲\n",1,tree->data[1]);
    for (int i = 2; i < 20; i++){
        if(tree->data[i] != ' '){
            printf("数组第%d个位置中存储数据%c\n他的父亲是%c\n",i,tree->data[i],tree->data[i / 2]);
        } 
    }
    printf("目前树中有%d个数据\n",tree->data_nums);

    return 0;
}