//二叉排序树，插入
//这里我们默认插入的数字和里面已经存储的数字的值是不同的，不然不好写
//主要分两种情况
//1.要插入的数字在二叉树里面，那插入操作无法执行成功
//2.要插入的数字不在二叉树里面，那直接插入即可，但是插入的位置都是叶子节点的位置，不需要在中间插入

#include<stdio.h>
#include<stdlib.h>

typedef int ElemType;

typedef struct TreeNode{
    ElemType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;


//前序遍历
void preOrder(BiTree T){
    if (T==NULL){
        return;
    }
    printf("%d ",T->data);
    preOrder(T->lchild);
    preOrder(T->rchild);
}

//查找一下元素是否存在于二叉树中
//如果存在，pos指向该节点，并且函数则返回1
//如果没有找到,pos指向应该插入位置的父节点，并且返回0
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
        //当前值大于目标值，向左子树查找
        return search_bst(T->lchild,value,T,pos);//要查找到值比当前节点的值小，往左边查
    }
    else{
        //当前值小于目标值，向右子树查找
        return search_bst(T->rchild,value,T,pos);//要查找的值比当前节点的值大，往右边查
    }
}

//test3里面写了创建树的那个函数，这里我们就不需要写了
//因为这里我们有插入的函数，即使要插入的树是空树我们也能插入
//如果值已经存在。插入失败，返回0，否则就是插入成功，返回1
int insert_bst(BiTree *T,int value){
    BiTree parent,pos;
    BiTree curr;
    int status=search_bst(*T,value,NULL,&pos);
    if (status == 0){
        //说明没有找到
        curr=(BiTree)malloc(sizeof(TreeNode));
        curr->data=value;
        curr->lchild=NULL;
        curr->rchild=NULL;
        //如果树为空，新节点作为根节点
        if (pos==NULL){
            *T=curr;
        }
        //插入为左子节点
        else if(value<pos->data){
            pos->lchild=curr;
        }
        //插入为右子节点
        else{
            pos->rchild=curr;
        }
        return 1;
    }
    else{
        //如果已经存在了，那么就不插入
        return 0;
    }


}


int main(int argc,char const *argv[]){
    int i=0;
    BiTree T=NULL;
    int treeArr[]={70,55,49,30,39,53,80,75,98,95};
    for (int i=0;i<10;i++){
        insert_bst(&T,treeArr[i]);
    }
    preOrder(T);//查看当前的树的结构
    printf("\n");
    insert_bst(&T,99);//插一个新值 99
    preOrder(T);
    printf("\n");
    return 0;
}