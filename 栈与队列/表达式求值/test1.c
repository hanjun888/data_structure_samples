#include<stdio.h>
#include<stdlib.h>

enum weekday{
    mon,tue,wed,thu,fri,sat,sun
};

int main(int agrc,char const *argv[]){
    enum weekday a;
    a=mon;
    printf("%d\n",a);
    
    enum weekday b;
    b=tue;
    printf ("%d\n",b);
    return 0;
}
