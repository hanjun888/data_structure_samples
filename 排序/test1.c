//冒泡排序
#include<stdio.h>
//交换数组中下标为m和下标为n的两个元素的值
void swap(int *data,int m,int n){
    int temp=data[m];
    data[m]=data[n];
    data[n]=temp;
}

//实现冒泡排序，将数组data中的元素按照升序排序

void bubbleSort(int *data,int len){
    for (int i=0;i<len;i++){
        //外层循环控制“趟数”，共需要len次比较，每次比较完一轮之后，
        //总能找到一个最大的数字往右边排，那么下一轮可以少看一个数字的大小，
        //所以写len-i-1
        for (int j=0;j<len-i-1;j++){
            //内层循环，每次都看相邻的两个元素，如果后面的比前面的小就交换
            if (data[j]>data[j+1]){
                //swap在前一个函数里面封装好了，直接用即可
                swap(data,j,j+1);
            }
        }
    }
}

int main(int argc,char const *argv[]){
    int data[]={47,35,60,95,77,15,28};
    //计算数组中元素的个数
    int len=sizeof(data)/sizeof(data[0]);

    //调用冒泡排序函数进行排序
    bubbleSort(data,len);
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    return 0;
}