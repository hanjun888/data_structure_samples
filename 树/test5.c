//首先要判断每一个节点是否为叶子节点，其次要判断叶子节点所在的层数
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int ElemType;
//定义树的节点
typedef struct TreeNode{
    ElemType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;


typedef TreeNode* BiTree;
int idx=0;
//定义全局权重数组
int weight[]={100,42,15,-1,-1,27,-1,-1,58,28,13,5,-1,-1,8,-1,-1,15,-1,-1,30,-1,-1};
//创建树,这里我们没有使用返回值，所以用的是递归，那么就需要双重指针
void createTree(BiTree *T){
    int w;
    w=weight[idx++];
    if (w==-1)
    {
        *T=NULL;
    }
    else
    {
        *T=(BiTree)malloc(sizeof(TreeNode));
        (*T)->data=w;
        createTree(&(*T)->lchild);
        createTree(&(*T)->rchild);
    }
}

//先把test4里面的求深度的代码抄过来，加以改写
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
int isEmpty(Queue *Q)
{
    if (Q->front==Q->rear)
    {
        printf("The Queue is empty\n");
        return 1;
    }
    else
    {
        return 0;
    }
}

//入队
int enqueue(Queue *q,ElemType2 e)
{
    if ((q->rear+1)%MAXSIZE==q->front)
    {
        printf("The Queue is full\n");
        return 0;
    }
    q->data[q->rear]=e;
    q->rear=(q->rear+1)%MAXSIZE;
    return 1;
}

//出队
int dequeue(Queue *q,ElemType2 *e)
{
    if (q->rear==q->front)
    {
        printf("The Queue is empty\n");
        return 0;
    }
    *e=q->data[q->front];
    q->front=(q->front+1)%MAXSIZE;
    return 1;
}

//计算队列里面现在的元素的个数
//这里虽然我们用的是循环队列，但是我们默认就是普通队列，计算rear-front即可
int queueSize(Queue *q)
{
    if (isEmpty(q)==1)
    {
        return 0;
    }
    else
    {
        int x;
        x=(q->rear)-(q->front);
        return x;
    }
}

//计算出树的深度
int maxDepth(TreeNode* root)
{
    if (root==NULL)
    {
        return 0;
    }
    int depth=0;
    Queue *q=initQueue();
    enqueue(q,root);
    while(isEmpty(q)!=1)
    {
        int count=queueSize(q);
        while(count>0)
        {
            TreeNode *curr;
            //取地址记录当前的节点
            dequeue(q,&curr);
            if (curr->lchild!=NULL)
            {
                enqueue(q,curr->lchild);
            }
            if (curr->rchild!=NULL)
            {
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

//计算叶节点的带权路径长度之和,参考之前写的那个求树的深度
int WSL=0;
int calculateWTL(BiTree T)
{
    if (T==NULL)
    {
        return 0;
    }
    int depth=0;
    Queue *q=initQueue();
    enqueue(q,T);
    while(isEmpty(q)!=1)
    {
        int count=queueSize(q);
        while(count>0)
        {
            TreeNode *curr;
            dequeue(q,&curr);
            if (curr->lchild!=NULL)
            {
                enqueue(q,curr->lchild);
            }
            if (curr->rchild!=NULL)
            {
                enqueue(q,curr->rchild);
            }
            else
            {
                if (curr->lchild==NULL && curr->rchild==NULL)
                {
                    WSL=WSL+curr->data*depth;
                }
                else
                {
                    WSL=WSL+0;
                }
            }
            count--;
        }
        depth++;
    }
}

int main(int argc,char const *agrv[])
{
    BiTree T;
    createTree(&T);
    calculateWTL(T);
    printf("%d\n",WSL);
    return 0;
}


