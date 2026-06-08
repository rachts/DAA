#include <stdio.h>
#define MAX 50
int a[MAX];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm Quick_sort(p, r)
// Given a global array a[] bounded by initial index 'p' and final index 'r'.
// This algorithm sorts the elements in ascending order using Divide and Conquer.
{
    if (p < r) then {
        q = partition(p, r);
        Quick_sort(p, q - 1);
        Quick_sort(q + 1, r);
    }
}

Algorithm partition(p, r)
// Rearranges the subarray a[p...r] by choosing the first element a[p] as the pivot.
// Positions the pivot element at its correct sorted location 'j' and returns 'j'.
{
    x = a[p];
    i = p; 
    j = r;
    
    while (i < j) do {
        while (i <= r and a[i] <= x) do {
            i = i + 1;
        }
        while (a[j] > x) do {
            j = j - 1;
        }
        if (i < j) then {
            temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }
    
    temp = a[p];
    a[p] = a[j];
    a[j] = temp;
    
    return j;
}
*/

int partition(int p, int r) {
    int x = a[p];
    int i = p, j = r, temp;

    while (i < j) {
        while (i <= r && a[i] <= x)
            i++;
        while (a[j] > x)
            j--;

        if (i < j) {
            temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }
    temp = a[p];
    a[p] = a[j];
    a[j] = temp;

    return j;
}

void Quick_sort(int p, int r) {
    if (p < r) {
        int q = partition(p, r);
        Quick_sort(p, q - 1);
        Quick_sort(q + 1, r);
    }
}

int main() {
    int n, i;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements of the array:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    Quick_sort(0, n - 1);

    printf("The sorted array is:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");

    return 0;
}

/*
================================================================================
               TIME COMPLEXITY ANALYSIS (WORST-CASE SCENARIO)
================================================================================
Let T(n) be the time requirement to sort a total of n elements using Quick Sort.

The runtime of Quick Sort depends heavily on the partition symmetry. In the worst-
case scenario, the pivot chosen at each step happens to be either the absolute 
smallest or largest element in the current subarray (e.g., when the input array 
is already fully sorted or reverse-sorted).

As a result:
1. Division phase: The array gets split completely off-center into one subarray 
   containing 0 elements, and another containing (n - 1) elements. The recursive 
   time cost to evaluate this is T(0) + T(n - 1), where T(0) is a constant time.
2. Partition phase: The partition() loop compares the selected pivot against all 
   remaining elements in the subarray to discover its correct index, requiring 
   linear time represented as c * n (where c is a constant).

The complete recurrence relation for Quick Sort in the worst case is written as:

       |  c                n = 1
T(n) = |
       |  T(n-1) + cn      n > 1

Solving this recurrence relation using the Substitution Method:
T(n) = T(n-1) + cn

Substitute T(n-1) = T(n-2) + c * (n-1):
T(n) = [T(n-2) + c*(n-1)] + cn
T(n) = T(n-2) + cn - c + cn   => T(n) = T(n-2) + 2cn - c

Substitute T(n-2) = T(n-3) + c * (n-2):
T(n) = [T(n-3) + c*(n-2)] + 2cn - c
T(n) = T(n-3) + cn - 2c + 2cn - c => T(n) = T(n-3) + 3cn - 3c
.
.
.
Following this mathematical pattern after k execution steps:
T(n) = T(n-k) + k*c*n - [1 + 2 + 3 + ... + (k-1)] * c
T(n) = T(n-k) + k*c*n - [ (k * (k - 1)) / 2 ] * c

The splitting process hits its ultimate limit when the element count drops to 1:
n - k = 1  =>  k = n - 1

Substitute k = n - 1 back into our general relationship equation:
T(n) = T(1) + (n-1)*c*n - [ ((n-1)*(n-2)) / 2 ] * c
T(n) = c + c*n^2 - c*n - [ (n^2 - 3n + 2) / 2 ] * c
T(n) = c + c*n^2 - c*n - (c/2)*n^2 + (3c/2)*n - c
T(n) = (c/2)*n^2 + (c/2)*n

Dropping lower-order variance terms and constant multipliers for asymptotic Big-O notation:
T(n) = O(n^2)

Hence, the worst-case time complexity of Quick Sort is O(n^2).

[Note: On average, when splits are reasonably balanced, the algorithm achieves an 
efficient average-case time complexity of O(n log2 n)].
================================================================================
*/