// 二叉树的链式存储

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 二叉树的结构
typedef char BLTData;

enum condtion{
    LEFT,
    RIGHT
};

typedef struct Node{
    BLTData data;
    struct Node* right;
    struct Node* left;
}TreeNode,*BinaryTree;


// 链栈结构
typedef TreeNode* SData;
typedef struct SNode
{
    // 链栈元素应该有数据域和指针域
    SData data;
    struct SNode *next;
} SNode, *LinkStak;


// 队列的节点结构
typedef struct QueueNode{
    TreeNode* data;
    struct QueueNode* next;
}QueueNode;

typedef struct Queue{
    QueueNode* first;
    QueueNode* last;
}*Queue;


//--------------------------二叉树相关函数-----------------------------

// 初始化二叉树
BinaryTree init_binary_tree(BLTData r_data);
// 找到对应节点
TreeNode* find_node(BinaryTree tree, BLTData fx);
// 二叉树的插入
BinaryTree insert_binary_tree(BinaryTree tree,BLTData x, BLTData fx,enum condtion pos);
// 用递归版深度遍历打印二叉树
void pre_order_bt(BinaryTree tree);
void mid_order_bt(BinaryTree tree);
void back_order_bt(BinaryTree tree);
// 非递归版本的深度遍历
void PreOrderBt(BinaryTree tree);
void InOrderBt(BinaryTree tree);
void PosOrderBt(BinaryTree tree);
// 广度优先遍历
void lever_order_bt(BinaryTree tree);

//--------------------------二叉树相关函数-----------------------------


//--------------------------栈相关函数-----------------------------

// 初始化链式栈(带头节点)
LinkStak init_link_stack();
// 入栈
LinkStak push(LinkStak L, SData data);
// 判空
bool is_sempty(LinkStak L);
// 出栈
LinkStak pop(LinkStak L);
// 获取栈顶元素
SData get_top_data(LinkStak L);
// 打印栈顶元素
void print_top_data(LinkStak L);

//--------------------------栈相关函数-----------------------------


//--------------------------队列相关函数-----------------------------

// 初始化队列
Queue init_queue();
// 入队
Queue enqueue(Queue queue ,TreeNode* tree_node);
// 出队
Queue dequeue(Queue queue);
// 判空
bool is_empty(Queue queue);

//--------------------------队列相关函数-----------------------------


int main(){
    BinaryTree tree = init_binary_tree('A');
    tree = insert_binary_tree(tree, 'B', 'A', LEFT);
    tree = insert_binary_tree(tree, 'E', 'A', RIGHT);
    tree = insert_binary_tree(tree, 'C', 'B', RIGHT);
    tree = insert_binary_tree(tree, 'D', 'C', LEFT);
    tree = insert_binary_tree(tree, 'F', 'E', RIGHT);
    tree = insert_binary_tree(tree, 'G', 'F', LEFT);
    tree = insert_binary_tree(tree, 'H', 'G', LEFT);
    tree = insert_binary_tree(tree, 'K', 'G', RIGHT);
    tree = insert_binary_tree(tree, 'Y', 'Z', RIGHT);
    tree = insert_binary_tree(tree, 'J', 'C', RIGHT);
    tree = insert_binary_tree(tree, 'O', 'B', LEFT);
    tree = insert_binary_tree(tree, 'P', 'O', LEFT);
    tree = insert_binary_tree(tree, 'Q', 'O', RIGHT);
    printf("先序遍历（递归）\n");
    pre_order_bt(tree);
    printf("\n中序遍历（递归）\n");
    mid_order_bt(tree);
    printf("\n后序遍历（递归）\n");
    back_order_bt(tree);
    printf("\n广度优先遍历\n");
    lever_order_bt(tree);
    printf("先序遍历（非递归）\n");
    PreOrderBt(tree);
    printf("\n");
    printf("中序遍历（非递归）\n");
    InOrderBt(tree);
    printf("\n");
    printf("后序序遍历（非递归）\n");
    PosOrderBt(tree);
    printf("\n");

    return 0;
}


//--------------------------二叉树相关函数-----------------------------

BinaryTree init_binary_tree(BLTData r_data){
    TreeNode* root = (TreeNode*)malloc(sizeof(TreeNode));
    root->data = r_data;
    root->left = NULL;
    root->right = NULL;
    return root;
}

TreeNode* find_node(BinaryTree tree, BLTData fx){
    // 现在根节点中找，如果根节点为空直接返回
    // 如果根节点是对应节点也返回
    // 所以返回的节点有两种情况，可能是NULL可能是要找的ans
    // 所以使用该函数时必须判断拿到的结果是空还是非空，空就说明没找到
    if(tree == NULL || tree->data == fx){
        return tree;
    }
    // 递归出口，找到了就return结果
    TreeNode* ans = NULL;
    ans = find_node(tree->left, fx);
    // 先在左子树中查找找答案就返回
    if(ans)return ans;
    // 左子树没有才会继续在右子树中找
    ans = find_node(tree->right, fx);
    if(ans)return ans;
    // 根节点不是答案，左右子树中也没找到都没找到
    return NULL;
}

BinaryTree insert_binary_tree(BinaryTree tree,BLTData x, BLTData fx,enum condtion pos){
    TreeNode* ans = find_node(tree,fx);
    if(ans == NULL){
        printf("不存在该父节点,插入失败\n");
        return tree;
    }
    TreeNode* new_node = (TreeNode*)malloc(sizeof(TreeNode));
    new_node->data = x;
    new_node->left = NULL;
    new_node->right = NULL;
    switch (pos)
    {
    case LEFT:
        ans->left = new_node;
        break;
    case RIGHT:
        ans->right = new_node;
        break;
    default:
        printf("输入的pos有问题,请输入0(LEFT)或1(RIGHT)");
        break;
    }
    return tree;
}

void pre_order_bt(BinaryTree tree){
    if(tree == NULL){ 
        return; 
    } 
    printf("%c",tree->data); 
    if(tree->left){
         printf(" 它的左孩子是%c ",tree->left->data); 
    } 
    else{ 
        printf(" 它没有左孩子");
    } 
    if(tree->right){ 
        printf(" 它的右孩子是%c\n",tree->right->data);
    } 
    else{
        printf(" 它没有右孩子\n");
    } 
    pre_order_bt(tree->left);
    pre_order_bt(tree->right);  
}

void mid_order_bt(BinaryTree tree){
    if(tree == NULL){ 
        return; 
    } 
    mid_order_bt(tree->left);
    printf("%c",tree->data); 
    if(tree->left){
         printf(" 它的左孩子是%c ",tree->left->data); 
    } 
    else{ 
        printf(" 它没有左孩子");
    } 
    if(tree->right){ 
        printf(" 它的右孩子是%c\n",tree->right->data);
    } 
    else{
        printf(" 它没有右孩子\n");
    }
    mid_order_bt(tree->right);  
}

void back_order_bt(BinaryTree tree){
    if(tree == NULL){ 
        return; 
    }
    back_order_bt(tree->left);
    back_order_bt(tree->right);  
    printf("%c",tree->data); 
    if(tree->left){
         printf(" 它的左孩子是%c ",tree->left->data); 
    } 
    else{ 
        printf(" 它没有左孩子");
    } 
    if(tree->right){ 
        printf(" 它的右孩子是%c\n",tree->right->data);
    } 
    else{
        printf(" 它没有右孩子\n");
    } 
}

void PreOrderBt(BinaryTree tree){
    if(!tree) return;
    LinkStak stack = init_link_stack();
    TreeNode* p = tree;
    TreeNode* f = NULL;
    while(p || !is_sempty(stack)){
        if(p){
            push(stack,p);
            printf("%c ", p->data);
            p = p->left;
        }
        else{
            p = get_top_data(stack);
            pop(stack);
            p = p->right;
        }
    }
}

void InOrderBt(BinaryTree tree){
    if (!tree) return;
    LinkStak stack = init_link_stack();
    TreeNode *p = tree;
    TreeNode *f = NULL;
    while (p || !is_sempty(stack)){
        if (p){
            push(stack, p);
            p = p->left;
        }
        else{
            p = get_top_data(stack);
            printf("%c ", p->data);
            pop(stack);
            p = p->right;
        }
    }
}

void PosOrderBt(BinaryTree tree){
    if (!tree)return;
    LinkStak stack = init_link_stack();
    TreeNode *p = tree;
    TreeNode *pre = NULL;
    TreeNode *f = NULL;
    while (p || !is_sempty(stack)){
        if (p){
            push(stack, p);
            p = p->left;
        }else{
            f = get_top_data(stack);
            // 栈顶元素的右子树不为空，且刚刚访问过的节点不是栈顶的右孩子，则是左子树访问了完了，就要访问右子树
            // 对应到N叉树这个判断的意思就是如果还有子树没有访问过，就得去继续访问其子树
            if(f->right && pre != f->right){
                p = f->right;
            }else{
                // 到这里说明是右子树访问完了，访问根
                printf("%c ",f->data);
                pre = f;
                pop(stack); 
            }
        }
    }
}

void lever_order_bt(BinaryTree root){
    Queue queue = init_queue();
    enqueue(queue,root);
    while(!is_empty(queue)){
        TreeNode* p = queue->first->next->data;
        dequeue(queue);
        if(p->left) enqueue(queue,p->left);
        if(p->right) enqueue(queue,p->right);
        printf("%c ",p->data);
    }
    printf("\n");
    free(queue->first);
    queue->first = NULL;
    queue->last = NULL;
    free(queue);
    queue = NULL;
}

//--------------------------二叉树相关函数-----------------------------


//--------------------------栈相关函数-----------------------------

// 初始化链式栈(带头节点)
LinkStak init_link_stack(){
    SNode *head = (SNode *)malloc(sizeof(SNode));
    head->next = NULL;
    return head;
}

// 入栈
LinkStak push(LinkStak L, SData data){
    SNode *s = (SNode *)malloc(sizeof(SNode));
    s->data = data;
    s->next = L->next;
    L->next = s;
    return L;
}

// 判空
bool is_sempty(LinkStak L){
    if (L->next == NULL){
        return true;
    }
    return false;
}

LinkStak pop(LinkStak L){
    if (is_sempty(L)){
        printf("栈已空,无法出栈\n");
        return L;
    }
    SNode *s = L->next;
    L->next = s->next;
    free(s);
    s = NULL;
    return L;
}

SData get_top_data(LinkStak L){
    if (is_sempty(L)){
        printf("栈已空,无法出栈\n");
        return NULL;
    }
    return L->next->data;
}

void print_top_data(LinkStak L){
    SData top_data = get_top_data(L);
    if (top_data == NULL){
        printf("栈已空，没有元素可打印\n");
        return;
    }
    printf("栈顶元素是%c\n", top_data->data);
}

//--------------------------栈相关函数-----------------------------


//--------------------------队列相关函数-----------------------------

// 初始化队列
Queue init_queue(){
    Queue queue = (Queue)malloc(sizeof (struct Queue));
    QueueNode* head = (QueueNode*)malloc(sizeof (QueueNode));
    head->data = NULL;
    head->next = NULL;
    queue->first = head;
    queue->last = head;
    return queue;
}
// 入队
Queue enqueue(Queue queue ,TreeNode* tree_node){
    QueueNode* new_node = (QueueNode*)malloc(sizeof (QueueNode));
    new_node->data = tree_node;
    new_node->next = NULL;
    queue->last->next = new_node;
    queue->last = new_node;
    return queue;
}

// 出队
Queue dequeue(Queue queue){
    if(is_empty(queue)){
        // 队列已经空了，不能继续出队
        return queue;
    }
    QueueNode* p = queue->first->next;
    if(queue->last == p){
        queue->last = queue->first;
    }
    queue->first->next = p->next;
    free(p);
    p = NULL;
    return queue;
}

// 判空
bool is_empty(Queue queue){
    if(queue->first == queue ->last){
        return true;
    }
    return false;
}


//--------------------------队列相关函数-----------------------------