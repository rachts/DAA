#include <stdio.h>

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm BinSrch(a, i, l, x)
// Given a sorted array a[] bounded by lower index i and upper index l.
// This algorithm searches for the key element x using the divide-and-conquer approach.
// It returns the index of x if found, or -1 otherwise.
{
    if (i > l) then return -1;
    
    mid = (i + l) / 2;
    
    if (x == a[mid]) then {
        return mid;
    }
    else if (x < a[mid]) then {
        return BinSrch(a, i, mid - 1, x);
    }
    else {
        return BinSrch(a, mid + 1, l, x);
    }
}
*/

// Recursive Binary Search Function
int BinSrch(int a[], int i, int l, int x)
{
    if (i > l)
    {
        return -1; // Element not present
    }
    
    int mid = (i + l) / 2;

    if (x == a[mid])
    {
        return mid; // Element found
    }
    else if (x < a[mid])
    {
        return BinSrch(a, i, mid - 1, x); // Search left half
    }
    else
    {
        return BinSrch(a, mid + 1, l, x); // Search right half
    }
}

int main()
{
    int n, x, result;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter elements in sorted order:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    printf("Enter element to search: ");
    scanf("%d", &x);

    result = BinSrch(a, 0, n - 1, x);

    if (result != -1)
    {
        printf("Element found at index %d and position %d\n", result, result + 1);
    }
    else
    {
        printf("Element not found\n");
    }
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) is the time requirement to search n-number of elements. In Binary Search 
the sorted array (with n-elements) is divided into 2 halves (each of which size 
n/2), among which only one half is considered for searching. So T(n/2) time is 
required for one half. Splitting of array is done on the basis of middle index 
calculation. Say, calculating middle index for each iteration take constant time c. 

Finally recurrence relation for complexity analysis of Binary Search is expressed 
as follows:

       |  c             n = 1
T(n) = |
       |  T(n/2) + c    n > 1

Solving the above recurrence relation yields:
T(n) = T(n/2) + c
T(n) = T(n/4) + c + c     => T(n) = T(n/2^2) + 2c
T(n) = T(n/8) + c + c + c => T(n) = T(n/2^3) + 3c
.
.
.
T(n) = T(n/2^k) + k * c   [After k-th steps]

Recursive substitutions will become complete if n/2^k = 1, that is:
n = 2^k  =>  k = log2(n)

Now substituting the value of k back into the relation:
T(n) = T(1) + c * log2(n)
T(n) = c + c * log2(n)
T(n) = c * (1 + log2(n)) 

Taking the highest order term and dropping constants:
T(n) = O(log2(n))

Hence, the worst-case time complexity of Binary Search is O(log2(n)).
================================================================================
*/