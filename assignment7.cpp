#include <stdio.h>
#define INF 99999

int m[20][20], s[20][20];
int p[20];
int n;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm mco()
// Computes the minimum cost of multiplying a chain of n matrices.
// The dimensions of the matrices are given in a global array p[], where the 
// dimension of matrix Ai is p[i-1] x p[i].
{
    // Base case: cost of multiplying one matrix is zero
    for i = 1 to n do {
        m[i][i] = 0;
    }
    
    // l represents the chain length being evaluated (from 2 to n)
    for l = 2 to n do {
        for i = 1 to n - l + 1 do {
            j = i + l - 1;
            m[i][j] = INF; // Initialize to infinity
            
            // Try all possible split points k between i and j-1
            for k = i to j - 1 do {
                // q is the total cost of splitting at k
                q = m[i][k] + m[k + 1][j] + (p[i - 1] * p[k] * p[j]);
                
                // If a cheaper split is found, update minimum cost and split point
                if (q < m[i][j]) then {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
}

Algorithm pop(i, j)
// Recursively prints the optimal parenthesization of the matrix chain 
// using the split points stored in the s[][] table.
{
    if (i == j) then {
        print "A" + i;
    }
    else {
        print "(";
        pop(i, s[i][j]);
        pop(s[i][j] + 1, j);
        print ")";
    }
}
*/

void mco()
{
    int i, j, k, l, q;

    for(i = 1; i <= n; i++)
        m[i][i] = 0;

    for(l = 2; l <= n; l++)
    {
        for(i = 1; i <= n - l + 1; i++) 
        {
            j = i + l - 1;
            m[i][j] = INF;

            for(k = i; k <= j - 1; k++)   
            {
                q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];

                if(q < m[i][j])
                {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
}

void pop(int i, int j)
{
    if(i == j)
        printf("A%d", i);
    else
    {
        printf("(");
        pop(i, s[i][j]);
        pop(s[i][j] + 1, j);
        printf(")");
    }
}

int main()
{
    int i, j, d;

    printf("Enter dimension of array: ");
    scanf("%d", &d);

    printf("Enter dimensions:\n");
    for(i = 0; i < d; i++)
    {
        scanf("%d", &p[i]);
    }

    n = d - 1; // Total number of matrices

    mco();

    printf("\nm matrix:\n");
    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= n; j++)
        {
            if(i > j)
                printf("\t");
            else
                printf("%d\t", m[i][j]);
        }
        printf("\n");
    }

    printf("\nS matrix:\n");
    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= n; j++)
        {
            if(i >= j)
                printf("\t");
            else
                printf("%d\t", s[i][j]);
        }
        printf("\n");
    }

    printf("\nMinimum number of multiplications: %d\n", m[1][n]);

    printf("\nOptimal Parenthesization: ");
    pop(1, n);

    printf("\n");

    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to compute the optimal matrix chain 
multiplication order for n matrices using Dynamic Programming.

The algorithm builds the solution iteratively using a bottom-up approach, filling 
in the m[][] and s[][] tables. This process is driven by three tightly nested loops:

1. The Outer Loop (l): Determines the length of the matrix chain being evaluated. 
   It runs from l = 2 up to n. Total iterations = (n - 1).
   
2. The Middle Loop (i): Determines the starting index of the chain of length l. 
   It runs from i = 1 up to (n - l + 1).

3. The Inner Loop (k): Determines the split point to partition the current chain. 
   It runs from k = i up to (j - 1). 
   The number of iterations for this inner loop is strictly dependent on the length 
   of the chain: (j - 1) - i + 1 = (j - i) = (l - 1).

To find the exact total number of iterations executed by the innermost loop, we 
evaluate the summation of all three loops:
Total Iterations = Σ (from l = 2 to n) [ Σ (from i = 1 to n - l + 1) [l - 1] ]

Simplifying the inner summation:
For a fixed length l, the inner loop runs (l - 1) times, and the middle loop runs 
(n - l + 1) times. Therefore, for a specific length l, the operations are:
(n - l + 1) * (l - 1)

Now, summing this over all lengths from 2 to n:
Total Iterations = Σ (from l = 2 to n) [ (n - l + 1) * (l - 1) ]
                 = Σ [ n*l - n - l^2 + l + l - 1 ]
                 ≈ (n^3) / 6

Since the dominant term in this arithmetic progression summation is a cubic 
function of n, the asymptotic time complexity drops all lower-order terms and constants.
T(n) = O(n^3)

Space Complexity Analysis:
The algorithm utilizes two 2D arrays, m[n][n] and s[n][n], to memoize overlapping 
subproblems. 
Each matrix requires n * n = n^2 memory slots.
Space Complexity = O(n^2)

Conclusion:
The Dynamic Programming approach to the Matrix Chain Multiplication problem takes 
O(n^3) time and O(n^2) space.
================================================================================
*/