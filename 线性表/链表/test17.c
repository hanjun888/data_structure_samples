//双向链表的头插法，尾插法，指定位置插入节点，指定位置删除节点
#include<stdio.h>
#include<stdlib.h>

//定义数据域的类型
typedef int ElemType;

//定义节点的结构
typedef struct node{
    ElemType data;
    struct node *prev;
    struct node *next;
}Node;

//初始化一个双向链表，但是只有一个头节点
Node* initList(){
    Node *head=(Node*)malloc(sizeof(Node));
    head->data=0;
    head->next=NULL;
    head->prev=NULL;
    return head;
}

//头插入法
int insertHead(Node *L,ElemType e){
    Node *p=L;
    Node *q=(Node*)malloc(sizeof(Node));
    q->data=e;
    if (L->next==NULL){
        p->next=q;
        q->next=NULL;
        q->prev=p;
    }
    else{
        q->prev=p;
        p->next->prev=q;
        q->next=p->next;
        p->next=q;
    }
    return 1;
}

//尾插入法
Node* get_tail(Node *L){
    Node *p=L;
    while (p->next!=NULL){
        p=p->next;
    }
    return p;
}
Node* insertTail(Node *tail,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->prev=tail;
    p->next=NULL;
    tail->next=p;
    return p;
}

//指定位置插入节点
int insertNode(Node *L,int pos,ElemType e){
    Node *p=L;
    for (int i=0;i<pos-1;i++){
        p=p->next;
        if (p->next==NULL){
            printf("The position you insert is not exited\n");
            return 0;
        }
    }
    Node *q=(Node*)malloc(sizeof(Node));
    q->data=e;
    q->prev=p;
    p->next->prev=q;
    q->next=p->next;
    p->next=q;
    return 1;
}

//指定位置删除节点
void deleteNode(Node *L,int pos){
    Node *p=L;
    for (int i=0;i<pos-1;i++){
        p=p->next;
        if (p->next==NULL){
            printf("The position you insert is not exited\n");
        }
    }
    Node *q=p->next;
    p->next=q->next;
    q->next->prev=p;
    free(q);
}

//遍历链表的数据域
void listNode(Node *L){
    Node *p=L;
    while (p->next!=NULL){
        p=p->next;
        printf(" %d",p->data);
    }
    printf("\n");
}

//主函数
int main(int argc,char const *argv[]){

    //头插法检验
    Node *list=initList();
    insertHead(list,30);
    insertHead(list,20);
    insertHead(list,10);
    listNode(list);

    //尾插法检验
    Node *tail=get_tail(list);
    tail=insertTail(tail,40);
    tail=insertTail(tail,50);
    tail=insertTail(tail,60);
    tail=insertTail(tail,70);
    listNode(list);
    
    //指定位置节点插入
    insertNode(list,6,99);
    listNode(list);

    //指定位置节点删除
    deleteNode(list,4);
    listNode(list);
    
    return 0;
}



