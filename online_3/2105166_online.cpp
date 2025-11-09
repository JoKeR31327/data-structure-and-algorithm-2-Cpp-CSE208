#include <bits/stdc++.h>
using namespace std;

bool matched(int h1, int a1, int d1, int h2, int a2, int d2) {
    if (abs(h1 - h2) > 10 || abs(a1 - a2) > 5 || d1 != d2) {
        return false;
    }
    return true;
}

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> men(m, vector<int>(3));
    vector<vector<int>> women(n, vector<int>(3));

    for (int i = 0; i < m; ++i) {
        cin >> men[i][0] >> men[i][1] >> men[i][2];
    }

    for (int i = 0; i < n; ++i) {
        cin >> women[i][0] >> women[i][1] >> women[i][2];
    }

    int s = 0, t = m + n + 1;
    vector<vector<int>> graph(m + n + 2, vector<int>(m + n + 2, 0));

    for (int i = 1; i <= m; ++i) {
        graph[s][i] = 1;
    }

    for (int i = 1; i <= n; ++i) {
        graph[m + i][t] = 1;
    }

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matched(men[i][0], men[i][1], men[i][2], women[j][0], women[j][1], women[j][2])) {
                graph[i + 1][m + j + 1] = 1;
            }
        }
    }

    int maxMatches = 0;
    vector<int> parent(t + 1);

    while (true) {
        fill(parent.begin(), parent.end(), -1);
        vector<bool> visited(t + 1, false);
        int path = INT_MAX;

        queue<int> q;
        q.push(s);
        visited[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v = 1; v <= t; ++v) {
                if (!visited[v] && graph[u][v] > 0) {
                    q.push(v);
                    visited[v] = true;
                    parent[v] = u;
                    path = min(path, graph[u][v]);
                }
            }
        }

        if (parent[t] == -1) {
            break;
        }

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            graph[u][v] -= path;
            graph[v][u] += path;
        }

        maxMatches += path;
    }

    cout << maxMatches << endl;

    for (int i = 0; i < maxMatches; ++i) {
        int u = t, v = s;
        while (u != v) {
            u = parent[u];
        }

        int man = men[parent[t] - 1][2];
        int woman = women[parent[s] - m - 1][2];

        cout << "Man " << man << " - Woman " << woman << endl;
    }

    return 0;
}
