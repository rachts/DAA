//N_-_-_-_-Queens//
#include <stdio.h>
#include <math.h>
#include <stdlib.h> // Included for abs() function

int x[20], n;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm NQueens(k)
// Given a global target of 'n' queens.
// This algorithm uses Backtracking to place the k-th queen on an n x n chessboard 
// such that no two queens attack each other.
{
    // Try placing the queen in all columns (from 1 to n) for the current row k
    for i = 1 to n do {
        if (Place(k, i)) then {
            x[k] = i; // Place the k-th queen in column i
            
            if (k == n) then 
                Display(); // All queens are placed, print the solution
            else
                NQueens(k + 1); // Move to the next row to place the next queen
        }
    }
}

Algorithm Place(k, i)
// Checks if a queen can be safely placed at row 'k' and column 'i' without 
// conflicting with the (k-1) already placed queens.
{
    for j = 1 to k - 1 do {
        // Condition 1: (x[j] == i) checks if they are in the same column
        // Condition 2: (abs(x[j] - i) == abs(j - k)) checks if they are on the same diagonal
        if ((x[j] == i) or (abs(x[j] - i) == abs(j - k))) then 
            return 0; // Conflict found (False)
    }
    return 1; // Safe placement (True)
}
*/

int Place(int k, int i) {
    int j;
    for (j = 1; j < k; j++) {
        if ((x[j] == i) || (abs(x[j] - i) == abs(j - k))) 
            return 0;
    }
    return 1;
}

void Display() {
    int i, j;
    printf("\nSolution:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (x[i] == j)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

void NQueens(int k) {
    int i;
    for (i = 1; i <= n; i++) {
        if (Place(k, i)) {
            x[k] = i;
            if (k == n) 
                Display();
            else
                NQueens(k + 1);
        }
    }
}

int main() {
    printf("Enter number of queens: ");
    scanf("%d", &n);
    NQueens(1);
    
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to solve the N-Queens problem for a board of 
size n x n.

The algorithm uses the Backtracking design pattern, meaning it systematically 
explores potential solutions in a state-space tree and prunes invalid paths early.

1. Bounding Function Phase (Place):
   The Place(k, i) function checks for column and diagonal conflicts against 
   previously placed queens. In the worst case (when evaluating the deepest 
   n-th row), this loop runs (n - 1) times.
   Time requirement = O(n)

2. State Space Tree Exploration:
   - For the 1st row, there are n possible columns to place the queen.
   - For the 2nd row, there are at most (n - 1) valid columns.
   - For the 3rd row, there are at most (n - 2) valid columns.
   This branching pattern naturally generates a factorial growth in the state space 
   tree, exploring combinations of valid permutations.

The recursive time complexity relation can be roughly approximated as:
T(n) = n * T(n - 1) + O(n)

Unrolling this recurrence mathematically yields an upper bound of:
T(n) = n * (n-1) * (n-2) * ... * 1
T(n) = O(n!)

Conclusion:
Because the algorithm fundamentally checks permutations of column placements 
while pruning invalid branches, the absolute worst-case time complexity is 
bounded by O(n!). [Note: In practice, backtracking prunes the tree heavily, making 
it perform significantly faster than a raw n! brute-force search].

Space Complexity Analysis:
The algorithm requires auxiliary memory for two primary components:
1. The global 1D tracking array x[] of size n.
2. The implicit recursive call stack, which reaches a maximum depth of n when 
   all queens are successfully placed on the board.
Overall Space Complexity = O(n)
================================================================================
*/