 #include <stdio.h>
#define MAX 100


int stack[MAX];
int top = -1;


void push(int vertex) {
    if (top == MAX - 1) {
        printf("Stack overflow\n");
    } else {
        stack[++top] = vertex;
    }
}
int pop() {
    if (top == -1)
        return -1;
    else
        return stack[top--];
}
int main() {
    int n, e;
    printf("Enter number of vertices: ");
    scanf("%d", &n);


    int graph[MAX][MAX];
    int visited[MAX];
    // Initialize graph and visited
    int i;
    for ( i = 0; i < n; i++) {
        visited[i] = 0;
        int j;
        for (j = 0; j < n; j++)
            graph[i][j] = 0;
    }
    printf("Enter number of edges: ");
    scanf("%d", &e);


    printf("Enter edges (src dest):\n");


    for (i = 0; i < e; i++) {
        int src, dest;
        scanf("%d %d", &src, &dest);
        graph[src][dest] = 1;
        graph[dest][src] = 1;  // Because undirected graph
    }
    int start;
    printf("Enter starting vertex for DFS: ");
    scanf("%d", &start);


    // DFS iterative
    push(start);
    visited[start] = 1;


    printf("DFS traversal starting from vertex %d:\n", start);


    while (top != -1) {
        int current = pop();
        printf("%d ", current);


 // Push neighbors in reverse order to get desired order
        int i;
        for (i = n - 1; i >= 0; i--) {
            if (graph[current][i] == 1 && !visited[i]) {
                push(i);
                visited[i] = 1;
            }   
}   
}
    printf("\n");
    return 0;
}
