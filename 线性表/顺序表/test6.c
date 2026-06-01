#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int ElemType;

typedef struct{
    int length;
    int data[MAXSIZE];
}SeqList;

void InitList(SeqList* L){
    L->length=0;
}

int appendElem(SeqList* L,int e){
    if (L->length>=MAXSIZE){
        printf("The SeqLsit now is full\n");
        return 0;
    }
    L->data[L->length]=e;
    L->length++;
    return 1;
}

void listElem(SeqList* L){
    for (int i=0;i<L->length;i++){
        printf("%d\n",L->data[i]);
    }
    printf("\n");
}

int insertElem(SeqList* L,int pos,ElemType e){
    if (L->length>=MAXSIZE){
        printf("The list is full\n");
        return 0;}
    if (pos<0 || pos>L->length-1){
        printf("Pos is Incorrect\n");
        return 0;
    }
    for (int i=L->length-1;i>=pos-1;i--){
        L->data[i+1]=L->data[i];
    }
    L->data[pos-1]=e;
    L->length++;
    return 1;
}

int deleteElem(SeqList *L,int pos,ElemType *e){
    if (pos<0 || pos>L->length-1){
        printf("The pos is incorrect\n");
        return 0;
    }
    *e=L->data[pos-1];
    for (int i=pos;i<=L->length-1;i++){
        L->data[i-1]=L->data[i];
    }
    L->length--;
    return 1;
}

int findElem(SeqList *L,ElemType e){
    if (L->length==0){
        printf("List is empty\n");
        return 0;
    }
    for (int i=0;i<L->length;i++){
        if (L->data[i]==e){
            return i+1;
        }
    }
    return 0;
}

int main(int argc, char const *argv[]){
    SeqList list;
    InitList(&list);
    for (int i=0;i<=9;i++){
        appendElem(&list,i);
    }
    insertElem(&list,5,99);
    listElem(&list);
    int find=findElem(&list,99);
    printf("The elem we find is pos %d\n",find);
    return 0;
}
