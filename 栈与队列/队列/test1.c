
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int ElemType;
typedef struct{
    ElemType data[MAXSIZE];
    int front;
    int rear;
}Queue;

//1.初始化
void initQueue(Queue *Q){
    Q->front=0;
    Q->rear=0;
}

//2.判断队列是否为空
int isEmpty(Queue *Q){
    if (Q->front==Q->rear){
        printf("The Queue is empty\n");
        return 1;
    }
    else{
        return 0;
    }
}

//出队
ElemType dequeue(Queue *Q){
    if (Q->front==Q->rear){
        printf("The Queue is empty\n");
        return 0;
    }
    else{
        ElemType e=Q->data[Q->front];
        Q->front++;
        return e;
    }
}

//判断队列是否是满了，然后调整一下队头和队尾的位置
int queueFull(Queue *Q){
    if (Q->front>0){
        int step=Q->front;
        for (int i=Q->front;i<=Q->rear;i++){
            Q->data[i-step]=Q->data[i];
            return 0;
        }
    }
    else{
        printf("It is true full");
        return 1;
    }
}

//入队
int enqueue(Queue *Q,ElemType e){
    if (Q->rear>=MAXSIZE){
        int m;
        m=queueFull(Q);
    }
    Q->data[Q->rear]=e;
    Q->rear++;
    if (e==0){
        printf("Added successfully\n");
        return 1;
    }
    else {
        return 0;
    }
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

int main(int argc,char const *argv[]){
    Queue q;
    initQueue(&q);

    enqueue(&q,10);
    enqueue(&q,20);
    enqueue(&q,30);
    enqueue(&q,40);
    enqueue(&q,50);

    printf(" %d\n",dequeue(&q));
    printf(" %d\n",dequeue(&q));

    ElemType e;
    getHead(&q,&e);
    printf("%d\n",e);

    return 0;
}
