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

void listNode(Node *L){
    Node *p=L->next;
    while(p!=NULL){
        printf("%d\n",p->data);
        p=p->next;
    }
    printf("\n");
}

int insertNode(Node *L,int pos,ElemType e){
    Node *p=L;
    int i=0;
    while(i<=pos-2){
        p=p->next;
        i++;
        if(p==NULL){
            return 0;
        }
    }
    Node *q=(Node*)malloc(sizeof(Node));
    q->data=e;
    q->next=p->next;
    p->next=q;
    return 1;
}

Node* deleteNode(Node *L,int pos){
    Node *p=L;
    int i=0;
    while(i<=pos-2){
        p=p->next;
        i++;
        if(p->next==NULL){
            printf("The Node you want to delete is not exit\n");
        }
    }
    Node *q=p->next;
    Node *e=q;
    p->next=q->next;
    return e;
}

int listLength(Node *L){
    Node *p=L;
    int i=0;
    while(p->next!=NULL){
        p=p->next;
        i++;
    }
    return i;
}

void freeList(Node *L){
    Node *p=L->next;
    Node *q;
    while(p!=NULL){
        q=p->next;
        free(p);
        p=q;
    }
    L->next=NULL;
}

int main(int argc,char const *argv[]){
    Node *list=initList();
    insertHead(list,10);
    insertHead(list,20);
    Node *tail=get_tail(list);
    tail=insertTail(tail,30);
    tail=insertTail(tail,40);
    tail=insertTail(tail,50);
    insertNode(list,2,14);
    Node *delete_elem=deleteNode(list,3);
    printf("The elem deleted is %d\n",delete_elem->data);
    free(delete_elem);
    listNode(list);
    int len1=listLength(list);
    printf("Length of the NodeList is %d\n",len1);
    freeList(list);
    int len2=listLength(list);
    printf("Length of the NodeList is %d\n",len2);
    return 0;
}