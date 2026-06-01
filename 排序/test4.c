//简单选择排序

#include<stdio.h>
#include<stdlib.h>

void swap(int *data,int m,int n){
    int temp=data[m];
    data[m]=data[n];
    data[n]=temp;
}

// Simple Selection Sort function
void selectSort(int* data, int len)
{
    int min;
    // Outer loop: controls the starting position of each round
    for (int i = 0; i < len; i++)
    {
        // Assume the current position i is the minimum value
        min = i;
        // Inner loop: find the position of the minimum value starting from i
        for (int j = i; j < len; j++)
        {
            // If a smaller element is found, update the position of the minimum value
            if (data[min] > data[j])
            {
                min = j;
            }
        }
        // If the found minimum is not at the current position, swap them
        if (i != min)
        {
            swap(data, i, min);
        }
    }
}

int main(int argc, char const *argv[])
{
    int data[] = {47, 35, 60, 95, 77, 15, 28};
    int len = sizeof(data) / sizeof(data[0]);

    
    selectSort(data, len);

    // Output the sorted result
    for(int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    return 0;
}