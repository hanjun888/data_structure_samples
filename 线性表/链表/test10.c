#include<stdio.h>
#include<stdlib.h>

typedef char ElemType;
typedef struct node{
    ElemType data;
    struct node *next;
}Node;

//初始化
Node* initList(){
    Node *L=(Node*)malloc(sizeof(Node));
    L->data=0;
    L->next=NULL;
    return L;
}

//求链表长度
int get_length(Node *L){
    int len=0;
    Node *p=L;
    while(p->next!=NULL){
        p=p->next;
        len++;
    }
    printf("The len of NodeList is %d\n",len);
    return len;
}

//找到链表的尾节点
Node* get_tail(Node *L){
    Node *p=L;
    while(p->next!=NULL){
        p=p->next;
    }
    return p;
}

//尾插法
Node* insertTail(Node *tail,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->next=NULL;
    tail->next=p;
    return p;
}

//头插法
int insertHead(Node *L,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->next=L->next;
    L->next=p;
    return 1;
}

//遍历链表的数据域
void listNode(Node *L){
    Node *p=L->next;
    while(p!=NULL){
        printf("%c\n",p->data);
        p=p->next;
    }
    printf("\n");
}

//主函数
int main(int argc,char const *argv[]){
    Node *tail_part=initList();
    Node *tail=insertTail(tail_part,'i');
    tail=insertTail(tail,'n');
    tail=insertTail(tail,'g');
    listNode(tail_part);
    Node *str1=initList();
    Node *str2=initList();

    /*
    insertHead(str1,'d');
    insertHead(str1,'a');
    insertHead(str1,'0');
    insertHead(str1,'l');
    */

    Node *tail1=insertTail(str1,'l');
    tail1=insertTail(tail1,'o');
    tail1=insertTail(tail1,'a');
    tail1=insertTail(tail1,'d');

    tail1->next=tail_part->next;
    listNode(str1);
    /*
    Node *tail1=get_tail(str1);
    tail1->next=tail_part->next;
    */

    /*
    insertHead(str2,'e');
    insertHead(str2,'b');
    */

    Node *tail2=insertTail(str2,'b');
    tail2=insertTail(tail2,'e');
    tail2->next=tail_part->next;
    listNode(str2);

    /*
    Node *tail2=get_tail(str2);
    tail2->next=tail_part->next;
    */


    int m=get_length(str1);
    int n=get_length(str2);
    //int k=get_length(tail_part);
    int delta=m-n;
    Node *p=str1;
    Node *q=str2;
    if (delta>=0){
        for (int i=0;i<delta;i++){
            p=p->next;
        }
    }
    if (delta<0){
        for (int i=0;i<-delta;i++){
            q=q->next;
        }
    }
    while(p!=q){
        p=p->next;
        q=q->next;
    }
    printf("%c",p->data);
    return 0;
}