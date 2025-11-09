#include <bits/stdc++.h>
using namespace std;

class Edge {
public:
    int source, dest, weight;
};

vector<int> doingbellman(vector<Edge>& edges, int V, int E, int source) {
    vector<int> dist(V, INT_MAX);
    dist[source] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].source;
            int v = edges[j].dest;
            int weight = edges[j].weight;

            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
            }
        }
    }
    return dist;
}
bool isnegcycle(vector<Edge>& edges, int V, int E, int source) {
    vector<int> dist(V, INT_MAX);
    dist[source] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].source;
            int v = edges[j].dest;
            int weight = edges[j].weight;

            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
            }
        }
    }

    
    for (int j = 0; j < E; j++) {
        int u = edges[j].source;
        int v = edges[j].dest;
        int weight = edges[j].weight;

        if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
            return true; 
        }
    }
    return false;
}
pair<int, int> getoptimalweight(vector<Edge>& edges, int V, int E, int A, int B, int L, int H, int S, int D) {
    vector<int> dist = doingbellman(edges, V, E, S);

    int mindist = dist[D];
    int optimal = INT_MAX;
    

    for (int weight = L; weight <= H; weight++) {
        vector<Edge> nedges = edges;
        nedges.push_back({A, B, weight});
        if(!isnegcycle(nedges,V+1,E+1,S)){
        vector<int> updist = doingbellman(nedges, V+1, E + 1, S);
       
        if (updist[D] < mindist) {
            mindist = updist[D];
            optimal = weight;
        }
    }
    }
    
    return make_pair(optimal, mindist);
}

int main() {
    int N, M;
    cin >> N >> M;

    vector<Edge> graph(M);
    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[i].source=u;
        graph[i].dest=v;
        graph[i].weight=w;
    }

    int A, B, L, H, S, D;
    cin >> A >> B >> L >> H >> S >> D;

    pair<int, int> result = getoptimalweight(graph, N, M, A, B, L, H, S, D);

    if ((result.first <L) ||(result.first>H)) {
        cout<<result.first<<endl;
        cout << "impossible\n";
    } else {
        cout << result.first << " " << result.second << "\n";
    }

    return 0;
}
