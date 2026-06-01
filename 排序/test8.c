//快速排序
#include<stdio.h>

int partition(int *data,int low,int high){
    //选择最左侧的元素等于基准值
    int pivot=data[low];
    //当low和high没有相遇时，继续循环
    while(low<high){
        //从右向左寻找第一个比pivot小的数
        while(low<high && data[high]>=pivot){
            high--;
        }
        //将较小值填入左侧坑中
        data[low]=data[high];
        //从左向右寻找第一个比pivot大的数
        while(low<high && data[low]<=pivot){
            low++;
        }
        data[high]=data[low];
    }
    data[low]=pivot;
    return low;
}

void quickSort(int *data,int low,int high){
    int pivot;
    if (low<high){
        //对当前区间进行划分，并且获得pivot的位置
        pivot=partition(data,low,high);
        //对pivot左侧子数组进行快速排序
        quickSort(data,low,pivot-1);
        //对pivot右侧子数组进行快速排序
        quickSort(data,pivot+1,high);
    }
}

int main(int agrc,char const *argv[]){
    int data[]={47,35,60,95,77,15,28,52,80};
    int len=sizeof(data)/sizeof(data[0]);
    quickSort(data,0,len-1);

    //输出排序结果
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    
    return 0;
}
