#include <stdio.h>
#include <stdlib.h>

typedef char Data;

const int maxx = 100;

typedef struct ChildNode{
    int child;
    struct ChildNode *next;
}ChildNode;

// 树的结点结构体
typedef struct TreeNode{
    Data data;
    ChildNode* child_node;
}TreeNode;

typedef struct ChildListTree{
    TreeNode* nodes;
    size_t size;
    size_t capacity;
}*ChildListTree;


ChildListTree init_child_list_tree(Data root){
    ChildListTree tree = (ChildListTree)malloc(sizeof(struct ChildListTree));
    if(!tree){
        free(tree);
        return NULL;
    }
    tree->size = 0;
    tree->capacity = maxx;
    tree->nodes = (TreeNode*)malloc(tree->capacity * sizeof(TreeNode));
    tree->nodes[0].data = root;
    tree->nodes[0].child_node = NULL;
    tree->size++;
    return tree;
}

int find_parent(ChildListTree tree,Data parent){
    for(size_t i = 0; i < tree->size; i++){
        if(parent == tree->nodes[i].data){
            return i;
        }
    }
    return -1;
}

ChildListTree insert_child_list_tree(ChildListTree tree, Data data, Data parent){
    if(tree->size >= tree->capacity){
        printf("树已满\n");
        return tree;
    }
    
    int parent_index = find_parent(tree,parent);
    if(parent_index == -1){
        printf("此树中没有该节点\n");
        return tree;
    }
    ChildNode* new_child_node = (ChildNode*)malloc(sizeof(struct ChildNode));
    new_child_node->child = tree->size;
    new_child_node->next = NULL;
    if(tree->nodes[parent_index].child_node == NULL){
        tree->nodes[parent_index].child_node = new_child_node;
    }
    else{
        ChildNode* p = tree->nodes[parent_index].child_node;
        while(p->next != NULL){
            p = p->next;
        }
        p->next = new_child_node;
    }

    tree->nodes[tree->size].data = data;
    tree->nodes[tree->size].child_node = NULL;
    tree->size++;
    return tree;
}



int main(){
    ChildListTree my_tree = init_child_list_tree('A');
    int n; // 要存入结点个数
    my_tree = insert_child_list_tree(my_tree, 'B', 'A');
    my_tree = insert_child_list_tree(my_tree, 'C', 'A');
    my_tree = insert_child_list_tree(my_tree, 'D', 'A');
    my_tree = insert_child_list_tree(my_tree, 'E', 'B');
    my_tree = insert_child_list_tree(my_tree, 'F', 'B');
    my_tree = insert_child_list_tree(my_tree, 'G', 'C');
    my_tree = insert_child_list_tree(my_tree, 'H', 'D');
    my_tree = insert_child_list_tree(my_tree, 'I', 'D');
    my_tree = insert_child_list_tree(my_tree, 'J', 'D');
    my_tree = insert_child_list_tree(my_tree, 'K', 'E');
    my_tree = insert_child_list_tree(my_tree, 'L', 'E');
    my_tree = insert_child_list_tree(my_tree, 'M', 'H');
    
    for(int i = 0; i < my_tree->size; i++){
        printf("结点%c",my_tree->nodes[i].data);
        ChildNode* p = my_tree->nodes[i].child_node;
        if(p == NULL) {printf("是叶子节点");}
        else{
            printf("的孩子有");
            while(p != NULL){
                printf(" %c",my_tree->nodes[p->child].data);
                p = p->next;
            }
        }

        printf("\n");
    }


    return 0;
}