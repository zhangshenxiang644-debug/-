//冒泡排序法
#include<stdio.h>
void bubblesort(int data[],int n){
int found=0;                         //优化，如果小循环内部没有发生交换，说明已经有顺序，整体排序结束
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-1;j++){
            if(data[j]>data[j+1]){
                int temp=data[j];
                data[j]=data[j+1];
                data[j+1]=temp;
                found=1;
            }
        }
    if(!found)
    break;
    }
}
int main(){
    int data[]={9,8,7,6,5,4,3,2,1};
    bubblesort(data,9);
    for(int i=0;i<9;i++){
    printf("%d ",data[i]);
}
return 0;
}
//选择排序
//每轮从未排序区间找到最小值，放到最前面
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}
//自己写一遍
void selectionsort(int arr[],int n){
    for(int i=0;i<n-1;i++){
        int minindex=i;
        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[minindex]){
                minindex=j;
            }
        }
            if(minindex!=i){
                int temp=arr[i];
                arr[i]=arr[minindex];
                arr[minindex]=temp;
            }
        
    }
}
//插入排序
//从第二个数开始，把这个数插入到前面的有序区间合适的位置
//自己错误的示范(忽略了一个问题，无论怎么改变位置，这个i指的都是未被修改前的原始数组)
void insertsort(int arr[],int n){
    for(int i=1;i<n;i++){
      for(int j=0;j<i;j++){
       if(arr[i]<arr[j]){
        int temp=arr[i];
        arr[i]=arr[j];
        arr[j]=temp;
       }
      }
    }
}
//正确写法
//核心是区分已排序区列与未排序区列
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
//重新正确手写一遍
void insertionsort(int arr[],int n){
    for(int i=1;i<n;i++){
       int key=arr[i];            //保存着待插入的元素
       int j=i-1;
       while(j>=0 && arr[j]> key){//这里的key不能让arr[j+1]代替(这里while的作用是在已排列中从后往前找到比key大的元素)
        arr[j+1]=arr[j];
        j--;
       }
       arr[j+1]=key;
    }
}
//快速排序
//选一个“基准值”，把小于它的放左边，大于它的放右边，然后递归处理左右两边
#include <stdio.h>

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];  // 选择最后一个元素作为基准
        int i = low - 1;        // i 是小于基准的元素的最后一个索引

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }

        swap(&arr[i + 1], &arr[high]);  // 将基准元素放到正确的位置
        int pi = i + 1;  // 基准元素的索引

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    quickSort(arr, 0, n - 1);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
}
