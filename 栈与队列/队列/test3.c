#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

//定义队列的结构
typedef int ElemType;
typedef struct queue{
    ElemType *data;
    int front;
    int rear;
}Queue;

//初始化队列
Queue* initQueue(){
    Queue *q=(Queue*)malloc(sizeof(Queue));
    q->data=(ElemType*)malloc(sizeof(ElemType)*MAXSIZE);
    q->front=0;
    q->rear=0;
    return q;
}

//判断队列是不是空
int isEmpty(Queue *Q){
    if (Q->front==Q->rear){
        printf("The Queue is empty\n");
        return 1;
    }
    else{
        return 0;
    }
}

//入队
int enqueue(Queue *q,ElemType e){
    if ((q->rear+1)%MAXSIZE==q->front){
        printf("The Queue is full\n");
        return 0;
    }
    q->data[q->rear]=e;
    q->rear=(q->rear+1)%MAXSIZE;
    return 1;
}

//出队
int dequeue(Queue *q,ElemType *e){
    if (q->rear==q->front){
        printf("The Queue is empty\n");
        return 0;
    }
    *e=q->data[q->front];
    q->front=(q->front+1)%MAXSIZE;
    return 1;
}

//获取队头元素
int getHead(Queue *Q,ElemType *e){
    if (Q->rear==Q->front){
        printf("The Queue is empty\n");
        return 0;
    }
    else{
        *e=Q->data[Q->front];
        return 1;
    }
}

int main(){
    Queue *q=initQueue();
    enqueue(q,10);
    enqueue(q,20);
    enqueue(q,30);
    enqueue(q,40);
    enqueue(q,50);

    int x;
    dequeue(q,&x);
    int y;
    dequeue(q,&y);
    printf("x,y is %d %d\n",x,y);

    ElemType e;
    getHead(q,&e);
    printf("%d\n",e);

    return 0;
}