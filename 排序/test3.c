//折半插入排序
//和刚刚的插入排序类似，区别就是插入的时候类似于折半查找，有high,low,mid三个下标，这三个下标用来定位在已经排好序的数组中待插入元素的位置
//依旧是手搓，反正没几行
#include<stdio.h>
#include<stdlib.h>



//这里需要low,mid,high
//由于整除具有左偏性，也就是说当high=low+1之时，其实此时这个数要插入到high和low之间，但是此时(high+low)/2是等于low的，那么意味着low还要再等于high，
//然后mid，high,low都指向比插入数稍大的一个数，然后发现data[mid]大于被插入的数字了，high就-1,于是发现high比low小了，循环终止
//另外，每次终止的时候low指向的位置以及它右边的，只要是已经排好序的数组的部分，通通往右边挪
void half_insert_rank(int *data,int len){
    int low,mid,high;
    
    for (int i=1;i<len;i++){
        int temp=data[i];
        low=0;
        high=i-1;
        
        while(low<=high){
            mid=(low+high)/2;
            //如果要插入的这个数字在中位数的左边
            if (temp<=data[mid]){
                //这里-1是为了让循环有终止，-1才能让high有机会比这一次的low小
                high=mid-1;
                
            }
            //如果要插入的数字比中位数大，那么就是low=mid+1,并且mid+1需要更新一下
            else{
                low=mid+1;
                
            }
        }
        for (int j=i;j>low;j--){
            data[j]=data[j-1];
        }
        data[low]=temp;
    }
}

int main(int argc,char const *argv[]){
    int data[]={47,35,60,95,77,15,28};
    int len=sizeof(data)/sizeof(data[0]);
    half_insert_rank(data,len);
    
    for (int i=0;i<len;i++){
        printf("%d ",data[i]);
    }
    
    return 0;
}

