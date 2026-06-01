#include<stdio.h>
#include<stdlib.h>

typedef char ElemType;
typedef struct ThreadNode{
    ElemType data;
    struct ThreadNode *lchild;
    struct ThreadNode *rchild;
    //lflag和rflag为0的时候表示真正的有左儿子和右儿子，
    //不然就是前驱和后继线索
    int lflag;
    int rflag;
}ThreadNode;

//方便定义一级指针和二级指针
typedef ThreadNode* ThreadTree;

char str[]="ABDH##I##EJ###CF##G##";
int idx=0;

//全局变量记录每一步的前驱
ThreadTree prev;

void createTree(ThreadTree *T){
    ElemType ch;
    ch=str[idx++];
    if (ch=='#')
    {
        *T=NULL;
    }
    else
    {
        //ThreadTree相当于ThreadNode*
        *T=(ThreadTree)malloc(sizeof(ThreadNode));
        (*T)->data=ch;
        //造左子树
        createTree(&(*T)->lchild);
        if ((*T)->lchild!=NULL)
        {
            (*T)->lflag=0;
        }
        //造右子树
        createTree(&(*T)->rchild);
        if ((*T)->rchild!=NULL)
        {
            (*T)->rflag=0;
        }
    }
}

//线索化这个二叉树
void threading(ThreadTree T){
    if (T!=NULL)
    {
        //这里其实类似于左，中，右的那种递归的感觉
        threading(T->lchild);
        //叶子的前驱
        if (T->lchild==NULL)
        {   
            //先确定标志位，再确定左右儿子
            T->lflag=1;
            T->lchild=prev;
        }
        //叶子的后继
        if (prev->rchild==NULL)
        {   
            //先确定标志位，再确定左右儿子
            prev->rflag=1;
            prev->rchild=T;
        }
        //上一个prev已经更新了后继，那么prev需要挪动到下一个位置
        prev=T;
        threading(T->rchild);
    }
}

//开始线索化
void inOrderThreading(ThreadTree *head,ThreadTree T){
    *head=(ThreadTree)malloc(sizeof(ThreadNode));
    (*head)->lflag=0;
    (*head)->rflag=1;
    (*head)->rchild=(*head);
    //如果树都不存在，当然类似于空链表，头节点的后继就是自己即可
    if (T==NULL){
        (*head)->lchild=*head;

    }
    else{
        //初始化一下，让这个头节点的左儿子指向树的根节点，
        //然后这个prev就是现在的前驱节点
        (*head)->lchild=T;
        prev=(*head);
        //线索化树的所有节点
        threading(T);
        //最后一个节点线索化
        prev->rchild=(*head);
        prev->rflag=1;
        //头节点的右孩子指向最后一个节点
        (*head)->rchild=prev;
    }
}

//使用线索进行中序遍历
void inOrder(ThreadTree T){
    ThreadTree curr;
    curr=T->lchild;
    while (curr!=T){
        while (curr->lflag==0)
        {
            curr=curr->lchild;
        }
        printf("%c ",curr->data);
        while (curr->rflag==1 && curr->rchild!=T)
        {
            curr=curr->rchild;
            printf("%c ",curr->data);
        }
        curr=curr->rchild;
    }
    printf("\n");
}

//主函数
int main(int agrc,char const *argv[])
{
    ThreadTree head;
    ThreadTree T;
    //创建
    createTree(&T);
    //线索化
    inOrderThreading(&head,T);
    //基于线索遍历
    inOrder(head);
    return 0;
}