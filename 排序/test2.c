//插入排序
//这玩意儿和打扑克类似，你每次抓一张新的牌进来，总是要从小到大去插进去
//比如你手里面现在是8，10有，然后抓了一张9，那你就会插在他们中间
//把一个数组拆成一个有序数组和无序数组，有序数组在左边，无序数组在右边
//逻辑上是这么拆分，但是事实上我们还是在用这个数组
#include<stdio.h>
#include<stdlib.h>

void swap(int *data,int m,int n){
    int temp=data[m];
    data[m]=data[n];
    data[n]=temp;
}


void insertRank(int *data,int len){
    for (int i=1;i<len;i++){
        //提取一个arr[i+1]出来
        for (int j=i;j>0;j--){
            if (data[j]<data[j-1]){
                swap(data,j-1,j);
            }
        }
    }
}

int main(int agrc,char const *argv[]){
    int data[]={47,35,60,95,77,15,28};
    //计算数组中元素的个数
    int len=sizeof(data)/sizeof(data[0]);
    insertRank(data,len);
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    return 0;
}