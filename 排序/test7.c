//归并排序
//分
//治
//合
#include<stdio.h>

void merge(int *data,int left,int mid,int right){
    int temp[100];//寄存数据
    int i=left;//数组左半部分的起始下标
    int j=mid+1;//数组的右半部分的起始下标
    int k=0;//temp数组的下标
    //下面的步骤其实很简单，因为左半部分和右半部分排好序了，所以只需要一直挑最小的出去，最后剩的一定是比前面
    //挑出去的都大的，而且最后剩下的也是排好序的，直接塞到temp里面顺序就是对的
    while(i<=mid && j<=right){
        if (data[i]<data[j]){
            temp[k++]=data[i++];//先把较小的寄存，然后下标都要+1
        }
        else{
            temp[k++]=data[j++];
        }
    }
    //左边有剩下的就把左边的放到temp里面
    while(i<=mid){
        temp[k++]=data[i++];
    }
    //右边有剩下的就把右边的放在temp里面
    while(j<=mid){
        temp[k++]=data[j++];
    }
    //把temp里面的排好序的值重新赋值给原来的数组
    for (int t=0;t<k;t++){
        data[left+t]=temp[t];
    }
}

void mergeSort(int *data,int left,int right){
    //只有数组的元素大于1个我们才做排序
    if (left<right){
        int mid=(left+right)/2;
        //左半排序
        mergeSort(data,left,mid);
        //右半排序
        mergeSort(data,mid+1,right);
        //排好序之后合并一下再排个序
        merge(data,left,mid,right);
    }
}

int main(int agrc,char const *argv[]){
    int data[]={47,35,60,95,77,15,28,52,80};
    int len=sizeof(data)/sizeof(data[0]);
    mergeSort(data,0,len-1);

    //输出排序结果
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    
    return 0;
}
