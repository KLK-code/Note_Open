#include <stdio.h>


int test1(int n){
	// 递归出口
	if (n == 1){
	    return 1;
	}
	// 递归体
	return n * test1(n - 1);
}

int test1_(int n){
	if(n == 1) return 1;
	int ans = 1;
	for(int i = 1; i <= n; i++){
		ans *= i;
	}
	return ans;
}

int test2(int x){
	if(x == 1 || x == 2){
	    return x;
	}
	return test2(x - 1) + test2(x - 2);
}

int test2_(int x){
    if(x == 1 || x == 2){
        return x;
    }
    int ans = 1;
    int pre = 0;
    for(int i = 1; i <= x; i++){
        int temp = ans;
        ans += pre;
        pre = temp;
    }
    return ans;
}


int main(){
    int n = 4;
    printf("%d\n",test1(n));
    printf("%d\n",test1_(n));
    printf("%d\n",test2_(n));

    return 0;
}

