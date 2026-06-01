#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
typedef int ElemType;

typedef struct{
    int length;
    ElemType data[MAXSIZE];
}SeqList;

void InitList(SeqList* L){
    L->length=0;
}

int appendElem(SeqList*L, ElemType e){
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

int main(int argc, char const *argv[]){
    SeqList list;
    InitList(&list);
    for (int i=0;i<MAXSIZE-1;i++){
        int j=2*i;
        appendElem(&list,j);
    }
    listElem(&list);
    return 0;
}