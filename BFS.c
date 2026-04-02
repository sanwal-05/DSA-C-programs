#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int V;
    struct Node** adj;
};

struct Queue {
    int items[100];
    int front, rear;
};

// Queue functions
void initQueue(struct Queue* q) { q->front = q->rear = -1; }
int isEmpty(struct Queue* q) { return q->front == -1; }
void enqueue(struct Queue* q, int v) {
    if (q->rear == 99) return;
    if (q->front == -1) q->front = 0;
    q->items[++q->rear] = v;
}
int dequeue(struct Queue* q) {
    if (isEmpty(q)) return -1;
    int v = q->items[q->front++];
    if (q->front > q->rear) q->front = q->rear = -1;
    return v;
}

// Graph functions
struct Graph* createGraph(int V) {
    struct Graph* g = malloc(sizeof(struct Graph));
    g->V = V;
    g->adj = malloc(V * sizeof(struct Node*));
    for (int i = 0; i < V; i++) g->adj[i] = NULL;
    return g;
}
void addEdge(struct Graph* g, int src, int dest) {
    struct Node* n = malloc(sizeof(struct Node));
    n->vertex = dest;
    n->next = g->adj[src];
    g->adj[src] = n;

    // Undirected graph
    n = malloc(sizeof(struct Node));
    n->vertex = src;
    n->next = g->adj[dest];
    g->adj[dest] = n;
}

// BFS traversal
void BFS(struct Graph* g, int start) {
    int visited[100] = {0};
    struct Queue q; initQueue(&q);

    visited[start] = 1;
    enqueue(&q, start);

    printf("BFS starting from vertex %d: ", start);
    while (!isEmpty(&q)) {
        int v = dequeue(&q);
        printf("%d ", v);

        struct Node* temp = g->adj[v];
        while (temp) {
            int adjV = temp->vertex;
            if (!visited[adjV]) {
                visited[adjV] = 1;
                enqueue(&q, adjV);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

// Main
int main() {
    int V, E, src, dest, start;
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    struct Graph* g = createGraph(V);

    printf("Enter edges (src dest):\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &src, &dest);
        addEdge(g, src, dest);
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    BFS(g, start);
    return 0;
}
