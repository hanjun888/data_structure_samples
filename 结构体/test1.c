#include<stdio.h>
struct point{
    int x;
    int y;
};
int main(int argc, char const argv[]){
    struct point p;
    p.x=5;
    p.y=10;
    printf("p.x is %d\n",p.x);
    printf("p.y is %d\n",p.y);
}