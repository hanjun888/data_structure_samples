#include<stdio.h>
 typedef struct{
    int x;
    int y;
 }po;

 int main(int agrc, char *argv[]){
    po p;
    p.x=5;
    p.y=10;
    printf("%d\n",p.x);
    printf("%d\n",p.y);
    return 0;
 }