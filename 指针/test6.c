#include<stdio.h>
int main(int argc,char *argv[]){
    int a[]={12,15,35,34,38};
    int *p;
    p=a;
    for (int i=0;i<sizeof(a)/sizeof(a[0]);i++)
    {
        printf("The elements of array a are as follows:%d\n",a[i]);
    }
    for (int i=0;i<sizeof(a)/sizeof(a[0]);i++)
    {
        printf("The elements of array a are as follows:%d\n",*(p+i));
    }
    return 0;
}