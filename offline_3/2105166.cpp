#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> towns(n, vector<int>(n, INT_MAX));
    int u, v, w;
    for (int i = 0; i < m; i++) {
        cin >> u >> v >> w;
        towns[u - 1][v - 1] = w;
        towns[v - 1][u - 1] = w;
    }

    int cost;
    cin >> cost;
    vector<vector<int>> cities= towns;

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (cities[i][k] != INT_MAX && cities[k][j] != INT_MAX && cities[i][j] > (cities[i][k] + cities[k][j])) {
                    cities[i][j] = cities[i][k] + cities[k][j];
                }
            }
        }
    }

    
    vector<int> reach(n, 0);
    int min = INT_MAX;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (cities[i][j] <= cost && i != j) {
                reach[i]++;
            }
        }
        if (reach[i] < min) {
            min = reach[i];
        }
    }
    for (int k = 0; k < n; ++k) {
        if (reach[k] == min) {
            cout << k + 1 << " ";
        }
    }
    cout << endl;
    return 0;
}
