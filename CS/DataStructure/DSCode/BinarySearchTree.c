#include <stdio.h>
#include <stdlib.h>

typedef int BSTData;

typedef struct BSTNode{
    BSTData data;
    struct BSTNode* left;
    struct BSTNode* right;
}BSTNode,*BSTree;

BSTree create(BSTData x){
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    node->data = x;
    node->left = NULL;
    node->right = NULL;
    return node;
};

BSTree insert(BSTree root,BSTData x){
    BSTNode* node = create(x);
    BSTNode* p = root;
    BSTNode* pre = NULL;
    // 利用二叉搜索树的性质，只要p不为空就一直比较
    // p指向节点值大于要插入节点值则往左边走
    // p指向节点值小于要插入节点值则往右边走
    // 但是最终p为空，所以需要一个pre指针记录p上次所在位置
    while(p){
        pre = p;
        if(p->data > x)p = p->left;
        else p = p->right;
    }
    if(pre->data > x){
        pre->left = node;
    }else{
        pre->right = node;
    }
    return root;
}

void visit(BSTNode* node){
    if(!node){
        return;
    }
    printf("%d ",node->data);
}

void InOrderBT(BSTree root){
    if(!root){
        return;
    }
    InOrderBT(root->left);
    visit(root);
    InOrderBT(root->right);
}

// 二叉搜索树的删除（非递归版本）
BSTree BSTDlete1(BSTree root,BSTData x){
    // 整体实现思路就是根据节点的度的不同来进行不同的操作
    // 树为空，不能删除，该节点不存在，不能删除
    // 度为0，直接让其父结点指向空，并把该节点free掉
    // 度为1，让父结点指向其唯一的孩子，并把该节点free掉
    // 度为2，找到中序遍历前驱或者后继和他的父亲，、
    // 由于中序遍历的前驱是其做左子树最靠右的节点（后继是右子树最靠左的节点）
    // 所以这个节点一定是度为1或者为0的节点
    if(!root){
        printf("树为空，无法删除\n");
        return root;
    }
    BSTNode* p = root;
    BSTNode* pre = NULL;
    BSTNode* ch;
    while (p && p->data != x){
        pre = p;
        if(p->data > x)p = p->left;
        else p = p->right;
    }
    if(p == NULL){
        printf("该节点不存在，无法删除\n");
        return root;
    }
    if(p->left && p->right){
        // 如果度2找到前驱和父亲，将情况转换为度为1或者0的情况
        BSTNode* t = p->left;
        BSTNode* t_p = p;
        while(t->right){
            t_p = t;
            t = t->right;
        }
        // 找前驱后，将前驱的值赋值给目标节点
        p->data = t->data;
        p = t;
        pre = t_p;
    }
    // 如果p有左儿子，那么让左儿子继承它,没有就指向右侧（空）
    if(p->left){
        ch = p->left;
    }else{
        ch = p->right;
    }
    
    if(pre){
        if(pre->left == p){
            pre->left = ch;
        }
        else pre->right = ch;
    }else{
        root = ch;
    }

    free(p);
    p = NULL;
    return root;
}

BSTree BSTDlete2(BSTree root,BSTData x){
    // 整体实现思路就是根据节点的度的不同来进行不同的操作
    // 树为空，不能删除，该节点不存在，不能删除
    // 度为0，直接让其父结点指向空，并把该节点free掉
    // 度为1，让父结点指向其唯一的孩子，并把该节点free掉
    // 度为2，找到中序遍历前驱或者后继和他的父亲
    // 由于中序遍历的前驱是其做左子树最靠右的节点（后继是右子树最靠左的节点）
    // 所以这个节点一定是度为1或者为0的节点
    if(!root){
        // 树为空无法删除，如果是后续递归到这里，说明树中没有该节点
        return root;
    }
    // 利用二叉搜索树的性质先找到需要删除的点
    // 但是注意理解，这里是把问题统一化，也就是说，我们得这么理解这个递归代码
    // 如果当前节点值比被删除节点值大，则这个节点一定在当前节点的左子树中，小，则在右子树则在右子树中
    // 所以问题就转换成了去左子树或者右子树中删除目标节点
    if(root->data > x){
        root->left = BSTDlete2(root->left,x);
    }else if(root->data < x){
        root->right = BSTDlete2(root->right,x);
    }
    // 到这里说明当前节点已经是目标节点了，开始根据当前节点的度来判断需要进行的操作
    else{
        // 这一部分是重点
        // 如果度为2，则去找到左子树的前驱，然后把前驱值赋值给当前节点，问题转换为去左子树中删除其前驱节点
        // 或者去右子树中找后继，然后把后继节点值赋值给当前节点，问题转换为去右子树删除其后继节点
        if(root->left && root->right){
            BSTNode* p = root->right;
            while (p->left){
                p = p->left;
            }
            root->data = p->data;   
            root->right = BSTDlete2(root->right,p->data);
        }
        // 到这里说明当前节点的度为1或0，只需要把这个节点free，并把其唯一的孩子或者返回给上一级
        else{
            BSTNode* ch = NULL;
            if(root->right) ch = root->right;
            else ch = root->left;
            free(root);
            return ch;
        }
    }
    

    return root;
}

int main(){
    BSTree root1 = create(6);
    BSTDlete1(root1,3);

    InOrderBT(root1);
    printf("\n");

    insert(root1,3);
    
    insert(root1,2);
    insert(root1,4);
    insert(root1,1);
    insert(root1,8);
    insert(root1,7);
    insert(root1,9);

    InOrderBT(root1);
    printf("\n");

    BSTDlete1(root1,3);
    BSTDlete1(root1,100);
    InOrderBT(root1);
    printf("\n");
    BSTDlete1(root1,6);
    printf("%d\n",root1->data);
    InOrderBT(root1);
    printf("\n");
    BSTDlete2(root1,4);
    printf("%d\n",root1->data);
    InOrderBT(root1);
    printf("\n");
    BSTDlete2(root1,9);
    printf("%d\n",root1->data);
    InOrderBT(root1);
    printf("\n");

    return 0;
}