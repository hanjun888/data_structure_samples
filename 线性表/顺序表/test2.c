#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int ElemType;

typedef struct{
    int length;
    ElemType arr[MAXSIZE];
}SeqList;

void InitList(SeqList* L){
    L->length=0;
}

int appendElem(SeqList* L,ElemType e){
    if (L->length>=MAXSIZE){
        printf("The SeqLsit now is full\n");
        return 0;
    }
    L->arr[L->length]=e;
    L->length++;
    return 1;
}

int main(int argc, char const *argv[]){
    SeqList list;
    InitList(&list);
    appendElem(&list,5);
    printf("Now the length of SeqList list is %d\n",list.length);
    printf("list.arr[0] is %d\n",list.arr[0]);
    return 0;
}