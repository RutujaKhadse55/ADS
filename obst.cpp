#include<iostream>
#include<climits>
using namespace std;

#define MAX 10

int main()
{
    int n;
    string keys[MAX];
    int freq[MAX];
    int cost[MAX][MAX], root[MAX][MAX];

    cout << "Enter number of keys: ";
    cin >> n;

    cout << "Enter keys:\n";
    for(int i = 0; i < n; i++)
        cin >> keys[i];

    cout << "Enter frequencies:\n";
    for(int i = 0; i < n; i++)
        cin >> freq[i];

    int cum[MAX] = {0};

    // cumulative frequency
    for(int i = 1; i <= n; i++)
        cum[i] = cum[i-1] + freq[i-1];

    // base case
    for(int i = 0; i < n; i++)
        cost[i][i] = 0;

    // OBST calculation
    for(int len = 1; len <= n; len++)
    {
        for(int i = 0; i <= n - len; i++)
        {
            int j = i + len;
            cost[i][j] = INT_MAX;

            for(int r = i; r < j; r++)
            {
                int c = cost[i][r] + cost[r+1][j] + (cum[j] - cum[i]);

                if(c < cost[i][j])
                {
                    cost[i][j] = c;
                    root[i][j] = r;
                }
            }
        }
    }

    cout << "\nMinimum cost = " << cost[0][n];
    cout << "\nRoot of OBST = " << keys[root[0][n]] << endl;

    // 🔹 Searching (simple linear search)
    string searchKey;
    cout << "\nEnter key to search: ";
    cin >> searchKey;

    int found = 0;
    for(int i = 0; i < n; i++)
    {
        if(keys[i] == searchKey)
        {
            cout << "Key found at index: " << i << endl;
            found = 1;
            break;
        }
    }

    if(!found)
        cout << "Key not found\n";

    return 0;
}