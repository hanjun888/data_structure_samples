#include<stdio.h>
int main(int argc, char const *argv[]){
    int a=5;
    int *p=&a;
    printf("the position of a is:%p,the value of a is:%d\n",&a,a);
    printf("the position of p is:%p,the value of p is:%p\n",&p,p);
}
