#include <iostream>
using namespace std;

int main() {
    string t, p;
    int f = 0;

    cout << "Enter the main string: ";
    cin >> t;
    cout << "Enter the pattern string: ";
    cin >> p;

    for (int i = 0; i <= t.size() - p.size(); i++) {
        int j = 0;
        while (j < p.size() && t[i + j] == p[j]) j++;
        if (j == p.size()) {
            cout << "Pattern found at index " << i << endl;
            f = 1;
        }
    }

    if (!f) cout << "Pattern not found";
    return 0;
}