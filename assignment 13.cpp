#include <stdio.h>
#include <stdlib.h>
#define MAX 10
int g[MAX][MAX], visited[MAX], q[MAX];
int front = -1, rear = -1, n;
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
void DFS(int s) {
    int i;
    visited[s] = 1;
    printf("%d ", s);
    for (i = 1; i <= n; i++) {
        if (g[s][i] == 1 && !visited[i]) 
            DFS(i);
    }
}
void main() {
    int i, j, s, ch;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) 
            scanf("%d", &g[i][j]);
    }
    while (1) {
        printf("\n1. BFS\n2. DFS\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);
        for (i = 1; i <= n; i++)
            visited[i] = 0;
        switch (ch) {
            case 1:
                printf("Enter source vertex: ");
                scanf("%d", &s);
                printf("BFS Traversal: ");
                BFS(s);
                break;
            case 2:
                printf("Enter source vertex: ");
                scanf("%d", &s);
                printf("DFS Traversal: ");
                DFS(s);
                printf("\n");
                break;
            case 3:
                printf("Exiting...");
                exit(0);
            default:
                printf("Invalid Choice\n");
        }
    }
}

