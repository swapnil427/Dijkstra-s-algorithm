#include <iostream>
using namespace std;

#define INF 999999
#define MAX 10

// Function to print path from src to vertex v using parent array
void printPath(int v, int parent[]) {
    if (parent[v] == -1) {
        cout << v;
        return;
    }
    printPath(parent[v], parent);  // print previous nodes first
    cout << " -> " << v;
}

int main() {
    int n;
    int graph[MAX][MAX];
    int dist[MAX];
    bool visited[MAX];
    int parent[MAX];
    int src;

    cout << "Enter number of vertices (max " << MAX << "): ";
    cin >> n;

    cout << "Enter adjacency matrix (0 if no edge, 0 on diagonal):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    cout << "Enter source vertex (0 to " << n - 1 << "): ";
    cin >> src;

    // Initialize
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;   // -1 means no parent (for src or unreachable nodes)
    }
    dist[src] = 0;

    // Dijkstra's algorithm
    for (int count = 0; count < n - 1; count++) {
        int u = -1;
        int minDist = INF;

        // pick unvisited vertex with min distance
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1) break; // no more reachable vertices
        visited[u] = true;

        // Relax edges from u
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;  // store path
            }
        }
    }

    // Output distances and paths
    cout << "\nShortest distances and paths from source vertex " << src << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "To vertex " << i << " : ";
        if (dist[i] == INF) {
            cout << "No path\n";
        } else {
            cout << "distance = " << dist[i] << ", path = ";
            printPath(i, parent);
            cout << "\n";
        }
    }

    return 0;
}
