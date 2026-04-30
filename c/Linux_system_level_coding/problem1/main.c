#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int insertion_sort(int *arr,int n){

    for(uint8_t i = 1;i < n-1;i++)
    {
        int j = i-1;
        int key = arr[i];
        while(j >= 0 && arr[j] >= key)
        {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
    return 0;
}

void swap(int *a,int *b)
{

}

void heapify(int *arr,int heap_size,int root_index)
{

}

void heap_sort(int *arr,int n)
{
   if(n <= 1)
        return;
    for(int i = n/2 - 1; i > 0 ; i--)
    {
        heapify(arr, n, i);
    }
}

void shell_sort(int *arr,int n)
{
    if(n<=1)
        return;
    for(int gap = n/2;gap > 0;gap /=2)
    {
        for(int i = gap;i < n;i++)
        {
            int temp = arr[i];
            int j = i;
            while(j >= gap && arr[j - gap] > temp){
                arr[j] = arr[j - gap];
                j -=gap;
            }
            
            arr[j] = temp;
        }
    }
}


int main() {
    int arr[] = {12,4,5,6,7,9,90};
    insertion_sort(arr, sizeof(arr)/sizeof(arr[0]));
    printf("The result of the insertion sort is \r\n");
    for(int i = 0;i < sizeof(arr)/sizeof(arr[0]);i++)
        printf("%d ",arr[i]);
    printf("\r\n");

    shell_sort(arr, sizeof(arr)/sizeof(arr[0]));
    printf("The result of the shell sort is \r\n");
    for(int i = 0;i < sizeof(arr)/sizeof(arr[0]);i++)
        printf("%d ",arr[i]);
    printf("\r\n");
    return 0;
}
