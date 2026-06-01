#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
typedef int ElemType;

typedef struct {
    int length;
    ElemType data[MAXSIZE];
}SeqList;

void initList(SeqList *L){
    L->length=0;
}

int main(int argc, char const *argv[]){
    SeqList list;
    initList(&list);
    printf("The SeqList's length now is %d\n",list.length);
    printf("%zu bites\n",sizeof(list.data));
    return 0;
}

