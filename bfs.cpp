#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int g[MAX][MAX], visited[MAX], q[MAX];
int front = -1, rear = -1, n;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm BFS(v)
// Given an undirected (or directed) graph G(V,E) with n vertices represented 
// by a global adjacency matrix g[][]. The global array visited[] is initialized 
// to zero. This algorithm visits all vertices reachable from starting node 'v'.
{
    visited[v] = 1;
    Initialize a queue Q;
    Add v to Q;
    
    while (Q is not empty) do {
        Delete a vertex x from Q;
        Print x;
        
        For each vertex i adjacent from x do {
            if (visited[i] == 0) then {
                Add i to Q;
                visited[i] = 1; // Mark visited upon entering the queue
            }
        }
    }
}
*/

void enqueue(int x) {
    if (rear == MAX - 1)
        return;
    if (front == -1)
        front = 0;
    q[++rear] = x;
}

int dequeue() {
    if (front == -1 || front > rear)
        return -1;
    return q[front++];
}

void BFS(int s) {
    int i, x;
    front = rear = -1;
    enqueue(s);
    visited[s] = 1;
    while (front <= rear) {
        x = dequeue();
        printf("%d ", x);
        for (i = 1; i <= n; i++) {
            if (g[x][i] == 1 && !visited[i]) {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }
    printf("\n");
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
    
    printf("BFS Traversal: ");
    BFS(s);
    
    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the time required to perform a Breadth-First Search on a graph 
with n vertices.

1. Queue Operations: Every vertex in the graph is enqueued and dequeued exactly 
   once. These are constant time O(1) operations.
2. Adjacency Scanning: Every time a vertex is dequeued, the algorithm scans 
   its entire corresponding row in the n x n adjacency matrix to find unvisited 
   neighbors. This inner loop runs exactly n times for every single vertex.

Total Time Complexity:
Since the algorithm evaluates an entire row of size n for all n vertices, the 
total number of edge checks performed is n * n = n^2.
T(n) = O(n^2)

Space Complexity:
The queue q[] and the tracking array visited[] both require a maximum of n 
storage blocks. 
Space Complexity = O(n)
================================================================================
*/