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

int insertHead(Node* L,ElemType e){
    Node *p=(Node*)malloc(sizeof(Node));
    p->data=e;
    p->next=L->next;
    L->next=p;
    return 1;
}

void listNode(Node *L){
    Node *p=L->next;
    while(p!=NULL){
        printf("%d\n",p->data);
        p=p->next;
    }
    printf("\n");
}

//非官方实现
ElemType find_k_last_node(Node *L,int pos){
    Node *p;
    Node *q;
    p=q=L;
    for (int i=0;i<pos-1;i++){
        q=q->next;
        if (q==NULL){
            printf("The Node you find is not exit\n");
        }
    }
    printf("Move is OK\n");
    while(q!=NULL){
        p=p->next;
        q=q->next;
    }
    return p->data;
    printf("print is OK\n");
}

//官方实现
ElemType findNodeFS(Node *L,int k){
    Node *fast=L->next;
    Node *slow=L->next;
    for (int i=0;i<k;i++){
    fast=fast->next;
    }
    while(fast!=NULL){
        fast=fast->next;
        slow=slow->next;
    }
    printf("The %d last Node data is %d\n",k,slow->data);
    return 1;
}

int main(int argc,char const *argv[]){
    Node *list=initList();
    insertHead(list,50);
    insertHead(list,45);
    insertHead(list,40);
    insertHead(list,35);
    insertHead(list,30);
    insertHead(list,25);
    insertHead(list,20);
    insertHead(list,15);
    listNode(list);
    ElemType x=find_k_last_node(list,5);
    findNodeFS(list,5);
    printf("The Node data you find is %d\n",x);
    return 0;
}