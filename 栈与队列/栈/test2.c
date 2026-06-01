#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int ElemType;
typedef struct{
    ElemType *data;
    int top;
}Stack;

Stack* initStack(){
    Stack *s=(Stack*)malloc(sizeof(Stack));
    s->data=(ElemType*)malloc(sizeof(ElemType)*MAXSIZE);
    s->top=-1;
    return s;
}

int push(Stack *s,ElemType e){
    if (s->top>=MAXSIZE-1){
        printf("The Stack is full\n");
        return 0;
    }
    s->top++;
    s->data[s->top]=e;
    return 1;
}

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

int getTop(Stack *s,ElemType *e){
    if (s->top==-1){
        printf("The Stack is empty\n");
        return 0;
    }
    else{
        *e=s->data[s->top];
        return 1;
    }
}

int main(int agrc,char const *argv[]){
    Stack *s=initStack();
    push(s,1);
    push(s,2);
    push(s,3);
    push(s,4);
    push(s,5);
    ElemType e;
    pop(s,&e);
    printf("e is %d\n",e);
    ElemType f;
    getTop(s,&f);
    printf("f is %d\n",f);
    return 0;
}