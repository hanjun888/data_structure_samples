//栈的顺序结构
//1.栈的初始化
//2.判断栈是否为空
//3.进栈/压栈
//4.出栈
//5.获取栈顶元素
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int ElemType;
typedef struct{
    ElemType data[MAXSIZE];
    int top;
}Stack;

//1.栈的初始化
void initStack(Stack *s){
    s->top=-1;
}

//2.判断栈是否为空
int isEmpty(Stack *s){
    if (s->top==-1){
        printf("The Stack is empty\n");
        return 1;
    }
    else{
        printf("The Stack is not empty\n");
        return 0;
    }
}

//进栈
int push(Stack *s,ElemType e){
    if (s->top>=MAXSIZE-1){
        printf("The Stack is full\n");
        return 0;
    }
    s->top++;
    s->data[s->top]=e;
    return 1;
}

//出栈
int pop(Stack *s,ElemType *e){
    if (s->top==-1){
        printf("The Stack is empty\n");
    }
    else{
        *e=s->data[s->top];
        s->top--;
        return 1;
    }
}

int main(int argc,char const *argv[]){
    Stack s;
    initStack(&s);
    isEmpty(&s);
    push(&s,1);
    push(&s,2);
    push(&s,3);
    push(&s,4);
    push(&s,5);
    push(&s,6);
    for (int i=0;i<=s.top;i++){
        printf(" %d",s.data[i]);
    }
    printf("\n");
    printf("s.top is %d\n",s.top);
    isEmpty(&s);
    int x,y,z;
    pop(&s,&x);
    printf("x is %d\n",x);
    pop(&s,&y);
    printf("y is %d\n",y);
    pop(&s,&z);
    printf("z is %d\n",z);
    for (int i=0;i<=s.top;i++){
        printf(" %d",s.data[i]);
    }
    printf("\n");
}


