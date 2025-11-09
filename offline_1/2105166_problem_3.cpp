#include<bits/stdc++.h>

using namespace std;

class Edge {
    public:
    int parent, child, weight,count=0;

    bool operator==(Edge& a) {
        return parent == a.parent && child == a.child && weight == a.weight;
    }
};

class Graph {
    public:
    int V, E;
    vector<Edge> edges;
    Graph(){}
    Graph(int a, int b){
        V=a;
        E=b;
    }
    
};

class Subsets {
    public: 
    vector<int> parent, priority;

    Subsets(int n) {
        parent.resize(n);
        priority.resize(n, 0);
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }

    int find(int u) {
        if (u != parent[u])
            parent[u] = find(parent[u]);
        return parent[u];
    }

    void addthem(int a, int b) {
        int X = find(a);
        int Y = find(b);

        if (priority[X] < priority[Y])
            parent[X] = Y;
        else if (priority[X] > priority[Y])
            parent[Y] = X;
        else {
            parent[Y] = X;
            priority[X]++;
        }
    }
};

bool isCycle(Graph& graph, vector<int>& edes) {
    Subsets subsets(graph.V);
    for (int i = 0; i < edes.size(); ++i) {
        int parent = graph.edges[edes[i]].parent;
        int child = graph.edges[edes[i]].child;

        int x = subsets.find(parent);
        int y = subsets.find(child);

        if (x == y)
            return true;

        subsets.addthem(x, y);
    }
    return false;
}

bool compare(Edge& a, Edge& b) {
    return a.weight < b.weight;
}
void printEdges(vector<vector<Edge>>& saves) {
    for (int i = 0; i < saves.size(); ++i) {
        cout << "MST " << i + 1 << " : [";
        for (int j = 0; j < saves[i].size(); ++j) {
            cout << "[" << saves[i][j].parent << ", "
                 << saves[i][j].child << ", "
                 << saves[i][j].weight << "]";
            if (j != saves[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }
}
vector<vector<Edge>> allMST(Graph& graph) {
   // sort(graph.edges.begin(), graph.edges.end(), compare);
    vector<vector<Edge>>saves;
    int V = graph.V;
    int E = graph.E;

    int count = 0;
    vector<int> result;
    int cost = INT_MAX;

    
    for (int i = 0; i < (1<<E); ++i) {
        result.clear();
        vector<Edge>temp;
        for (int j = 0; j < E; ++j) {
            if (i & (1 << j)) {
                result.push_back(j);
            }
        }
       
        if (result.size() == V - 1 && !isCycle(graph, result)) {
            int tost = 0;
            for (int k = 0; k < result.size(); ++k) {
                tost += graph.edges[result[k]].weight;
            }
            if (tost < cost) {
                cost = tost;
                count= 0;
            }
            if (tost == cost) {
                count++;
                for (int k = 0; k < result.size(); ++k) {
                      Edge e;
                         e.parent = graph.edges[result[k]].parent;
                         e.child = graph.edges[result[k]].child;
                        e.weight = graph.edges[result[k]].weight;
                        
                        
                        temp.push_back(e);
            }
            saves.push_back(temp);
        }
        
    }
    }
    return saves;
}
int main() {
    int V, E;
    cin >> V >> E;

    Graph graph(V, E); 
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        Edge e;
        e.parent = u;
        e.child = v;
        e.weight = w;
        graph.edges.push_back(e);
    }

    vector<vector<Edge>> saves = allMST(graph);
    int max=-1;
    for (int i = 0; i < graph.edges.size(); i++) {
        for (int j = 0; j < saves.size(); j++) {
            for (Edge& e : saves[j]) {
                if (e == graph.edges[i]) {
                    graph.edges[i].count++;
                }
            }
        }
        if(graph.edges[i].count>max)max=graph.edges[i].count;
    }

    vector<int>cric;
    vector<int>pric;
   for (int i = 0; i < graph.edges.size(); i++){
        if (graph.edges[i].count == max) {
            cric.push_back(i);
        } else if (graph.edges[i].count<max && graph.edges[i].count>0) {
            pric.push_back(i);
        }
    }
 cout << "Critical Edges:[";
    if (!cric.empty()) {
        for (int i = 0; i < cric.size() - 1; i++) {
            cout << cric[i] << ",";
        }
        cout << cric.back();
    }
    cout << "]" << endl;

    cout << "Pseudo Critical Edges:[";
    if (!pric.empty()) {
        for (int i = 0; i < pric.size() - 1; i++) {
            cout << pric[i] << ",";
        }
        cout << pric.back();
    }
    cout << "]" << endl;
  //  printEdges(saves);
    return 0;
}