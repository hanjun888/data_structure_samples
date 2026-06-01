#include<stdio.h>
#include<stdlib.h>

int fibonacci(int n){
    if (n==1||n==2){
        return 1;
    }
    else{
        return fibonacci(n-2)+fibonacci(n-1);
    }
}

int main(int argc,char const *argv[]){
    int result=fibonacci(6);
    printf("%d\n",result);
    return 0;
}