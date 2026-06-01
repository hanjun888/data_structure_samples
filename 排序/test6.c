//希尔排序
#include<stdio.h>
#include<stdlib.h>

void shellSort(int *data,int len){
    int temp;
    int step=len/2;
    while(step>=1){
        //对每一个分组执行插入排序
        for(int i=step;i<len;i++){
            //当前元素小于其步长距离前的元素->需要插入排序
            if(data[i]<data[i-step]){
                temp=data[i];
                int j=i-step;
                while(j>=0 && temp<data[j]){
                    //整体往右边挪，步长是step
                    data[j+step]=data[j];
                    j=j-step;
                }
                //插入到合适的位置
                data[j+step]=temp;
            }
        }
        //缩小步长，一般来说是直接/2
        step=step/2;
    }
}

int main(){
    int data[]={47,35,60,95,77,15,28,52};
    int len=sizeof(data)/sizeof(data[0]);
    shellSort(data,len);

    //输出排序结果
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    return 0;
}