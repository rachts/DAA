//DIJKSTRA_-_- dijkstra//
#include<stdio.h>
#define inf 999

int cost[10][10], n, v, i, j;

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm Dijkstra()
// Given a global adjacency matrix cost[][] representing a weighted graph with 'n' 
// vertices and a source vertex 'v'. This algorithm finds the shortest path from 
// the source 'v' to all other vertices in the graph using the Greedy method.
{
    // Initialization phase
    for i = 1 to n do {
        status[i] = 0;           // 0 means unvisited, 1 means visited
        dist[i] = cost[v][i];    // Initial distances are direct edge weights from v
    }
    
    dist[v] = 0;                 // Distance from source to itself is 0
    status[v] = 1;               // Mark source as visited
    
    // Main loop to find shortest paths for the remaining (n-1) vertices
    for count = 1 to n-1 do {
        min = inf;
        
        // Find the unvisited vertex 'u' with the minimum known distance
        for w = 1 to n do {
            if (dist[w] < min and status[w] != 1) then {
                min = dist[w];
                u = w;
            }
        }
        
        status[u] = 1;           // Mark the selected vertex 'u' as visited
        
        // Relaxation phase: Update distance values of unvisited adjacent vertices of u
        for w = 1 to n do {
            if (status[w] != 1) then {
                if (dist[u] + cost[u][w] < dist[w]) then {
                    dist[w] = dist[u] + cost[u][w];
                }
            }
        }
    }
    
    // Output the calculated shortest paths
    for i = 1 to n do {
        if (i != v) then {
            print "Path from " + v + " to " + i + ", cost = " + dist[i];
        }
    }
}
*/

void dijkstra(){
    int status[10], dist[10], count, w, u, min, tcost = 0;
    
    for(i = 1; i <= n; i++){
        status[i] = 0;
        dist[i] = cost[v][i];
    }
    
    dist[v] = 0;
    status[v] = 1;
    
    for(count = 1; count < n; count++){
        min = inf;
        for(w = 1; w <= n; w++){
            if(dist[w] < min && status[w] != 1){
                min = dist[w];
                u = w;
            }
        }
        status[u] = 1;
        for(w = 1; w <= n; w++){
            if(dist[u] + cost[u][w] < dist[w] && status[w] != 1){
                dist[w] = dist[u] + cost[u][w];
            }
        }
    }
    
    printf("\n");
    for(i = 1; i <= n; i++){
        if(i != v){
            printf("Path from %d to %d, cost = %d\n", v, i, dist[i]);
            tcost += dist[i];
        }
    }
    printf("\nMinimum cost = %d\n", tcost); 
}

void main(){
    printf("\n Enter the number of vertices: ");
    scanf("%d", &n);
    printf("\n Enter the cost matrix:\n");
    for(i = 1; i <= n; i++){
        for(j = 1; j <= n; j++){
            scanf("%d", &cost[i][j]);
            if(cost[i][j] == 0){
                cost[i][j] = inf;
            }
        }
    }
    printf("\n Enter the source vertex: ");
    scanf("%d", &v);
    dijkstra();
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to find the shortest paths from a single 
source to all other n vertices.

The implementation is broken down into sequential phases to evaluate its complexity:

1. Initialization Phase:
   The algorithm sets up the dist[] and status[] arrays. This requires a single 
   linear loop running n times.
   Time requirement = O(n)

2. Main Greedy Loop (Selection & Relaxation):
   The outer loop runs exactly (n - 1) times to process all remaining vertices.
   Inside this outer loop, two independent inner loops operate sequentially:
   
   a) Minimum Distance Selection Loop:
      Scans the dist[] array of size n to find the unvisited vertex with the 
      smallest distance value.
      Total iterations over the algorithm = (n - 1) * n = n^2 - n
      Time requirement = O(n^2)
      
   b) Edge Relaxation Loop:
      Scans the cost[] matrix row for the selected vertex 'u' (n iterations) to 
      update the shortest paths for adjacent unvisited vertices.
      Total iterations over the algorithm = (n - 1) * n = n^2 - n
      Time requirement = O(n^2)

Total Time Complexity Evaluation:
Summing up the individual runtime components of the program blocks:
T(n) = [Initialization Time] + [Selection Time] + [Relaxation Time]
T(n) = O(n) + O(n^2) + O(n^2)

According to asymptotic Big-O analysis, lower-order linear terms and constant 
multipliers are dropped to identify the dominant scaling factor:
T(n) = O(n^2)

Conclusion:
Because this implementation utilizes an adjacency matrix and a simple linear array 
search to find the minimum distance vertex, the overall worst-case time complexity 
is O(n^2).

[Note for Exams: If Dijkstra's Algorithm is implemented using an Adjacency List 
representation combined with a Min-Priority Queue (like a Binary Min-Heap) to 
extract the minimum distance, the time complexity can be significantly improved to 
O((V + E) log V), where V is vertices and E is edges.]
================================================================================
*/