//Ass10 Floyd Warshall pair vertex shortest path
#include <stdio.h>
#define inf 999

int n, g[10][10], d[10][10], p[10][10];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm fwarshall()
// Computes the shortest paths between all pairs of vertices in a weighted graph 
// using Dynamic Programming. 
// Takes a global distance matrix d[][] initialized with direct edge weights, 
// and updates it to reflect the shortest paths. Also maintains a path matrix 
// p[][] to reconstruct the optimal routes.
{
    // k represents the intermediate vertex being considered
    for k = 1 to n do {
        // i represents the source vertex
        for i = 1 to n do {
            // j represents the destination vertex
            for j = 1 to n do {
                // If the path through k is shorter than the direct path
                if (d[i][j] > d[i][k] + d[k][j]) then {
                    d[i][j] = d[i][k] + d[k][j]; // Update shortest distance
                    p[i][j] = k;                 // Store intermediate vertex
                }
            }
        }
    }
}

Algorithm path(i, j)
// Recursively reconstructs and prints the intermediate vertices on the shortest 
// path between vertex i and vertex j using the predecessor matrix p[][].
{
    if (p[i][j] != 0) then {
        path(i, p[i][j]);
        print p[i][j] + " -> ";
        path(p[i][j], j);
    }
}
*/

void fwarshall() {
    int i, j, k;
    for(k=1; k<=n; k++) {
        for(i=1; i<=n; i++) {
            for(j=1; j<= n; j++) {
                if(d[i][j] > d[i][k] + d[k][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    p[i][j]=k;
                }
            }
        }
    }
}

void path(int i, int j) {
    if(p[i][j]!=0) {
        path(i, p[i][j]);
        printf("%d -> ",p[i][j]);
        path(p[i][j],j);
    }
}

int main() {
    int i, j;
    printf("Enter the no. of vertices: ");
    scanf("%d",&n);
    printf("Enter the adjacency matrix:\n");
    for(i=1; i<=n; i++) {
        for(j=1; j<=n; j++) {
            scanf("%d",&g[i][j]);
            if(i!=j && g[i][j]==0)
                g[i][j]=inf;
            
            d[i][j]=g[i][j];
            p[i][j]=0;
        }
    }
    
    fwarshall();
    
    printf("\nThe shortest Distance matrix is:\n");
    for(i=1; i<=n; i++) {
        for(j=1; j<=n; j++) {
            if(d[i][j]==inf)
                printf("INF\t");
            else
                printf("%d\t",d[i][j]);
        }
        printf("\n");
    }
    
    printf("\nThe shortest Path matrix is:\n");
    for(i=1; i<=n; i++) {
        for(j=1; j<=n; j++) {
            if(p[i][j]==0)
                printf("X\t");
            else
                printf("%d\t",p[i][j]);
        }
        printf("\n");
    }
    
    printf("\nShortest Paths:\n");
    for(i=1; i<=n; i++) {
        for(j=1; j<=n; j++) {
            printf("%d -> %d",i,j);
            if(p[i][j]!=0) {
                printf(" = %d -> ", i);
                path(i, j);
                printf("%d", j);
            }
            printf(" = %d\n",d[i][j]);
        }
    }
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to find the shortest paths between all pairs 
of n vertices.

The core structure of the Floyd-Warshall algorithm relies on three tightly nested 
loops to evaluate path combinations across the entire graph:

1. Outer Loop (k): Selects each vertex one by one to act as an intermediate 
   stepping-stone node. Executes exactly n times.
2. Middle Loop (i): Iterates through every possible source vertex in the graph. 
   Executes exactly n times for each intermediate node k.
3. Inner Loop (j): Iterates through every possible destination vertex in the graph. 
   Executes exactly n times for each source node i.

Inside the innermost loop, the algorithm performs a set of constant-time O(1) 
operations: one addition, one comparison, and conditionally, two variable assignments.

To calculate the total number of basic operations:
Total Iterations = (Outer Loop) * (Middle Loop) * (Inner Loop)
                 = n * n * n
                 = n^3

Total Time Complexity Evaluation:
Since the nested loops run independent of the edge weights and do not terminate 
early, the algorithm executes exactly n^3 times in the best, average, and worst-
case scenarios.
T(n) = O(n^3)

Space Complexity Analysis:
The algorithm utilizes two distinct 2D matrices of size n x n:
1. The distance matrix d[n][n] to store the evolving shortest path costs.
2. The path matrix p[n][n] to track the intermediate routing vertices.
Space Complexity = O(n^2)

Conclusion:
The Floyd-Warshall algorithm computes the all-pairs shortest paths in O(n^3) 
time and utilizes O(n^2) auxiliary space.
================================================================================
*/