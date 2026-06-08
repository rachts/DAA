#include <stdio.h>
#define MAX 100
int arr[MAX];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm MergeSort(low, high)
// Given an array arr[] bounded by initial index 'low' and final index 'high'.
// This algorithm sorts the elements in ascending order using Divide and Conquer.
{
    if (low < high) then {
        mid = (low + high) / 2;
        MergeSort(low, mid);
        MergeSort(mid + 1, high);
        Merge(low, mid, high);
    }
}

Algorithm Merge(low, mid, high)
// Merges two sorted subarrays arr[low...mid] and arr[mid+1...high] into a single 
// sorted sequence using an auxiliary array b[].
{
    i = low; j = mid + 1; k = low;
    
    while (i <= mid and j <= high) do {
        if (arr[i] < arr[j]) then {
            b[k] = arr[i];
            i = i + 1;
        }
        else {
            b[k] = arr[j];
            j = j + 1;
        }
        k = k + 1;
    }
    
    while (i <= mid) do {
        b[k] = arr[i];
        i = i + 1;
        k = k + 1;
    }
    
    while (j <= high) do {
        b[k] = arr[j];
        j = j + 1;
        k = k + 1;
    }
    
    for i = low to high do {
        arr[i] = b[i];
    }
}
*/

void merge(int low, int mid, int high) {
    int i = low, j = mid + 1, k = low;
    int b[MAX];
    
    while (i <= mid && j <= high) {
        if (arr[i] < arr[j]) {
            b[k++] = arr[i++];
        } else {
            b[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        b[k++] = arr[i++];
    }
    while (j <= high) {
        b[k++] = arr[j++];
    }
    for (i = low; i <= high; i++) {
        arr[i] = b[i];
    }
}

void merge_sort(int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        merge_sort(low, mid);
        merge_sort(mid + 1, high);
        merge(low, mid, high);
    }
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    merge_sort(0, n - 1);

    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the time requirement to sort a total of n elements using Merge Sort.

The algorithm breaks down the sorting process into two distinct functional phases:
1. Division phase: The array of size n is split into 2 halves, each of size (n/2). 
   The total time required to sort these two independent halves recursively is 
   2 * T(n/2).
2. Merging phase: The merge() procedure combines the two sorted sub-arrays back 
   into a unified collection. This requires sequential comparison operations 
   proportional to the total number of elements involved, which takes linear time, 
   represented as c * n (where c is a constant).

The complete recurrence relation for Merge Sort is expressed as follows:

       |  c               n = 1
T(n) = |
       |  2 * T(n/2) + cn  n > 1

Solving the recurrence relation using the Substitution Method:
T(n) = 2 * T(n/2) + cn

Substitute T(n/2) = 2 * T(n/4) + c * (n/2):
T(n) = 2 * [2 * T(n/4) + cn/2] + cn
T(n) = 4 * T(n/4) + cn + cn   => T(n) = 2^2 * T(n/2^2) + 2cn

Substitute T(n/4) = 2 * T(n/8) + c * (n/4):
T(n) = 4 * [2 * T(n/8) + cn/4] + 2cn
T(n) = 8 * T(n/8) + cn + 2cn  => T(n) = 2^3 * T(n/2^3) + 3cn
.
.
.
Following the mathematical pattern after k execution steps:
T(n) = 2^k * T(n/2^k) + k * cn

The breaking down process will terminate cleanly when the problem size reaches 1:
n/2^k = 1  =>  n = 2^k

Taking log base 2 on both sides:
k = log2(n)

Substitute the values of 2^k and k back into the general relation equation:
T(n) = n * T(1) + log2(n) * cn
T(n) = n * c + cn * log2(n)
T(n) = cn * (1 + log2(n))

Dropping the lower-order terms and constant multipliers to express in Big-O notation:
T(n) = O(n * log2(n))

Hence, the runtime complexity of Merge Sort in all cases is O(n log2 n).
================================================================================
*/