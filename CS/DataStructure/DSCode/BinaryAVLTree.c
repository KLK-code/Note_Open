#include <stdio.h>
#include <stdlib.h>


// 整个代码实现主要难道是对于节点的高度的维护，以及递归实现插入和删除操作
// 插入，删除，旋转之后都需要对高度进行更新，因为这些操作都会改变节点的高度
// 然后就是对于什么时候左旋，什么是时候右旋的分析
typedef int AVLData;

typedef struct BinaryAVLTree{
    AVLData data;
    struct BinaryAVLTree* left;
    struct BinaryAVLTree* right;
    int h; // h用于记录当前节点高度，AVL树中，一个节点的左右子树的高度之差，也就是平衡因子不能大于1
}*AVLTree,AVLNode;



// 获取当前节点的高度的函数，如果当前节点为空则返回0
int get_h(AVLNode* p){
    if(p == NULL) return 0;
    return p->h;
}
// 取两数之间的最大值，用于更新树的高度
// 树的高度等于左子树的高度和右子树的高度中的最大值+1

int maxx(int a,int b){
    return a > b ? a : b;
}

// 创建节点
AVLNode* creat_node(AVLData x){
    AVLNode* new_node = (AVLNode*)malloc(sizeof(AVLNode));
    new_node->data = x;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->h = maxx(get_h(new_node->left),get_h(new_node->right)) + 1;
    return new_node;
}

AVLTree LLrotation(AVLTree x){
    // 右旋
    AVLNode* y = x->left;
    x->left = y->right;
    y->right = x;
    // 旋转完之后一定要！！！！！！更新h
    x->h = maxx(get_h(x->left),get_h(x->right))+1;
    y->h = maxx(get_h(y->left),get_h(y->right))+1;
    return y;
}

AVLTree RRrotation(AVLTree x){
    // 左旋
    AVLNode* y = x->right;
    x->right = y->left;
    y->left = x;
    x->h = maxx(get_h(x->left),get_h(x->right))+1;
    y->h = maxx(get_h(y->left),get_h(y->right))+1;
    return y;
}

AVLTree LRrotation(AVLTree x){
    x->left = RRrotation(x->left);
    x = LLrotation(x);
    return x;
}

AVLTree RLrotation(AVLTree x){
    x->right = LLrotation(x->right);
    x = RRrotation(x);
    return x;
}




// 插入节点(递归版本)
AVLTree insert1(AVLTree root, AVLData x){
    // 如果树本身就是空，则插入的节点就是根节点
    // 如果是后续递归调用到这里，则在将其返回给上一级，需要用它父亲左指针或者右指针来连接
    if(root == NULL){
        root = creat_node(x);
        return root;
    }
    if(root->data > x){
        root->left = insert1(root->left,x);
        // 需要判断是否得旋转
        if(get_h(root->left) - get_h(root->right) > 1){
            // 判断是LL还LR
            AVLNode* l = root->left;
            if(get_h(l->left) >= get_h(l->right)){
                // LL
                root = LLrotation(root);
            }else{
                // LR
                root = LRrotation(root);
            }
        }
    }else{
        root->right = insert1(root->right,x);
        // 需要判断是否得旋转
        if(get_h(root->right) - get_h(root->left) > 1){
            // 判断是RR还RL
            AVLNode* r = root->right;
            if(get_h(r->right) >= get_h(r->left)){
                // RR
                root = RRrotation(root);
            }else{
                // RL
                root = RLrotation(root);
            }
        }
    }
    // 插入完成后，树的高度可能改变需要进行更新
    root->h = maxx(get_h(root->left),get_h(root->right)) + 1;
    // 把更新好的新树返回
    return root;
}


AVLTree delete1(AVLTree root, AVLData x){
    if(root == NULL){
        printf("数据不存在无法删除\n");
        return root;
    }
    // 树存在开始看查找数据
    if(root->data > x){
        root->left = delete1(root->left,x);
        //此处需要判断是否需要旋转
        if(get_h(root->right) - get_h(root->left) > 1){
            // 判断是RR还RL
            AVLNode* r = root->right;
            if(get_h(r->right) >= get_h(r->left)){
                // RR
                root = RRrotation(root);
            }else{
                // RL
                root = RLrotation(root);
            }
        }

    }else if(root->data < x){
        root->right = delete1(root->right,x);
        // 此处需要判断是否需要选择
        if(get_h(root->left) - get_h(root->right) > 1){
            // 判断是LL还LR
            AVLNode* l = root->left;
            if(get_h(l->left) >= get_h(l->right)){
                // LL
                root = LLrotation(root);
            }else{
                // LR
                root = LRrotation(root);
            }
        }
        
    }else{
        // 如果能运行到这里说明找到了要删除的节点，开始判断这个节点的度的大小
        if(root->left && root->right){
            // 如果度为2，则去找当前节点的中序遍历前驱
            AVLNode* p = root->left;
            while(p->right){
                p = p->right;
            }
            // 找到中序遍历前驱后，把中序遍历前驱的值赋值给要删的节点
            root->data = p->data;
            // 现在问题就转换为了，删掉目标节点的中序遍历的前驱节点
            root->left = delete1(root->left,p->data);
            if(get_h(root->right) - get_h(root->left) > 1){
                // 判断是RR还RL
                AVLNode* r = root->right;
                if(get_h(r->right) >= get_h(r->left)){
                    // RR
                    root = RRrotation(root);
                }else{
                    // RL
                    root = RLrotation(root);
                }
            }
        }
        else{
            // 运行到这里说明度为1或0,直接操作
            AVLNode* ch = NULL;
            if(root->right){
                ch = root->right;
            }else{
                ch = root->left;
            }
            free(root);
            return ch;
        }
    }
    // 同样的如果删除好了树的高度会发生改变
    if(root!= NULL)root->h = maxx(get_h(root->left),get_h(root->right)) + 1;
    return root; 
}

// Delete1


void Inorder(AVLTree root){
    if(root == NULL){
        return;
    }
    Inorder(root->left);
    printf("当前根节点的数据为%d,它的平衡因子是%d,它的高度是 %d \n", root->data,get_h(root->left)-get_h(root->right),get_h(root));
    Inorder(root->right);
}

int main(){
    int n,a;
    AVLTree root=NULL;
    scanf("%d",&n);
    for(int i=1;i<=n;i++)
    {
        scanf("%d",&a);
        root=insert1(root,a);
    }
    Inorder(root);
    while(1)
    {
        scanf("%d",&a);
        root=delete1(root,a);
        Inorder(root);
        printf("是否要继续删除?\n");
        char c;
        // getchar();
        scanf("%c",&c);
        if(c=='N')break;
    }

    return 0;
}

/*
9
8 3 10 1 6 14 4 7 13
9 
1 2 3 4 5 6 7 8 9
*/


