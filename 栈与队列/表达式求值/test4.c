#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
typedef int ElemType;
typedef struct stack{
    ElemType *data;
    int top;
}Stack;

//定义一个枚举结构体，里面包括各种运算操作
typedef enum{
    LEFT_PARE,RIGHT_PARE,
    ADD,SUB,MUL,DIV,MOD,
    EOS,NUM
}ContentType;

//定义全局中缀表达式
//char expr[]="x/(i-j)*y";
//char expr[]="a*(b+c)/d";
char expr[]="((a+b)*c-d)/e";

//遍历中缀表达式里面的每一个字符
int getToken(char *symbol,int *index){
    *symbol=expr[*index];
    *index=*index+1;
    switch (*symbol){
        case '(':
            return LEFT_PARE;
        case ')':
            return RIGHT_PARE;
        case '+':
            return ADD;
        case '-':
            return SUB;
        case '*':
            return MUL;
        case '/':
            return DIV;
        case '%':
            return MOD;
        case '\0':
            return EOS;
        default:
            return NUM;
    }
}

//打印每一个字符
int print_token(ContentType token){
    switch (token){
        case ADD:
            printf("+");
            break;
        case SUB:
            printf("-");
            break;
        case MUL:
            printf("*");
            break;
        case DIV:
            printf("/");
            break;
        case MOD:
            printf("%%");
            break;
        default:
            return 0;
    }
}


//初始化
Stack* initStack(){
    Stack *s=(Stack*)malloc(sizeof(Stack));
    s->data=(ElemType*)malloc(sizeof(ElemType)*MAXSIZE);
    s->top=-1;
    return s;
}

//入栈
int push(Stack *s,ElemType e){
    if (s->top>=MAXSIZE){
        printf("The Stack is full\n");
        return 0;
    }
    else{
        s->top++;
        s->data[s->top]=e;
        return 1;
    }
}


//出栈
int pop(Stack *s,ElemType *e){
    if (s->top==-1){
        printf("The Stack is empty\n");
        return 0;
    }
    else{
        *e=s->data[s->top];
        s->top--;
        return 1;
    }
}

//获取栈顶元素
int getTop(Stack *s,ElemType *e){
    if (s->top==-1){
        printf("The Stack is empty\n");
        return 0;
    }
    *e=s->data[s->top];
    return 1;
}

//转换为后缀表达式
void postfix(Stack *s){
    int in_stack[] = {0, 19, 12, 12, 13, 13, 13, 0, 0};
    int out_stack[] = {20, 19, 12, 12, 13, 13, 13, 0, 0};
    ContentType token;
    int index=0;
    s->data[0]=EOS;
    s->top++;
    char symbol;
    ElemType e;
    token=getToken(&symbol,&index);
    while(token!=EOS){

        if (token==NUM){
            printf("%c",symbol);
        }
        
        else if(token==LEFT_PARE){
            push(s,token);
        }
        
        else if (token==RIGHT_PARE){
            while(s->data[s->top]!=LEFT_PARE){
                pop(s,&e);
                print_token(e);
            }
            pop(s,&e);
        }

        else {
            while (in_stack[s->data[s->top]]>=out_stack[token]){
                //printf("%c",symbol);
                //printf("t");
                pop(s,&e);
                //printf("t");
                print_token(e);
                //printf("%d",e);
                //printf("t");
            }
            push(s,token);
        }
        token=getToken(&symbol,&index);
    }
    while(s->top!=-1){
        pop(s,&e);
        print_token(e);
    }
}

int main(int argc,char const *argv[]){
    Stack *s=initStack();
    printf("%s\n",expr);
    postfix(s);
    return 0;
}





