#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int indegree[MAX];
int n;

void addEdge(int u, int v) {
    adj[u][v] = 1;
}

void calculateIndegree() {
    for (int i = 0; i < n; i++)
        indegree[i] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (adj[i][j] == 1)
                indegree[j]++;
        }
    }
}

void topoSort() {
    int queue[MAX], front = 0, rear = 0;
    int result[MAX], count = 0;

    calculateIndegree();

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    while (front < rear) {
        int node = queue[front++];
        result[count++] = node;

        for (int i = 0; i < n; i++) {
            if (adj[node][i] == 1) {
                indegree[i]--;
                if (indegree[i] == 0)
                    queue[rear++] = i;
            }
        }
    }

    if (count != n) {
        printf("\nCycle detected! No valid course order possible.\n");
    } else {
        printf("\nValid Course Order:\n");
        for (int i = 0; i < n; i++)
            printf("Course %d ", result[i]);
        printf("\n");
    }
}

void displayGraph() {
    printf("\nAdjacency Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }
}

int main() {
    int choice, u, v;

    printf("Enter number of courses: ");
    scanf("%d", &n);

    // Initialize adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            adj[i][j] = 0;
    }

    while (1) {
        printf("\n1. Add Prerequisite (u -> v)\n");
        printf("2. Display Graph\n");
        printf("3. Find Course Order (Topological Sort)\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter prerequisite pair (u v): ");
                scanf("%d %d", &u, &v);

                if (u >= 0 && u < n && v >= 0 && v < n) {
                    printf("(Meaning: Course %d must be done before Course %d)\n", u, v);
                    addEdge(u, v);
                } else {
                    printf("Invalid course numbers!\n");
                }
                break;

            case 2:
                displayGraph();
                break;

            case 3:
                topoSort();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
