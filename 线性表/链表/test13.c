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

Node* get_tail(Node *L){
    Node *p=L;
    while(p->next!=NULL){
        p=p->next;
    }
    return p;
}

Node* insertTail(Node *tail,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->next=NULL;
    tail->next=p;
    return p;
}

int find_midNode(Node *L){
    Node *fast=L;
    Node *slow=L;
    while(fast!=NULL){
        if (fast->next==NULL){
            return slow->data;
        }
        else{
            if (fast->next->next==NULL){
                return slow->next->data;
            }
        }
        fast=fast->next->next;
        slow=slow->next;
    }
}

void listNode(Node *L){
    Node *p=L;
    while(p->next!=NULL){
        printf("%d\n",p->next->data);
        p=p->next;
    }
}

int main(int agrc,char const *argv[]){
    Node *list1=initList();
    Node *tail1=insertTail(list1,10);
    tail1=insertTail(tail1,20);
    tail1=insertTail(tail1,30);
    tail1=insertTail(tail1,40);
    tail1=insertTail(tail1,50);
    tail1=insertTail(tail1,60);
    tail1=insertTail(tail1,70);
    tail1=insertTail(tail1,80);
    listNode(list1);
    int a=find_midNode(list1);
    Node *list2=initList();
    Node *tail2=insertTail(list2,10);
    tail2=insertTail(tail2,20);
    tail2=insertTail(tail2,30);
    tail2=insertTail(tail2,40);
    tail2=insertTail(tail2,50);
    tail2=insertTail(tail2,60);
    tail2=insertTail(tail2,70);
    listNode(list2);
    int b=find_midNode(list2);
    printf("a and b %d,%d",a,b);
    return 0;
}