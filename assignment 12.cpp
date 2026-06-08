//Graph COLOURING//
#include <stdio.h>
#include <stdbool.h>

int G[100][100], x[100], n, m, solution_count = 0;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm mColoring(k)
// Given a graph G(V, E) represented by its global adjacency matrix G[][] with 
// n vertices, and an integer m representing the maximum available colors.
// This algorithm uses Backtracking to find all possible assignments of colors 
// such that no two adjacent vertices share the same color. 
// The array x[1...n] tracks the color assigned to each vertex.
{
    while (true) do {
        NextValue(k);       // Assign a valid color to vertex k
        
        if (x[k] == 0) then 
            return;         // No new valid color possible, backtrack
        
        if (k == n) then {
            print x[1...n]; // All n vertices colored successfully, print solution
        } 
        else {
            mColoring(k + 1); // Proceed to color the next vertex
        }
    }
}

Algorithm NextValue(k)
// Determines the next highest legal color to assign to vertex k.
// Updates the global array x[k] directly.
{
    while (true) do {
        x[k] = (x[k] + 1) % (m + 1); // Cycle through colors 1 to m
        
        if (x[k] == 0) then 
            return; // All m colors have been exhausted for this vertex
        
        // Check for edge conflicts with all other vertices
        for j = 1 to n do {
            // If there is an edge and both vertices have the exact same color
            if (G[k][j] != 0 and x[k] == x[j]) then 
                break; // Conflict found, break loop to try next color
        }
        
        if (j == n + 1) then 
            return; // Loop completed without conflicts, valid color found
    }
}
*/

void NextValue(int k);
void mColoring(int k);

void NextValue(int k) {
    while (1) {
        x[k] = (x[k] + 1) % (m + 1); 

        if (x[k] == 0) {
            return;
        }

        int j;
        for (j = 1; j <= n; j++) {
            if (G[k][j] != 0 && x[k] == x[j]) {
                break;
            }
        }

        if (j == n + 1) {
            return;
        }
    }
}

void mColoring(int k) {
    while (1) {
        NextValue(k);

        if (x[k] == 0) {
            return;
        }

        if (k == n) {
            solution_count++;
            printf("Solution %d: [ ", solution_count);
            for (int i = 1; i <= n; i++) {
                printf("%d ", x[i]);
            }
            printf("]\n");
        } 
        else {
            mColoring(k + 1);
        }
    }
}

int main() {
    printf("Enter number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter maximum number of colors allowed (m): ");
    scanf("%d", &m);

    for (int i = 1; i <= n; i++) {
        x[i] = 0;
    }

    printf("\nEnter the Adjacency Matrix G (1 if edge exists, 0 otherwise):\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            printf("Is vertex %d connected to vertex %d? (0/1): ", i, j);
            scanf("%d", &G[i][j]);
        }
    }

    printf("\n--- Legal Color Map Assignments ---\n");
    mColoring(1);

    if (solution_count == 0) {
        printf("No valid graph configurations can be colored using %d colors.\n", m);
    } else {
        printf("\nTotal valid coloring configurations found: %d\n", solution_count);
    }

    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to find all valid m-colorings for a graph 
with n vertices.

The algorithm utilizes the Backtracking design paradigm, exploring a state-space 
tree to build solutions recursively:

1. State-Space Tree Structure:
   At each level k of the state-space tree, the algorithm attempts to assign one 
   of the m possible colors to the k-th vertex. 
   - Root node represents 0 vertices colored.
   - Level 1 has m branches (for vertex 1).
   - Level 2 has m^2 potential branches.
   - The n-th level (leaves) has m^n potential branches.
   
   The total number of nodes in this state-space tree is represented by the 
   geometric progression:
   Total Nodes = 1 + m + m^2 + ... + m^n 
               = (m^(n+1) - 1) / (m - 1)
               = O(m^n)

2. Bounding Function Time (NextValue):
   At every single node generated in the state-space tree, the algorithm calls 
   the NextValue(k) function. This function runs a for-loop iterating from 1 to n 
   to check the adjacency matrix for color conflicts.
   Time requirement per node = O(n)

Total Time Complexity Evaluation:
The absolute worst-case scenario occurs when the graph has no edges (an empty graph). 
In this case, the bounding function never prunes any branches, and the algorithm 
must fully evaluate every single leaf node in the state-space tree.

Multiplying the maximum number of nodes by the time taken to process each node:
T(n) = O(Number of Nodes * Time per Node)
T(n) = O(m^n * n)
T(n) = O(n * m^n)

Conclusion:
Because this algorithm checks combinations of colors through an exponential 
m-ary tree, the worst-case time complexity is bounded by O(n * m^n), making it 
exponentially complex.

Space Complexity Analysis:
The algorithm utilizes two components of memory:
1. The global 1D tracking array x[] of size n.
2. The implicit recursive call stack, which reaches a maximum depth of n when 
   coloring the final vertex.
Space Complexity = O(n) 
[Note: The space required for the n x n Adjacency Matrix is O(n^2), but the 
auxiliary space used strictly for the backtracking logic is O(n)].
================================================================================
*/