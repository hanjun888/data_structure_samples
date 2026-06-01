//层序遍历法
//其中ElemType1其实就是char
//ElemType2就是BiTree,这个队列里面就意味着存指针
//还有就是老师写的是equeue,我后面写的是enqueue,干脆就这样吧
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef char ElemType1;
//定义树的节点的结构，画蓝图
typedef struct TreeNode{
    ElemType1 data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;
//定义这个全局字符串变量
char str[]="ABDH#K###E##CFI###G#J##";
int idx=0;
//创建树
void createTree(BiTree *T){
    ElemType1 ch;
    ch=str[idx++];
    if (ch=='#')
    {
        *T=NULL;
    }
    else
    {
        *T=(BiTree)malloc(sizeof(TreeNode));
        (*T)->data=ch;
        createTree(&(*T)->lchild);
        createTree(&(*T)->rchild);
    }
}

typedef BiTree ElemType2;
//定义一个队列，用来存储树的每一个节点
typedef struct queue{
    ElemType2 *data;
    int front;
    int rear;
}Queue;

//初始化队列
Queue* initQueue(){
    Queue *q=(Queue*)malloc(sizeof(Queue));
    q->data=(ElemType2*)malloc(sizeof(ElemType2)*MAXSIZE);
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
int enqueue(Queue *q,ElemType2 e){
    if ((q->rear+1)%MAXSIZE==q->front){
        printf("The Queue is full\n");
        return 0;
    }
    q->data[q->rear]=e;
    q->rear=(q->rear+1)%MAXSIZE;
    return 1;
}

//出队
int dequeue(Queue *q,ElemType2 *e){
    if (q->rear==q->front){
        printf("The Queue is empty\n");
        return 0;
    }
    *e=q->data[q->front];
    q->front=(q->front+1)%MAXSIZE;
    return 1;
}

//计算队列里面现在的元素的个数
//这里虽然我们用的是循环队列，但是我们默认就是普通队列，计算rear-front即可
int queueSize(Queue *q){
    if (isEmpty(q)==1){
        return 0;
    }
    else{
        int x;
        x=(q->rear)-(q->front);
        return x;
    }
}

//计算出树的深度
int maxDepth(TreeNode* root){
    if (root==NULL){
        return 0;
    }
    int depth=0;
    Queue *q=initQueue();
    enqueue(q,root);
    while(isEmpty(q)!=1){
        //这个count才是精髓，每一层的节点塞进去完了之后，再让count看队列里面的元素个数
        //然后每出队一个这一层的节点的元素，count--，直到出队完，那么就是这一层访问完了，所以深度加1
        int count=queueSize(q);
        while(count>0){
            TreeNode *curr;
            //取地址记录当前的节点
            dequeue(q,&curr);
            if (curr->lchild!=NULL){
                enqueue(q,curr->lchild);
            }
            if (curr->rchild!=NULL){
                enqueue(q,curr->rchild);
            }
            //左右孩子塞进去之后，自己出队了，就少一个元素，所以--
            count--;
        }
        //当上面那一层的元素都出队了，那么就代表上一层数完了，层数加1
        depth++;
    }
    //把这个深度返回出去
    return depth;
}

//主函数
int main(int agrc,char const *argv[]){
    BiTree T;
    createTree(&T);
    printf("%d",maxDepth(T));
}