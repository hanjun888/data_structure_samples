//二叉排序树 删除操作
/*
删除操作主要分为3类
1.删除的是叶子节点，这不会对树的结构产生影响，那么可以直接删除
2.删除的节点只有一个孩子，那么子承父业即可
3.删除的节点有左孩子，也有右孩子
第一种情况和第二种情况比较容易实现，对于第三种情况，我们做如下操作：
目的是找到在以被删除节点为根的树里面，找到一个节点的值和被删除的节点的值最接近
那么有两个choice:
右子树的最小节点代替
左子树的最大节点代替
*/
#include<stdio.h>
#include<stdlib.h>

typedef int ElemType;

//定义树的节点结构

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

int delete(BiTree *d){
    BiTree temp,record;

    if ((*d)->rchild==NULL){
        //情况1：只有左子树或者是没有子节点
        temp=*d;
        *d=(*d)->lchild;
        free(temp);
    }
    else if(((*d)->lchild)==NULL){
        //情况2：只有右子树
        temp=*d;
        *d=(*d)->rchild;
        free(temp);
    }
    else{
        //情况3，左右子树都有，找到左子树中最大的节点并且替换
        temp=*d;
        record=(*d)->lchild;
        while(record->rchild!=NULL){
            temp=record;
            record=record->rchild;
        }

        //替换掉当前的值
        (*d)->data=record->data;

        //删除替代节点
        if (temp!=*d){
            temp->rchild=record->lchild;
        }
        else{
            temp->lchild=record->lchild;
        }
    }
}

int delete_bst(BiTree *T,int value){
    if (*T==NULL){
        printf("not found\n");
        return 0;
    }
    else{
        if ((*T)->data==value){
            return delete(T);
        }
        else if((*T)->data>value){
            return delete_bst(&(*T)->lchild,value);
        }
        else{
            return delete_bst(&(*T)->rchild,value);
        }
    }
}

int main(int argc,char const *argv[]){
    int i=0;
    BiTree T=NULL;
    //构建初始二叉排序树
    int treeArr[]={70,55,49,30,39,53,80,75,98,95};
    for (int i=0;i<10;i++){
        insert_bst(&T,treeArr[i]);
    }
    preOrder(T);
    printf("\n");
    delete_bst(&T,49);//删除指定节点

    preOrder(T);//再次输出
    printf("\n");
    return 0;
}
