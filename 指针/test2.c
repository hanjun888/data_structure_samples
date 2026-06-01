#include <stdio.h>
int main(int argc, char const *agrv[]){
    int a=5;
    int *p=&a;
    printf("now the value p point is:%d\n",*p);
    *p=100;
    printf("now the value of a is:%d\n",a);
}