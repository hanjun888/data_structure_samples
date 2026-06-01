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

Node *get_tail(Node *L){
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

int isClycle(Node *L){
    Node *fast=L;
    Node *slow=L;
    while(fast!=NULL && fast->next!=NULL){
        fast=fast->next->next;
        slow=slow->next;
        if (fast==slow){
            int x=1;
            slow=slow->next;
            while(slow!=fast){
                slow=slow->next;
                x++;
            }
            return x;
        }
    }
    return 0;
}

Node* find_cycle_entrance(Node *L){
    int x=isClycle(L);
    if (x==0){
        printf("don't have cycle\n");
    }
    else{
        Node *fast=L;
        Node *slow=L;
        for (int i=0;i<x;i++){
            fast=fast->next;
        }
        while(fast!=slow){
            fast=fast->next;
            slow=slow->next;
        }
        return slow;
    }
}

int main(int argc,char const *argv[])
{
    Node* list=initList();
    Node *tail=insertTail(list,1);
    tail=insertTail(tail,2);
    tail=insertTail(tail,3);
    Node *three=tail;
    tail=insertTail(tail,4);
    tail=insertTail(tail,5);
    tail=insertTail(tail,6);
    tail=insertTail(tail,7);
    tail=insertTail(tail,8);
    tail->next=three;
    int x=isClycle(list);
    
    Node *entrance=find_cycle_entrance(list);
    printf("%d\n",entrance->data);
    return 0;
}