#include<stdio.h>
#include<stdlib.h>

typedef int ElemType;
typedef struct stack{
    ElemType data;
    struct stack *next;
}Stack;

Stack* initStack(){
    Stack *s=(Stack*)malloc(sizeof(Stack));
    s->data=0;
    s->next=NULL;
    return s;
}

int isEmpty(Stack *s){
    if (s->next==NULL){
        printf("empty\n");
        return 1;
    }
    else{
        return 0;
    }
}
//注意，这里和链表的头插法是一样的，不是尾插法
int push(Stack *s,ElemType e){
    Stack *p=(Stack*)malloc(sizeof(Stack));
    p->data=e;
    p->next=s->next;
    s->next=p;
    return 1;
}
//这里的删除也不一样了，是删除头部的元素，是因为头节点指向的是栈顶不是栈底
int pop(Stack *s,ElemType *e){
    if (s->next==NULL){
        printf("The Stack is empty\n");
        return 0;
    }
    Stack *p=s->next;
    *e=p->data;
    s->next=p->next;
    free(p);
    return 1;
}

int getTop(Stack *s,ElemType *e){
    if (s->next==NULL){
        printf("The Stack is empty\n");
        return 0;
    }
    else{
        *e=s->next->data;
        return 1;
    }
}

int main(int argc,char const *argv[]){
    Stack *s=initStack();
    push(s,1);
    push(s,2);
    push(s,3);
    push(s,4);
    push(s,5);
    push(s,6);

    ElemType e;
    pop(s,&e);
    printf("e is %d\n",e);

    getTop(s,&e);
    printf("e is %d\n",e);

    return 0;
}