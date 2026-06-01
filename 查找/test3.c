//二叉排序树，插入，查找，删除
#include<stdio.h>
#include<stdlib.h>

typedef int Elemtype;

typedef struct TreeNode
{
    Elemtype data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;

int treeArr[]={70,55,49,30,-1,39,-1,-1,53,-1,-1,-1,80,75,-1,-1,80,75,-1,-1,98,95,-1,-1,-1};
int idx=0;
void createTree(BiTree *T){
    Elemtype num;
    num=treeArr[idx++];
    if (num==-1){
        *T=NULL;
    }
    else{
        *T=(BiTree)malloc(sizeof(TreeNode));
        (*T)->data=num;
        createTree(&(*T)->lchild);
        createTree(&(*T)->rchild);
    }
}

void preOrder(BiTree T){
    if (T==NULL){
        return;
    }
    printf("%d ",T->data);
    preOrder(T->lchild);
    preOrder(T->rchild);
}

/*
查找二叉排序树中是否包含指定值 value
参数 T:当前子树根节点
参数value:要查找的值
参数parent:当前节点的父节点
参数pos:指针变量，用于返回找到的节点
返回值：1表示找到，0表示没有找到
*/

int search_bst(BiTree T,int value,BiTree parent,BiTree *pos){
    if (T==NULL){
        *pos=parent;
        return 0;
    }
    if (T->data==value){
        *pos=T;
        return 1;
    }
    if (T->data>value){
        return search_bst(T->lchild,value,T,pos);//要查找到值比当前节点的值小，往左边查
    }
    else{
        return search_bst(T->rchild,value,T,pos);//要查找的值比当前节点的值大，往右边查
    }
}

int main(){
    BiTree T;
    
    createTree(&T);

    BiTree searchT;

    search_bst(T,53,NULL,&searchT);

    preOrder(T);

    printf("\n");

    printf("%d\n",searchT->data);

    return 0;
}