#include<iostream>
#include<string>
using namespace std;

int main() {
    int n, e;

    cout << "Enter number of cities: ";
    cin >> n;

    string city[20];

    cout << "Enter city names:\n";
    for(int i = 0; i < n; i++) {
        cin >> city[i];
    }

    int graph[20][20];

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }

    cout << "Enter number of routes: ";
    cin >> e;

    cout << "Enter routes (source_city_index destination_city_index):\n";
    for(int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    cout << "\nTransportation Network Adjacency Matrix:\n    ";
    for(int i = 0; i < n; i++) {
        cout << city[i] << " ";
    }
    cout << endl;

    for(int i = 0; i < n; i++) {
        cout << city[i] << " ";
        for(int j = 0; j < n; j++) {
            cout << "   " << graph[i][j];
        }
        cout << endl;
    }

    cout << "\nRoutes in the transportation network:\n";
    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            if(graph[i][j] == 1) {
                cout << city[i] << " <--> " << city[j] << endl;
            }
        }
    }

    return 0;
}