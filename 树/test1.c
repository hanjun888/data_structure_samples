//用递归的方式去读取字符串，创建一棵树
#include<stdio.h>
#include<stdlib.h>

typedef char ElemType;
typedef int ElemType1;
typedef struct TreeNode{
    ElemType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;
char str[]="ABDH#K###E##CFI###G#J##";
int idx=0;


/*这里使用二级指针的原因如下：
在main函数中，如果我们的创建树的函数的参数是T,而不是*T，那么其实只是相当于create这个函数内部申明
了一个地址指向那个根节点，而函数外层，就是在main函数里面申明的 BiTree T，这个T还是没有指向根节点，
因为凡是用到了函数的地方，传进去的都是值，是把那个值复制一份传进来使用，如果我们用*T，那么相当于改
变了外层的T这个指针的值，让这个地址真正指向第一层create函数里面malloc的那块地址。实现了上下层的一
个连接。同样，当根节点创建好之后，T真正指向了这个根节点，那么在第一层createTree函数里面第一次调用
createTree(&(*T)->lchild)的话，(*T)->lchild)是一个指针，想要让这个指针真正指向根节点的左孩子，
那么就需要再取一下这个地址的地址，不然(*T)->lchild)是无法真正指向左儿子的，也就是说第二层函数里面
确实生成了一个左儿子节点，但是上层创造的根节点里面的struct TreeNode *lchild并没有真正指向左儿子，
后面的右儿子也是如此，这样才能实现每一层找得到下面那一层。其实主要是因为没有return导致的，毕竟我们
之前创建链表的时候是return过的，这里不过是老师想给大家展示一下新的创建链式结构的数据存储方式。
*/
void createTree(BiTree *T){
    ElemType ch;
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
/*
当然在这里我也使用了一级指针的方式，
只需要每次函数结束的时候返回那个地址就行，返回的地址
就能让上面那一层的节点连接到下面这一层的节点，
T->lchild = createTree();
T->rchild = createTree();
return T;
前面的createTree函数没有return,这里有，这是灵魂。

BiTree createTree(){
    ElemType ch;
    ch=str[idx++];
    if (ch=='#')
    {
        return=NULL;
    }
    BiTree T = (BiTree)malloc(sizeof(TreeNode));
    T->data = ch;
    T->lchild = createTree();
    T->rchild = createTree();
    return T;
}

*/


void preOrder(BiTree T){
    if (T==NULL){
        return;
    }
    printf("%c ",T->data);
    preOrder(T->lchild);
    preOrder(T->rchild);
}

//这里还有一种非递归的前序遍历方法，但是没有在main函数中调用
/*
void iterPreOrder(Stack *s,BiTree T){
    while(T!=NULL || isEmpty(s)!=0){
        while(T!=NULL){
            printf(" %c",T->data);
            push(s,T);
            T=T->lchild;
        }
        pop(s,&T);
        T=T->rchild;
    }
}
*/

void inOrder(BiTree T){
    if (T==NULL){
        return;
    }
    inOrder(T->lchild);
    printf("%c ",T->data);
    inOrder(T->rchild);
}

void postOrder(BiTree T){
    if (T==NULL){
        return;
    }
    postOrder(T->lchild);
    postOrder(T->rchild);
    printf("%c ",T->data);
}

int main(int agrc,char const *argv[]){
    BiTree T;
    createTree(&T);
    preOrder(T);
    printf("\n");
    inOrder(T);
    printf("\n");
    postOrder(T);
    printf("\n");
    return 0;
}
