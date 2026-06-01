#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int ElemType;
typedef struct queue{
    ElemType *data;
    int front;
    int rear;
}Queue;

Queue* initQueue(){
    Queue *q=(Queue*)malloc(sizeof(Queue));
    q->data=(ElemType*)malloc(sizeof(ElemType)*MAXSIZE);
    q->front=0;
    q->data=0;
    return q;
}

int main(){
    Queue *q=initQueue();
    printf(" %d %d\n",q->front,q->rear);
    return 0;
}