#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int ElemType;

typedef struct{
    int length;
    ElemType *data;
}SeqList;

SeqList* InitList(){
    SeqList *L=(SeqList*)malloc(sizeof(SeqList));
    L->data=(ElemType*)malloc(sizeof(ElemType)*MAXSIZE);
    L->length=0;
    return L;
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
    SeqList *list=InitList();
    for (int i=0;i<=9;i++){
        appendElem(list,i);
    }
    insertElem(list,5,99);
    int delData;
    deleteElem(list,10,&delData);
    printf("The deldata is %d\n",delData);
    listElem(list);
    printf("Success,the length is %d\n",list->length);
    printf("Bytes: %zu\n",sizeof(ElemType)*(list->length+1));
    int find=findElem(list,99);
    printf("The elem we find is pos %d\n",find);
    return 0;
}
