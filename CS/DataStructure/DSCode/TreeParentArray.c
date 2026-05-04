#include <stdio.h>
#include <stdlib.h>

typedef char Data;

const int maxx = 100;

// 树的结点结构体
typedef struct TreeNode{
    Data data;
    int parent;
}TreeNode;

typedef struct ParentArrayTree{
    TreeNode* nodes;
    size_t size;
    size_t capacity;
}*ParentArrayTree;


ParentArrayTree init_parent_array_tree(Data root){
    ParentArrayTree tree = (ParentArrayTree)malloc(sizeof(struct ParentArrayTree));
    if(!tree){
        free(tree);
        return NULL;
    }
    tree->size = 0;
    tree->capacity = maxx;
    tree->nodes = (TreeNode*)malloc(tree->capacity * sizeof(TreeNode));
    tree->nodes[0].data = root;
    tree->nodes[0].parent = -1;
    tree->size++;
    return tree;
}

int find_parent(ParentArrayTree tree,Data parent){
    for(size_t i = 0; i < tree->size; i++){
        if(parent == tree->nodes[i].data){
            return i;
        }
    }
    return -1;
}

ParentArrayTree insert_parent_array_tree(ParentArrayTree tree, Data data, Data parent){
    if(tree->size >= tree->capacity){
        printf("树已满\n");
        return tree;
    }

    
    int index = find_parent(tree,parent);
    if(index == -1){
        printf("此树中没有该节点\n");
        return tree;
    }
    tree->nodes[tree->size].data = data;
    tree->nodes[tree->size].parent = index;
    tree->size++;
    return tree;
}



int main(){
    ParentArrayTree my_tree = init_parent_array_tree('A');
    int n; // 要存入结点个数
    my_tree = insert_parent_array_tree(my_tree, 'B', 'A');
    my_tree = insert_parent_array_tree(my_tree, 'C', 'A');
    my_tree = insert_parent_array_tree(my_tree, 'D', 'A');
    my_tree = insert_parent_array_tree(my_tree, 'E', 'B');
    my_tree = insert_parent_array_tree(my_tree, 'F', 'B');
    my_tree = insert_parent_array_tree(my_tree, 'G', 'C');
    my_tree = insert_parent_array_tree(my_tree, 'H', 'D');
    my_tree = insert_parent_array_tree(my_tree, 'I', 'D');
    my_tree = insert_parent_array_tree(my_tree, 'J', 'D');
    my_tree = insert_parent_array_tree(my_tree, 'K', 'E');
    my_tree = insert_parent_array_tree(my_tree, 'L', 'E');
    my_tree = insert_parent_array_tree(my_tree, 'M', 'H');
    printf("结点%c是根结点\n",my_tree->nodes[0].data);
    for(int i = 1; i < my_tree->size; i++){
        printf("结点%c的父结点是%c\n",my_tree->nodes[i].data,my_tree->nodes[my_tree->nodes[i].parent].data);
    }


    return 0;
}