#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int ElemType;
typedef struct queuenode{
    ElemType data;
    struct queuenode *next;
}QueueNode;

typedef struct queue{
    QueueNode *front;
    QueueNode *rear;
}Queue;

Queue* initQueue(){
    Queue *q=(Queue*)malloc(sizeof(Queue));
    QueueNode *node=(QueueNode*)malloc(sizeof(QueueNode));
    node->data=0;
    node->next=NULL;
    q->front=node;
    q->rear=node;
    return q;
}

//判断队列是否为空
int isEmpty(Queue *q){
    if(q->front==q->rear){
        printf("The Queue is empty\n");
        return 1;
    }
    else{
        return 0;
    }
}

//入队，这里我们使用尾插法，认为tail是队尾,
//并且这里我们认为rear指向的是尾节点，而不是尾节点后面的空间
void enqueue(Queue *q,ElemType e){
    QueueNode *node=(QueueNode*)malloc(sizeof(QueueNode));
    node->data=e;
    node->next=NULL;
    q->rear->next=node;
    q->rear=node;
}

//出队,那很明显这里就是要删除头节点后面的那一个节点，因为FIFO
int dequeue(Queue *q,ElemType *e){
    QueueNode *node=q->front->next;
    *e=node->data;
    q->front->next=node->next;
    if (node==q->rear){
        q->rear=q->front;
    }
    free(node);
    return 1;
}

//获取队头节点
ElemType get_front_node(Queue *q){
    if (q->front==q->rear){
        printf("The queue is empty\n");
        return 0;
    }
    return q->front->next->data;
}

int main(){
    Queue *q=initQueue();
    enqueue(q,10);
    enqueue(q,20);
    enqueue(q,30);
    enqueue(q,40);
    enqueue(q,50);
    
    ElemType e;
    dequeue(q,&e);
    printf("chudui %d\n",e);
    dequeue(q,&e);
    printf("chudui %d\n",e);
    printf("%d\n",get_front_node(q));
    return 0;
}