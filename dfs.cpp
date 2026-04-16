#include<iostream>
using namespace std;

#define MAX 10

int main()
{
    int n, start;
    int graph[MAX][MAX], visited[MAX] = {0};
    int stack[MAX], top = -1;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix:\n";
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)   // ✅ fixed error (comma → ;)
        {
            cin >> graph[i][j];
        }
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    // Push start
    stack[++top] = start;

    cout << "DFS Traversal: ";

    while(top != -1)
    {
        int v = stack[top--];   // pop

        if(visited[v] == 0)
        {
            cout << v << " ";
            visited[v] = 1;

            // push neighbors
            for(int i = n-1; i >= 0; i--)
            {
                if(graph[v][i] == 1 && visited[i] == 0)
                {
                    stack[++top] = i;
                }
            }
        }
    }

    return 0;
}