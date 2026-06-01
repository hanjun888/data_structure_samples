#include<stdio.h>
#include<stdlib.h>

int fun(int n){
    int sum=0;
    for (int i=1;i<=n;i++){
        sum+=i;
    }
    return sum;
}

int main(){
    int sum=fun(5);
    printf("%d\n",sum);
    return 0;
}