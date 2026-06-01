//堆排序
//这里的堆排序不是栈内存和堆内存那种，也不是栈和队列
//堆排序算法主要包括三个步骤
//1.初始化一个堆（比如最大堆），最大堆的意思是首先满足一个完全二叉树，其次要满足父亲节点必须比孩子节点的关键字大
//2.把堆的根节点的关键字放在顺序存储的数组的尾部，这里的数组就是按照孩子的下标是2i和2i+1来创建的，arr[0]放一个-1起到占位作用
//3.更新堆，让每一个父节点的关键字都大于孩子节点
//第2步和第3步循环
//直到arr[1]也被填充
#include<stdio.h>
#include<stdlib.h>

//swap函数，用于交换根节点和树的最后一个节点
void swap(int *data,int m,int n){
    int temp;
    temp=data[m];
    data[m]=data[n];
    data[n]=temp;
}

//调整函数
void adjust(int *data,int root,int len){
    int temp=data[root];//把当前的根节点提取出来，保存一下
    int child;
    child=2*root;//child就是左孩子的下标
    //child<len保证往下调整顺序的时候那个数组的下标序号不会越界
    while(child<=len){
        //标记关键字更大的那个孩子
        if (child <len && data[child]<data[child+1]){
            child++;
        }
        //如果这一层的值和根节点相比，根节点大一些，那么根节点就放在他们的父节点上，while退出循环，后面的child/2就是标记为父节点的
        if (data[child]<temp){
            break;
        }
        data[child/2]=data[child];
        child=child*2;
    }
    //把最初的root放在这里来
    data[child/2]=temp;
}

//堆排序主函数
void heapSort(int *data,int len){
    //1.建堆过程：从最后一个非叶子节点开始向上调整
    //因为在adjust函数中当temp大于那一层的较大的child时，就跳出while循环了，所以要保证下面的是有序的，如果下面的无序，还要继续调整下面的，那很麻烦
    //这里相当于是对堆进行初始化，方便找到最大值，因为建好堆之后最大值就是根节点
    for (int i=len/2;i>0;i--){
        adjust(data,i,len);
    }
    //2.排序过程
    for (int i=len;i>1;i--){
        swap(data,1,i);//将当前的最大值移动到末尾
        adjust(data,1,i-1);//对剩余的部分进行重建
    }
}

int main(int argc,char const *argv[]){
    //那个-1是占位置用的，为了让i的儿子是2i和2i+1
    int data[]={-1,47,35,60,95,77,15,28};
    int len=sizeof(data)/sizeof(data[0]);
    //调用堆排序算法，那个len要-1，因为有一个-1作为占位符
    heapSort(data,len-1);
    //输出排序结果
    for (int i=1;i<len;i++){
        printf("%d ",data[i]);
    }
    return 0;
}