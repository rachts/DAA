#include <stdio.h>
#define MAX 10

float p[MAX], w[MAX], r[MAX], x[MAX];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm Knapsack(m, n)
// Given a knapsack capacity 'm', the number of items 'n', and global arrays 
// p[] (profits) and w[] (weights) pre-sorted in descending order of their 
// profit-to-weight ratios r[i] = p[i]/w[i].
// This algorithm determines the fractions x[] of items to maximize total profit.
{
    for i = 0 to n-1 do {
        x[i] = 0.0;
    }
    
    u = m; // u represents remaining capacity
    mp = 0.0; // mp represents maximum accumulated profit
    
    for i = 0 to n-1 do {
        if (w[i] > u) then break;
        
        x[i] = 1.0;
        u = u - w[i];
        mp = mp + p[i] * x[i];
    }
    
    if (i < n) then {
        x[i] = u / w[i];
        mp = mp + p[i] * x[i];
    }
    
    return mp;
}

Algorithm bubble_sort(n)
// Sorts the global arrays r[], p[], and w[] simultaneously in descending order 
// based on the profit-to-weight ratio values stored in r[].
{
    for i = 0 to n-2 do {
        for j = 0 to n-i-2 do {
            if (r[j] < r[j+1]) then {
                // Swap ratios
                t1 = r[j]; r[j] = r[j+1]; r[j+1] = t1;
                // Swap corresponding profits
                t2 = p[j]; p[j] = p[j+1]; p[j+1] = t2;
                // Swap corresponding weights
                t3 = w[j]; w[j] = w[j+1]; w[j+1] = t3;
            }
        }
    }
}
*/

float knapsack(float m, int n)
{
    int i;
    float u, mp = 0;

    for (i = 0; i < n; i++)
        x[i] = 0.0;

    u = m;

    for (i = 0; i < n; i++)
    {
        if (w[i] > u)
            break;
        x[i] = 1.0;
        u = u - w[i];
        mp = mp + p[i] * x[i];
    }

    if (i < n)
    {
        x[i] = u / w[i];
        mp = mp + p[i] * x[i];
    }

    return mp;
}

void bubble_sort(int n)
{
    int i, j;
    float t1, t2, t3;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (r[j] < r[j + 1])
            {
                t1 = r[j];
                r[j] = r[j + 1];
                r[j + 1] = t1;

                t2 = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t2;

                t3 = w[j];
                w[j] = w[j + 1];
                w[j + 1] = t3;
            }
        }
    }
}

int main()
{
    int n, i;
    float m, t;

    printf("Enter the no. of items: ");
    scanf("%d", &n);

    printf("\nEnter the capacity: ");
    scanf("%f", &m);

    printf("\nEnter the weights: ");
    for (i = 0; i < n; i++)
        scanf("%f", &w[i]);

    printf("\nEnter the profits: ");
    for (i = 0; i < n; i++)
        scanf("%f", &p[i]);

    for (i = 0; i < n; i++)
        r[i] = p[i] / w[i];

    bubble_sort(n);

    t = knapsack(m, n);

    printf("\nMax profit is: %f", t);
    printf("\nSolution:");

    for (i = 0; i < n; i++)
        printf("\nProfit: %f Weight: %f Solution: %f", p[i], w[i], x[i]);

    printf("\n");
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to solve the Fractional Knapsack problem for 
n items. The program processes the items using three consecutive computing phases:

1. Ratio Calculation Phase:
   The program runs a simple linear loop of size n to calculate the profit-to-weight 
   ratio (r[i] = p[i] / w[i]) for each item. 
   Time requirement = c1 * n = O(n)

2. Sorting Phase (Using Bubble Sort):
   To execute a Greedy strategy, the items must be arranged in descending order 
   of their profit densities (r[]). Bubble sort uses a nested loop system:
   - The outer loop runs (n - 1) times.
   - For each outer loop iteration i, the inner loop executes (n - i - 1) times.
   The total number of comparisons and potential swaps can be formulated as:
   Total Steps = (n - 1) + (n - 2) + (n - 3) + ... + 1 = [n * (n - 1)] / 2
   Time requirement = O(n^2)

3. Greedy Selection Phase (Knapsack Function):
   The knapsack() algorithm sets up the initial solution fractions array in O(n) 
   time. It then iterates sequentially through the pre-sorted items using a single 
   loop. In the worst-case scenario (where all items fit completely, or the fraction 
   occurs at the final item), the loop executes up to n times.
   Time requirement = c2 * n = O(n)

Total Time Complexity Evaluation:
By summing the performance parameters of each individual block:
T(n) = [Ratio Calculation Time] + [Sorting Time] + [Greedy Selection Time]
T(n) = O(n) + O(n^2) + O(n)

According to asymptotic analysis rules, lower-order terms are ignored, and the 
highest-growth dominant factor dictates the total time function:
T(n) = O(n^2)

Conclusion:
Because this implementation utilizes a nested-loop Bubble Sort mechanism, the 
overall worst-case time complexity of this program is O(n^2).

[Note: If an optimal sorting method like Merge Sort or Quick Sort were substituted, 
the sorting phase would drop to O(n log2 n), enabling the overall algorithm 
complexity to run in O(n log2 n) time.]
================================================================================
*/