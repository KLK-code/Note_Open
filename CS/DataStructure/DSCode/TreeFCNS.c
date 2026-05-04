#include <stdio.h>
#include <stdlib.h>

typedef char Data;


// 树的节点结构
typedef struct Tree_Node{
    Data data;
    struct Tree_Node* ch;
    struct Tree_Node* bro;
}Tree_Node,*FCNSTree;

FCNSTree init_tree(Data root_data){
    FCNSTree tree = (Tree_Node*)malloc(sizeof(Tree_Node));
    if(!tree){free(tree); return NULL;}
    tree->data = root_data;
    tree->bro = NULL;
    tree->ch = NULL;
    return tree;
}

Tree_Node* find(FCNSTree t, Data fx){
    if(t->data == fx){
        return t;
    }
    Tree_Node* ans;
    if(t->ch != NULL){
        ans = find(t->ch,fx);
        if(ans){
            return ans;
        }
    }
    if(t->bro != NULL){
        ans = find(t->bro,fx);
        if(ans){
            return ans;
        }
    }
    return NULL;
}

void print_tree(FCNSTree tree, int level) {
    if(!tree) return;
    for(int i=0;i<level;i++) printf("  "); // 缩进显示层级
    printf("%c\n", tree->data);
    print_tree(tree->ch, level+1); // 打印孩子
    print_tree(tree->bro, level);  // 打印兄弟
}
FCNSTree insert_tree(FCNSTree tree, Data x, Data fx){
    Tree_Node* p = find(tree,fx);
    if(p == NULL){return tree;}
    Tree_Node* node = (Tree_Node*)malloc(sizeof(Tree_Node));
    node->data = x;
    node->ch = NULL;
    node->bro = NULL;
    if(p->ch){
        p = p->ch;
        while(p->bro){
            p = p->bro;
        }
        p->bro = node;
    }
    else{
        p->ch = node;
    }
    return tree;
}

int main(){

    FCNSTree my_tree = init_tree('A');
    my_tree = insert_tree(my_tree, 'B', 'A');
    my_tree = insert_tree(my_tree, 'C', 'A');
    my_tree = insert_tree(my_tree, 'D', 'A');
    my_tree = insert_tree(my_tree, 'E', 'B');
    my_tree = insert_tree(my_tree, 'F', 'B');
    my_tree = insert_tree(my_tree, 'G', 'C');
    my_tree = insert_tree(my_tree, 'H', 'D');
    my_tree = insert_tree(my_tree, 'I', 'D');
    my_tree = insert_tree(my_tree, 'J', 'D');
    my_tree = insert_tree(my_tree, 'K', 'E');
    my_tree = insert_tree(my_tree, 'L', 'E');
    my_tree = insert_tree(my_tree, 'M', 'H');
    print_tree(my_tree,0);

    return 0;
}