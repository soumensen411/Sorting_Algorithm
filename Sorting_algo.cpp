#include <bits/stdc++.h>
using namespace std;
void display(int a[],int size){for(int i = 0;i<size;i++) cout<<a[i]<<" ";cout<<endl;}
void Bubble_Sort(int a[],int size){
    for(int i = 0;i<size-1;i++){
        bool swaped = false;
        for(int j = 0;j<size-i-1;j++){
            if(a[j]>a[j+1]){
                swap(a[j],a[j+1]);
                swaped = true;
            }}
        if(!swaped) break;
    }
    display(a,size);
}
void Insertion_Sort(int a[],int size){
    for(int i = 1;i<size;i++){
        int key = a[i]; int ptr = i - 1;
        while( ptr >= 0 && a[ptr]>key){
            a[ptr + 1] = a[ptr]; ptr = ptr - 1;
        }
        a[ptr + 1] = key;
    }
    display(a,size);
}
void selection_sort(int a[],int size){
    for(int i = 0;i<size - 1;i++){
        int mi = i;
        for(int j  = i+1;j<size;j++){
            if(a[j]<a[mi]){
            mi = j;
            }}
            if(mi != i){
                swap(a[i],a[mi]);
            }
        }
            display(a,size);
}
void merge(int arr[], int l, int m, int r) { 
 int n1 = m - l + 1, n2 = r - m; 
 int L[n1], R[n2]; 
 for (int i = 0; i < n1; i++) L[i] = arr[l + i]; 
 for (int i = 0; i < n2; i++) R[i] = arr[m + 1 + i]; 
 int i = 0, j = 0, k = l; 
 while (i < n1 && j < n2) 
 arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++]; 
 while (i < n1) arr[k++] = L[i++]; 
 while (j < n2) arr[k++] = R[j++]; 
} 
void mergeSort(int arr[], int l, int r) { 
 if (l < r) { 
 int m = (l + r) / 2; 
 mergeSort(arr, l, m); 
 mergeSort(arr, m + 1, r); 
 merge(arr, l, m, r); 
 }
} 
void solve() {
    int arr[5] = {4, 2, 5, 1, 3};
    display(arr,5);
    mergeSort(arr,0,4); // OUTPUT : 1 2 3 4 5
    display(arr,5); 
    selection_sort(arr,5); // OUTPUT : 1 2 3 4 5
    Bubble_Sort(arr, 5); // OUTPUT : 1 2 3 4 5 
    Insertion_Sort(arr,5); // OUTPUT : 1 2 3 4 5
    
}
int main()
{
    solve();
    return 0;
}