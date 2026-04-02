#include <stdio.h>
#include <stdlib.h>


struct Node {
   int vertex;
   struct Node* next;
};


struct Graph {
   int numVertices;
   struct Node** adjLists;
};


// Function to create a new node
struct Node* createNode(int v) {
   struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
   newNode->vertex = v;
   newNode->next = NULL;
   return newNode;
}


// Function to create a graph
struct Graph* createGraph(int vertices) {
   struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
   graph->numVertices = vertices;


   graph->adjLists = (struct Node**)malloc(vertices * sizeof(struct Node*));
   for (int i = 0; i < vertices; i++)
       graph->adjLists[i] = NULL;


   return graph;
}


// Insert edge (undirected, sorted)
void insertEdge(struct Graph* graph, int src, int dest) {
   if (src >= graph->numVertices || dest >= graph->numVertices) {
       printf("Invalid vertices!\n");
       return;
   }


   // Insert dest into src list
   struct Node* newNode = createNode(dest);
   struct Node* temp = graph->adjLists[src];
   struct Node* prev = NULL;


   while (temp && temp->vertex < dest) {
       prev = temp;
       temp = temp->next;
   }


   if (prev == NULL) {
       newNode->next = graph->adjLists[src];
       graph->adjLists[src] = newNode;
   } else {
       newNode->next = prev->next;
       prev->next = newNode;
   }


   // Insert src into dest list
   newNode = createNode(src);
   temp = graph->adjLists[dest];
   prev = NULL;
   while (temp && temp->vertex < src) {
       prev = temp;
       temp = temp->next;
   }


   if (prev == NULL) {
       newNode->next = graph->adjLists[dest];
       graph->adjLists[dest] = newNode;
   } else {
       newNode->next = prev->next;
       prev->next = newNode;
   }
}


// Delete edge
void deleteEdge(struct Graph* graph, int src, int dest) {
   if (src >= graph->numVertices || dest >= graph->numVertices) {
       printf("Invalid vertices!\n");
       return;
   }


   // Remove dest from src list
   struct Node* temp = graph->adjLists[src];
   struct Node* prev = NULL;
   while (temp && temp->vertex != dest) {
       prev = temp;
       temp = temp->next;
   }
   if (temp) {
       if (prev == NULL)
           graph->adjLists[src] = temp->next;
       else
           prev->next = temp->next;
       free(temp);
   }


   // Remove src from dest list
   temp = graph->adjLists[dest];
   prev = NULL;
   while (temp && temp->vertex != src) {
       prev = temp;
       temp = temp->next;
   }
   if (temp) {
       if (prev == NULL)
           graph->adjLists[dest] = temp->next;
       else
           prev->next = temp->next;
       free(temp);
   }
}


// Display adjacency list
void displayList(struct Graph* graph) {
   printf("\nAdjacency List:\n");
   for (int v = 0; v < graph->numVertices; v++) {
       struct Node* temp = graph->adjLists[v];
       printf("%d -> ", v);
       while (temp) {
           printf("%d ", temp->vertex);
           temp = temp->next;
       }
       printf("\n");
   }
}


// Display adjacency matrix
void displayMatrix(struct Graph* graph) {
   int matrix[graph->numVertices][graph->numVertices];


   // Initialize matrix with 0
   for (int i = 0; i < graph->numVertices; i++) {
       for (int j = 0; j < graph->numVertices; j++) {
           matrix[i][j] = 0;
       }
   }


   // Fill matrix using adjacency list
   for (int v = 0; v < graph->numVertices; v++) {
       struct Node* temp = graph->adjLists[v];
       while (temp) {
           matrix[v][temp->vertex] = 1;
           temp = temp->next;
       }
   }


   printf("\nAdjacency Matrix:\n   ");
   for (int i = 0; i < graph->numVertices; i++) {
       printf("%d ", i);
   }
   printf("\n");


   for (int i = 0; i < graph->numVertices; i++) {
       printf("%d: ", i);
       for (int j = 0; j < graph->numVertices; j++) {
           printf("%d ", matrix[i][j]);
       }
       printf("\n");
   }
}


// Traversal → show both list and matrix
void traversal(struct Graph* graph) {
   displayList(graph);
   displayMatrix(graph);
}


int main() {
   int vertices, edges, src, dest, choice;


   printf("Enter number of vertices: ");
   scanf("%d", &vertices);
   struct Graph* graph = createGraph(vertices);


   printf("Enter number of initial edges: ");
   scanf("%d", &edges);


   printf("Enter edges (src dest):\n");
   for (int i = 0; i < edges; i++) {
       scanf("%d %d", &src, &dest);
       insertEdge(graph, src, dest);
   }


   traversal(graph); // Show initial graph


   do {
       printf("\nMenu:\n1. Insert Edge\n2. Delete Edge\n3. Traversal\n4. Exit\n");
       printf("Enter choice: ");
       scanf("%d", &choice);


       switch (choice) {
       case 1:
           printf("Enter edge to insert (src dest): ");
           scanf("%d %d", &src, &dest);
           insertEdge(graph, src, dest);
           traversal(graph);
           break;
       case 2:
           printf("Enter edge to delete (src dest): ");
           scanf("%d %d", &src, &dest);
           deleteEdge(graph, src, dest);
           traversal(graph);
           break;
       case 3:
           traversal(graph);  // directly shows list + matrix
           break;
       case 4:
           printf("Exiting...\n");
           break;
       default:
           printf("Invalid choice!\n");
       }
   } while (choice != 4);


   return 0;

}