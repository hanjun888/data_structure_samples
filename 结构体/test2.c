#include<stdio.h>
struct point{
    int x;
    int y;
};
struct point createPoint(int x,int y){
    struct point temp;
    temp.x=x;
    temp.y=y;
    return temp;
}
int main (int argc, char const *argv[]){
    struct point p;
    p=createPoint(5,10);
    printf("p.x is:%d\n",p.x);
    printf("p.y is:%d\n",p.y);
    return 0;
}