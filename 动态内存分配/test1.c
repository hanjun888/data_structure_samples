#include<stdio.h>
#include<stdlib.h>
int main(int argc, char*argv[]){
    int *p;
    p = (int*)malloc(sizeof(int));
    *p=15;
    printf("%d",*p);
    free(p);
}