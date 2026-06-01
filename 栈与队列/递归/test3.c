#include<stdio.h>
#include<stdlib.h>

int fibonacci(int n){
    int last1=1;
    int last2=1;
    int result;
    for (int i=3;i<=n;i++){
        result=last1+last2;
        last2=last1;
        last1=result;
    }
    return result;
}



int main(int argc,char const *argv[]){
    int result;
    result=fibonacci(5);
    printf("%d\n",result);
    return 0;
}