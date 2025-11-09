#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<vector<int>>& graph, vector<bool>& visited, int source, int sink, vector<int>& parent) {
    fill(visited.begin(), visited.end(), false);
    stack<int> st;
    st.push(source);
    visited[source] = true;
    parent[source] = -1;

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        for (int v = 0; v < graph.size(); v++) {
            if (!visited[v] && graph[u][v] > 0) {
                st.push(v);
                parent[v] = u;
                visited[v] = true;
            }
        }
    }

    return visited[sink];
}

pair<vector<int>, int> fordfulkerson(vector<vector<int>>& graph, int source, int sink) {
    
    vector<int> parent(graph.size());
    vector<bool> visited(graph.size());

    vector<int> flowin(graph.size(), 0); 
     
    int max = 0;
    while (dfs(graph, visited, source, sink, parent)) {
        int path = INT_MAX;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            path = min(path, graph[u][v]);
        }

        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            graph[u][v] -= path;
            graph[v][u] += path;
            flowin[v] += path; 
        }

        max += path;
    }

    
    vector<int> mincuts;
    for (int i = 0; i < visited.size(); ++i) {
        if (visited[i]) mincuts.push_back(i);
    }

    return make_pair(mincuts, max);
}

int main() {
    int N, M;
    cin >> N >> M;

    vector<vector<int>> graph(N, vector<int>(N, 0));
    for (int i = 0; i < M; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        graph[u - 1][v - 1] = c;
    }

    int source, sink;
    cin >> source >> sink;
    source--;
    sink--;

    pair<vector<int>, int> mincuts = fordfulkerson(graph, source, sink);

    cout << "[ {";
    for (int node : mincuts.first) {
        cout << node + 1 << ", "; 
    }
    cout << "} , {";

    
    for (int i = 0; i < N; ++i) {
        if (!count(mincuts.first.begin(), mincuts.first.end(), i)) {
            cout << i + 1 << ", "; 
        }
    }
    cout << "} ]" << endl;

    cout << mincuts.second << endl;

    return 0;
}
