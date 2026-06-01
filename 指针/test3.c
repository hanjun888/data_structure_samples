#include<stdio.h>
void swap(int a,int b){
    int temp=a;
    a=b;
    b=temp;
    printf("the value of a and b are:%d,%d\n",a,b);
}

int main(int argc,char const *argv[]){
    int m=5;
    int n=10;
    swap(m,n);
    printf("the value of m and n are:%d,%d",m,n);
}
