#include<iostream>
using namespace std;

#define MAX 10
#define INF 999

int parent[MAX];

// Find parent
int find(int i)
{
    while(parent[i] != i )
        i = parent[i];
    return i;
}

// Union
void uni(int a, int b)
{
    parent[a] = b;
}

int main()
{
    int graph[MAX][MAX];
    int vertex, n, v1, v2, wt;

    // Initialize graph
    for(int i = 0; i < MAX; i++)
        for(int j = 0; j < MAX; j++)
            graph[i][j] = INF;

    cout << "Enter number of cities: ";
    cin >> vertex;

    cout << "Enter number of edges: ";
    cin >> n;

    // Initialize parent
    for(int i = 0; i < vertex; i++)
        parent[i] = i;

    // Input edges
    for(int i = 0; i < n; i++)
    {
        cout << "Enter edge (v1 v2 weight): ";
        cin >> v1 >> v2 >> wt;
        graph[v1][v2] = graph[v2][v1] = wt;
    }

    int edges = 0, mincost = 0;

    cout << "\nMST using Kruskal:\n";

    while(edges < vertex - 1)
    {
        int min = INF, a, b;

        // Find minimum edge
        for(int i = 0; i < vertex; i++)
        {
            for(int j = 0; j < vertex; j++)
            {
                if(graph[i][j] < min)
                {
                    min = graph[i][j];
                    a = i;
                    b = j;
                }
            }
        }

        int u = find(a);
        int v = find(b);

        // If no cycle
        if(u != v)
        {
            cout << a << " - " << b << " = " << min << endl;
            mincost += min;
            uni(u, v);
            edges++;
        }

        // Remove edge
        graph[a][b] = graph[b][a] = INF;
    }

    cout << "Total cost = " << mincost;

    return 0;
}