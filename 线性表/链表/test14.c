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

Node* find_midNode(Node *L){
    Node *fast=L;
    Node *slow=L;
    while(fast!=NULL){
        if (fast->next==NULL){
            return slow;
        }
        else{
            if (fast->next->next==NULL){
                return slow->next;
            }
        }
        fast=fast->next->next;
        slow=slow->next;
    }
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
    Node *p=L;
    while(p->next!=NULL){
        printf(" %d",p->next->data);
        p=p->next;
    }
    printf("\n");
}

Node* cross_blending(Node *L){
    //找到起始节点和中点之后的那个节点
    Node *list1=L;
    Node *x=find_midNode(L);
    Node *y=x->next;
    x->next=NULL;
    //找到后半段链表反转之后的头节点
    Node *z=initList();
    z->next=y;
    Node *list2=reverseNodeList(z);
    Node *p=list1->next;
    Node *q=list2->next;
    
    Node *m=p->next;
    Node *n=q->next;
    
    while(q!=NULL){
        p->next=q;
        q->next=m;
        p=m;
        q=n;
        if (m->next==NULL){
            p->next=q;
            return list1;
        }
        m=m->next;
        n=n->next;
    }
    return list1;
}

int main(int agrc,char const *argv[]){
    //用偶数个节点的链表进行测试
    Node *list1=initList();
    Node *tail1=insertTail(list1,10);
    tail1=insertTail(tail1,20);
    tail1=insertTail(tail1,30);
    tail1=insertTail(tail1,40);
    tail1=insertTail(tail1,50);
    tail1=insertTail(tail1,60);
    tail1=insertTail(tail1,70);
    tail1=insertTail(tail1,80);
    
    Node *list3=cross_blending(list1);
    listNode(list3);
    //用奇数个节点的链表进行测试
    Node *list2=initList();
    Node *tail2=insertTail(list2,10);
    tail2=insertTail(tail2,20);
    tail2=insertTail(tail2,30);
    tail2=insertTail(tail2,40);
    tail2=insertTail(tail2,50);
    tail2=insertTail(tail2,60);
    tail2=insertTail(tail2,70);
    
    Node *list4=cross_blending(list2);
    listNode(list4);
    return 0;
}