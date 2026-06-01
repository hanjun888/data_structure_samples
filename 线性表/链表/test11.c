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

Node* insertTail(Node* tail,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->next=NULL;
    tail->next=p;
    return p;
}

void removeNode(Node *L,int n){
    int *arr=(int*)malloc(sizeof(int)*(n+1));
    for (int i=0;i<=n;i++){
        *(arr+i)=0;
    }
   
    Node *p=L;
    while(p->next!=NULL){
        if (*(arr+(abs(p->next->data)))==0){
            *(arr+(abs(p->next->data)))=1;
            p=p->next;
        }
        else{
            Node *q=p->next;
            p->next=q->next;
            free(q);
        }
    }
}

void listNode(Node *L){
    Node *p=L;
    while(p->next!=NULL){
        printf("%d\n",p->next->data);
        p=p->next;
    }
}

int main(){
    Node *list=initList();
    Node *tail=insertTail(list,15);
    tail=insertTail(tail,25);
    tail=insertTail(tail,35);
    tail=insertTail(tail,15);
    tail=insertTail(tail,40);
    tail=insertTail(tail,-40);
    listNode(list);
    removeNode(list,40);
    printf("dddddddddddd\n");
    listNode(list);
    return 0;
}