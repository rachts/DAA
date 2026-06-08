#include <stdio.h>

#define MAX_SIZE 100
int arr[MAX_SIZE];
int max, min;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm MaxMin(i, j)
// Given a global array arr[] bounded by initial index 'i' and final index 'j'.
// This algorithm determines the global maximum and minimum elements using the 
// Divide and Conquer strategy.
{
    if (i == j) then {
        max = arr[i];
        min = arr[i];
    }
    else if (i == j - 1) then {
        if (arr[i] < arr[j]) then {
            max = arr[j];
            min = arr[i];
        }
        else {
            max = arr[i];
            min = arr[j];
        }
    }
    else {
        mid = (i + j) / 2;
        
        MaxMin(i, mid);
        max1 = max;
        min1 = min;
        
        MaxMin(mid + 1, j);
        
        if (max < max1) then max = max1;
        if (min > min1) then min = min1;
    }
}
*/

void MaxMin(int i, int j) {
    int mid, max1, min1;

    if (i == j) {
        max = min = arr[i];
    }
    else if (i == j - 1) {
        if (arr[i] < arr[j]) {
            max = arr[j];
            min = arr[i];
        } else {
            max = arr[i];
            min = arr[j];
        }
    }
    else {
        mid = (i + j) / 2;

        MaxMin(i, mid);
        max1 = max;
        min1 = min;

        MaxMin(mid + 1, j);

        if (max < max1)
            max = max1;
        if (min > min1)
            min = min1;
    }
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    MaxMin(0, n - 1);

    printf("Maximum = %d\n", max);
    printf("Minimum = %d\n", min);

    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the time requirement to find the maximum and minimum elements among 
n elements using the Divide and Conquer strategy.

The algorithm handles problem reduction in three structural phases:
1. Base Case 1 (n = 1): When there is only 1 element (i == j), 0 comparisons are 
   performed.
2. Base Case 2 (n = 2): When there are 2 elements (i == j - 1), exactly 1 element 
   comparison is executed.
3. Recursive Case (n > 2): The collection of size n is divided into 2 equal halves, 
   each of size (n/2). Both halves are evaluated recursively, requiring 2 * T(n/2) 
   time. Afterwards, 2 additional comparisons are made to merge the sub-results.

The mathematical recurrence relation is expressed as follows:

       |  0               n = 1
T(n) = |  1               n = 2
       |  2 * T(n/2) + 2  n > 2

Assuming n is a power of 2 (n = 2^k) and solving via the Substitution Method:
T(n) = 2 * T(n/2) + 2

Substitute T(n/2) = 2 * T(n/4) + 2:
T(n) = 2 * [2 * T(n/4) + 2] + 2
T(n) = 4 * T(n/4) + 4 + 2     => T(n) = 2^2 * T(n/2^2) + 2^2 + 2^1

Substitute T(n/4) = 2 * T(n/8) + 2:
T(n) = 4 * [2 * T(n/8) + 2] + 6
T(n) = 8 * T(n/8) + 8 + 6     => T(n) = 2^3 * T(n/2^3) + 2^3 + 2^2 + 2^1
.
.
.
Following this continuous pattern after (k - 1) execution steps:
T(n) = 2^(k-1) * T(n / 2^(k-1)) + [2^(k-1) + 2^(k-2) + ... + 2^2 + 2^1]

We know that when the array size decreases to 2 elements, the base case fires:
n / 2^(k-1) = 2   =>  n = 2^k  =>  2^(k-1) = n/2

Substitute T(2) = 1 and simplify the geometric progression inside the bracket:
Sum of GP [2^1 + 2^2 + ... + 2^(k-1)] = 2 * (2^(k-1) - 1) / (2 - 1) 
                                      = 2^k - 2 
                                      = n - 2

Substitute these values back into the general relationship expression:
T(n) = (n/2) * T(2) + (n - 2)
T(n) = (n/2) * 1 + n - 2
T(n) = (3n / 2) - 2

Dropping lower-order terms and fractional constant multipliers for Big-O notation:
T(n) = O(n)

Hence, the time complexity of the Divide and Conquer MaxMin algorithm is O(n), 
performing exactly (3n/2 - 2) comparisons, which is highly efficient compared to 
doing 2n comparisons sequentially.
================================================================================
*/