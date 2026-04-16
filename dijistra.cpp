#include<iostream>
using namespace std;

#define MAX 10
#define INF 999

int main()
{
    int graph[MAX][MAX], vertex, edges;
    int start, end;

    // Initialize graph
    for(int i = 0; i < MAX; i++)
        for(int j = 0; j < MAX; j++)
            graph[i][j] = INF;

    cout << "Enter number of cities: ";
    cin >> vertex;

    cout << "Enter number of roads: ";
    cin >> edges;

    // Input edges
    for(int i = 0; i < edges; i++)
    {
        int u, v, w;
        cout << "Enter source destination distance: ";
        cin >> u >> v >> w;
        graph[u][v] = graph[v][u] = w; // undirected
    }

    cout << "Enter starting city: ";
    cin >> start;

    cout << "Enter destination city: ";
    cin >> end;

    int dist[MAX], visited[MAX];

    // Initialize
    for(int i = 0; i < vertex; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start] = 0;

    // Dijkstra Algorithm
    for(int count = 0; count < vertex - 1; count++)
    {
        int min = INF, u;

        // Find minimum distance vertex
        for(int i = 0; i < vertex; i++)
        {
            if(!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        visited[u] = 1;

        // Update distances
        for(int v = 0; v < vertex; v++)
        {
            if(!visited[v] && graph[u][v] != INF &&
               dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nShortest Distance from " << start << " to " << end << " = " << dist[end];

    return 0;
}