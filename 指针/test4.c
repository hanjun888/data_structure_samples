#include<stdio.h>

void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
    printf("The values a and b point are:%d,%d\n",*a,*b);
}

int main(int argc,char *argv[]){
    int m=5;
    int n=10;
    swap(&m, &n);
    printf("The values  of m and n are:%d,%d\n",m,n);
}
