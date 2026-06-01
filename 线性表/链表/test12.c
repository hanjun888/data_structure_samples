#include<stdio.h>
#include<stdlib.h>

typedef int ElemType;
typedef struct node{
    ElemType data;
    struct node *next;
}Node;

Node* initList(){
    Node *L=(Node*)malloc(sizeof(Node));
    L->data=0;
    L->next=NULL;
    return L;
}

Node* getTail(Node *L){
    Node *p=L;
    while(p->next!=NULL){
        p=p->next;
    }
    return p;
}

Node* insertTail(Node *tail,ElemType e){
    //Node *p=tail;
    Node *q=(Node*)malloc(sizeof(Node));
    q->data=e;
    q->next=NULL;
    tail->next=q;
    return q;
}

Node* reverseNodeList(Node *L){
    Node *first=NULL;
    Node *second=L->next;
    Node *third;
    while(second!=NULL){
        third=second->next;
        second->next=first;
        first=second;
        second=third;
    }
    Node *hd=initList();
    hd->next=first;

    return hd;
}

void listNode(Node *L){
    Node *p=L->next;
    while(p!=NULL){
        printf("%d\n",p->data);
        p=p->next;
    }
    printf("\n");
}

int main(int agrc,char const *argv[]){
    Node *list=initList();
    listNode(list);
    Node *tail=insertTail(list,1);
    listNode(list);
    tail=insertTail(tail,2);
    listNode(list);
    tail=insertTail(tail,3);
    tail=insertTail(tail,4);
    tail=insertTail(tail,5);
    listNode(list);
    Node* hd=reverseNodeList(list);
    listNode(hd);
    return 0;
}