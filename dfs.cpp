#include <stdio.h>
#include <stdlib.h>

#define MAX 10

// Notice the queue array and its pointers are completely removed
int g[MAX][MAX], visited[MAX], n;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm DFS(v)
// Given an undirected (or directed) graph G(V,E) with n vertices represented 
// by a global adjacency matrix g[][]. The global array visited[] is initialized 
// to zero. This algorithm visits all vertices reachable from starting node 'v'.
{
    visited[v] = 1;
    Print v;
    
    For each vertex i adjacent from v do {
        if (visited[i] == 0) then {
            DFS(i); // Recursively dive deeper into the unvisited neighbor
        }
    }
}
*/

void DFS(int s) {
    int i;
    visited[s] = 1;
    printf("%d ", s);
    for (i = 1; i <= n; i++) {
        if (g[s][i] == 1 && !visited[i]) 
            DFS(i);
    }
}

int main() {
    int i, j, s;
    
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    
    printf("Enter adjacency matrix:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) 
            scanf("%d", &g[i][j]);
    }
    
    for (i = 1; i <= n; i++)
        visited[i] = 0;
        
    printf("Enter source vertex: ");
    scanf("%d", &s);
    
    printf("DFS Traversal: ");
    DFS(s);
    printf("\n");
    
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the time required to perform a Depth-First Search on a graph 
with n vertices.

1. Recursive Visits: The DFS function is called exactly once for every reachable 
   vertex in the graph. 
2. Adjacency Scanning: Inside each recursive call, the algorithm loops through 
   all n possible adjacent vertices by checking the corresponding row in the 
   adjacency matrix. 

Total Time Complexity:
Because the algorithm must evaluate a row of n potential edges for every single 
one of the n vertices visited, the total operations scale quadratically.
T(n) = O(n^2)

Space Complexity:
The implicit recursive call stack can grow as deep as the longest path in the 
graph. In the absolute worst-case scenario (a linear graph/linked list shape), 
the recursion depth will be n. The visited[] array also requires n blocks.
Space Complexity = O(n)
================================================================================
*/