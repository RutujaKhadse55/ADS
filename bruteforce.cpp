#include <iostream>
#include <string>
using namespace std;

int main() {
    string text, pattern;
    int i, j, found = 0;

    cout << "Enter the main string: ";
    cin >> text;

    cout << "Enter the pattern to search: ";
    cin >> pattern;

    int n = text.length();
    int m = pattern.length();

    for (i = 0; i <= n - m; i++) {
        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j]) {
                break;
            }
        }

        if (j == m) {
            cout << "Pattern found at position: " << i + 1 << endl;
            found = 1;
        }
    }

    if (found == 0) {
        cout << "Pattern not found." << endl;
    }

    return 0;
}