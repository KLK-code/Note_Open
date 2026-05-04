#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct BinaryHuffmanTree{
    int fa;
    int r,l;
    int w;
}BinaryHuffmanTree;

void find_min_we(BinaryHuffmanTree* tree,int x,int *ans1,int *ans2){
    int min;
    for(int i = 0; i < x;i++){
        if(tree[i].fa == -1){
            min = i;
            break;
        }
    }
    // 至此，找到了一个叶子根结点的权重
    for(int i = 0; i < x;i++){
        if(tree[i].fa == -1 && tree[i].w < tree[min].w){
            min = i;
        }
    }
    (*ans1) = min;
    for(int i = 0; i < x;i++){
        if(tree[i].fa == -1 && i != (*ans1)){
            min = i;
            break;
        }
    }
    // 至此，找到了一个叶子根结点的权重
    for(int i = 0; i < x;i++){
        if(tree[i].fa == -1 && tree[i].w < tree[min].w && i != (*ans1)){
            min = i;
        }
    }
    (*ans2) = min;
}

BinaryHuffmanTree* create_huffmantree(int n,int we[]){
    int m = 2*n;
    BinaryHuffmanTree* tree = (BinaryHuffmanTree*)malloc(sizeof(BinaryHuffmanTree)*m);
    for(int i = 0; i < n; i++){
        tree[i].fa = -1;
        tree[i].l = -1;
        tree[i].r = -1;
        tree[i].w = we[i];
    }
    int ans1,ans2; //用于构造新的根节点的两个权重最小的根节点的下标 
    for(int i = n; i < 2*n-1;i++){ // 11111
        find_min_we(tree,i,&ans1, &ans2);
        tree[i].w = tree[ans1].w + tree[ans2].w;
        tree[i].r = ans1;
        tree[i].l = ans2;
        tree[i].fa = -1;
        tree[ans1].fa = i;
        tree[ans2].fa = i;
    }

    return tree;
}

char** createcode(BinaryHuffmanTree* tree, int n){
    int pre; int p;
    char* code = (char*)malloc(sizeof(char)*n);
    // 这个数组里面全是char*类型的指针，它只需要指向char* code的答案
    char** codes = (char**)malloc(sizeof(char*)*n);
    int start;
    memset(codes,0,sizeof(char*)*n);
    for(int i = 0; i < n; i++){
        start = n-1;
        code[start] = '\0';
        p = i;
        pre = tree[p].fa;
        while(pre != -1){
            start--;// 为什么要放到前面，因为最开始在n-1位置赋值了'\0'终止字符
            if(tree[pre].r == p)code[start] = '1';
            else code[start] = '0';
            p = pre;
            pre = tree[p].fa;        
        }
        codes[i] = (char*)malloc(sizeof(char)* (n-start));
        strcpy(codes[i],&code[start]);
    }
    return codes;
}

int main(){
    int n;
    scanf("%d",&n);
    // getchar();
    char a[105];
    int we[105];
    for(int i = 0; i < n; i++){
        // 获取要进行编码的字符
        scanf("%c",&a[i]);
    }

    for(int i = 0; i < n;i++){
        scanf("%d",&we[i]);
    }
    for(int i = 0; i < n;i++){
        printf("%c 的权重是 %d\n",a[i],we[i]);
    }
    BinaryHuffmanTree* tree = create_huffmantree(n,we);
    char** codes = createcode(tree,n);
	for(int i=0;i<n;i++)
	{
		printf("%c: %s\n",a[i],codes[i]);
	}

    return 0;
}

/*
9
agmteh is
1 1 1 1 2 2 3 3 5    
*/