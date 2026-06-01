#include<stdio.h>
#include<stdlib.h>

int fun(int n){
    if (n==1){
        return 1;
    }
    else{
        return fun(n-1)+n;
    }
}

int main(){
    int sum=fun(5);
    printf("%d\n",sum);
    return 0;
}