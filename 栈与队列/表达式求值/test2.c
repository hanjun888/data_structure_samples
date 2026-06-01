#include<stdio.h>
#include<stdlib.h>

typedef enum{
    mon,tue,wed,thu,fri,sat,sun
}weekday;

int main(int agrc,char const *agrv[]){
    weekday a;
    a=mon;
    printf("%d\n",a);
    return 0;
}