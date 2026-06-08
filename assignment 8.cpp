//PRIMS_-_- prims//
#include<stdio.h>
#define INF 9999

int n, i, j;
int g[10][10], visited[10];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm prim()
// Given a global adjacency matrix g[][] representing a weighted graph with 'n' 
// vertices. This algorithm uses a Greedy approach to find the Minimum Spanning 
// Tree (MST) and its minimum cost.
{
    mincost = 0;
    
    // Initialize all vertices as unvisited
    for i = 1 to n do {
        visited[i] = 0;
    }
    
    // Start from the first vertex
    visited[1] = 1;
    
    // An MST contains exactly (n - 1) edges
    for k = 1 to n - 1 do {
        min = INF;
        v1 = 0; 
        v2 = 0;
        
        // Scan the entire matrix to find the minimum weight edge connecting 
        // a visited vertex to an unvisited vertex
        for i = 1 to n do {
            for j = 1 to n do {
                if (g[i][j] != INF and visited[i] == 1 and visited[j] == 0) then {
                    if (g[i][j] < min) then {
                        min = g[i][j];
                        v1 = i;
                        v2 = j;
                    }
                }
            }
        }
        
        print "Edge " + k + " (" + v1 + " -> " + v2 + ") = " + min;
        
        visited[v2] = 1; // Mark the newly reached vertex as visited
        mincost = mincost + min;
    }
    
    return mincost;
}
*/

int prim() {
    int min, mincost = 0;
    int v1 = 0, v2 = 0;

    for(i = 1; i <= n; i++)
        visited[i] = 0;

    visited[1] = 1;

    for(int k = 1; k < n; k++) {
        min = INF;

        for(i = 1; i <= n; i++) {
            for(j = 1; j <= n; j++) {
                if(g[i][j] != INF && visited[i] == 1 && visited[j] == 0) {
                    if(g[i][j] < min) {
                        min = g[i][j];
                        v1 = i;
                        v2 = j;
                    }
                }
            }
        }

        printf("Edge %d (%d -> %d) = %d\n", k, v1, v2, min);

        visited[v2] = 1;
        mincost += min;
    }

    return mincost;
}

int main() {
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for(i = 1; i <= n; i++) {
        for(j = 1; j <= n; j++) {
            scanf("%d", &g[i][j]);
            if(g[i][j] == 0)
                g[i][j] = INF;
        }
    }

    printf("Minimum cost = %d\n", prim());
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to find the Minimum Spanning Tree for a 
graph with n vertices using this specific implementation of Prim's Algorithm.

The runtime complexity of this iterative program is evaluated phase by phase:

1. Initialization Phase:
   The algorithm begins by initializing the tracking arrays (like the visited[] 
   array). This requires a single linear loop running exactly n times.
   Time requirement = O(n)

2. Edge Selection Phase (Greedy Strategy Loop):
   The core logic relies on finding the minimum safe edge to grow the spanning tree.
   - The outer loop (k) runs exactly (n - 1) times, because an MST of n nodes 
     requires exactly (n - 1) edges.
   - Inside this outer loop, the algorithm scans the entire 2D adjacency matrix 
     using two nested loops (i and j), each running from 1 to n, to evaluate every 
     possible edge combination between a visited and an unvisited node.
     
   The total number of inner loop executions can be calculated as:
   Total Iterations = (Outer Loop) * (Middle Loop) * (Inner Loop)
   Total Iterations = (n - 1) * n * n 
   Total Iterations = n^3 - n^2

Total Time Complexity Evaluation:
Summing up the individual runtime components of the program blocks:
T(n) = [Initialization Time] + [Edge Selection Time]
T(n) = O(n) + O(n^3 - n^2)

According to the rules of asymptotic Big-O analysis, lower-order terms (n, n^2) 
and constants are dropped, leaving only the dominant growth factor:
T(n) = O(n^3)

Conclusion:
Because this specific unoptimized implementation scans the entire n x n adjacency 
matrix for every single edge it adds, the worst-case time complexity is O(n^3).

[Note for Exams: If this algorithm were optimized by maintaining an 1D 'key' array 
to track minimum weights instead of scanning the full 2D matrix every time, the 
time complexity using an adjacency matrix would drop to O(n^2). Furthermore, using 
an Adjacency List with a Min-Heap reduces it to O((V + E) log V).]
================================================================================
*/