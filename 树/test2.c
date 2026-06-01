//用非递归的方式去创建树和前序遍历,这里我们都默认是二叉树
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#define MAXSIZE 100
//创建树的节点的结构
typedef char ElemType1;//这个是节点的数据域类型
typedef struct TreeNode{
    ElemType1 data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
    //由于使用递归创建树的方式可以自己入栈出栈，我们这里自己手动入栈出栈非常麻烦，
    //所以这里使用两个变量完成在递归里面隐式的入栈出栈，按照GPT的方式是一个state变量，
    //0就是左右子树不确定，1就是左子树确定，右子树不确定，2就是左右子树都确定
    //但是我们这里使用双变量，类似于线索二叉树的感觉，tag=0表示对应方向的子树没弄完
    int ltag;
    int rtag;
}TreeNode;

//画栈的蓝图
typedef TreeNode* ElemType2;
typedef struct stack{
    ElemType2 data[MAXSIZE];
    int top;
}Stack;

//栈的初始化方法
void initStack(Stack *s){
    s->top=-1;
}

//判断栈是不是空
int isEmpty(Stack *s){
    if(s->top==-1){
        return 1;
    }
    else{
        return 0;
    }
}
//入栈
int push(Stack *s,ElemType2 T){
    if (s->top>=MAXSIZE){
        printf("The Stack is full\n");
        return 0;
    }
    s->top=s->top+1;
    s->data[s->top]=T;
    return 1;
}

//出栈
int pop(Stack *s,ElemType2 *T){
    if (s->top==-1){
        printf("The Stack is empty\n");
        return 0;
    }
    *T=s->data[s->top];
    s->top--;
    return 1;
}


//定义一个全局字符串
char str[]="ABDH#K###E##CFI###G#J##";
//字符串读取位置记数ID
int idx=0;

//求这个字符串的长度
int str_length(char str[]){
    return strlen(str);
}

//利用循环创建树，自己手动进行入栈，出栈
//并且这里我是有返回值的，递归创建是传参去继承，而不是返回值来赋给它
//还有，既然我们这里都用循环了，没必要用二级指针
//另外就是，如果真的要用二级指针，写法如下：
//TreeNode** T = (TreeNode**)malloc(sizeof(TreeNode*)); // 一级：指针容器
//*T = (TreeNode*)malloc(sizeof(TreeNode));             // 二级：真正节点
//这样写太麻烦了，没有必要
TreeNode* createTree(Stack *s){
    ElemType2 T=(ElemType2)malloc(sizeof(TreeNode));
    //待会儿用根节点返回
    ElemType2 root=(ElemType2)malloc(sizeof(TreeNode));
    //用递归的方式去读取字符串，创建一棵树
    char ch;
    //先让根节点有所指向，根节点的数据域就是第一个字符
    //既然创建树了，就一定有一个根节点
    (T)->data=str[0];
    (T)->lchild=NULL;
    (T)->rchild=NULL;
    (T)->ltag=0;
    (T)->rtag=0;
    root=T;
    push(s,T);
    idx++;
    while(idx<str_length(str)){
        ch=str[idx];
        
        //先左边，后右边，先加左子树，后加右子树，左边ltag为0，就优先加左边的子树，再看右边
        if ((T)->ltag==0){
            if (ch=='#'){
                (T)->lchild=NULL;
                (T)->ltag=1;
                idx++;
            }
            else{
                //新节点指向
                ElemType2 NewNode=(ElemType2)malloc(sizeof(TreeNode));
                (NewNode)->data=ch;
                (NewNode)->lchild=NULL;
                (NewNode)->rchild=NULL;
                (NewNode)->ltag=0;
                (NewNode)->rtag=0;
                //新节点不是空，就要压栈
                push(s,NewNode);
                (T)->lchild=NewNode;
                (T)->ltag=1;
                (T)=NewNode;
                idx++;
            }
        }
        else{
            if ((T)->rtag==0){
                if (ch=='#'){
                    (T)->rchild=NULL;
                    (T)->rtag=1;
                    idx++;
                }
                else{
                    //新节点指向
                    ElemType2 NewNode=(ElemType2)malloc(sizeof(TreeNode));
                    NewNode->data=ch;
                    NewNode->lchild=NULL;
                    NewNode->rchild=NULL;
                    NewNode->ltag=0;
                    NewNode->rtag=0;
                    //新节点不为空，压栈一手
                    push(s,NewNode);
                    //继承一下
                    (T)->rchild=NewNode;
                    (T)->rtag=1;
                    (T)=NewNode;
                    idx++;
                }
            }
            else{
                //栈顶元素的左子树右子树都确定了，那么直接出栈，但是扫描的字符还是这一个，idx不能加1
                pop(s,&T);
                T=s->data[s->top];
            }
        }
    }
    return root;
}

//循环的方式前序遍历
void IterPreOder(Stack *s,ElemType2 T){
    while(T!=NULL || isEmpty(s)!=1){
        while(T!=NULL){
            printf("%c ",T->data);
            push(s,T);
            T=T->lchild;
        }
        pop(s,&T);
        T=T->rchild;
    }
}
//主函数，先造树，再读树
int main(int argc,char const *argv[]){
    Stack *s = (Stack*)malloc(sizeof(Stack));
    initStack(s);
    ElemType2 root=createTree(s);
    //两个栈不是共用的，一个是造树,一个是存造好了之后的树的每一个节点，前序遍历
    Stack *s1 = (Stack*)malloc(sizeof(Stack));
    initStack(s1);
    //循环的方式去前序遍历
    IterPreOder(s1,root);
    return 0;
}