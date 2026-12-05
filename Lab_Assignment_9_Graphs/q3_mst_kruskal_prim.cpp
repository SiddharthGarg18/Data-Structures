#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct Edge {
    int u;
    int v;
    long long weight;
};

class DisjointSet {
public:
    explicit DisjointSet(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int findSet(int x) {
        if (parent[x] != x) {
            parent[x] = findSet(parent[x]);
        }
        return parent[x];
    }

    bool unite(int a, int b) {
        int rootA = findSet(a);
        int rootB = findSet(b);
        if (rootA == rootB) {
            return false;
        }
        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        } else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        } else {
            parent[rootB] = rootA;
            ++rank[rootA];
        }
        return true;
    }

private:
    vector<int> parent;
    vector<int> rank;
};

void printMstResult(const string& algorithmName, int vertices,
                    const vector<Edge>& mstEdges, long long totalWeight) {
    cout << "\n--- " << algorithmName << " ---\n";
    if (static_cast<int>(mstEdges.size()) != vertices - 1) {
        cout << "Graph is disconnected; a spanning tree covering all vertices does not exist.\n";
        return;
    }

    cout << "Edges in MST:\n";
    for (const Edge& e : mstEdges) {
        cout << e.u << " - " << e.v << " (weight: " << e.weight << ")\n";
    }
    cout << "Total MST weight: " << totalWeight << "\n";
}

void kruskalMst(int vertices, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });

    DisjointSet dsu(vertices);
    vector<Edge> mstEdges;
    long long totalWeight = 0;

    for (const Edge& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mstEdges.push_back(e);
            totalWeight += e.weight;
            if (static_cast<int>(mstEdges.size()) == vertices - 1) {
                break;
            }
        }
    }

    printMstResult("Kruskal's MST", vertices, mstEdges, totalWeight);
}

void primMst(int vertices, const vector<vector<pair<int, long long>>>& adj) {
    const long long INF = numeric_limits<long long>::max();
    vector<long long> minKey(vertices, INF);
    vector<int> parent(vertices, -1);
    vector<bool> inMst(vertices, false);

    typedef pair<long long, int> QueueNode;
    priority_queue<QueueNode, vector<QueueNode>, greater<QueueNode>> pq;

    minKey[0] = 0;
    pq.push(make_pair(0LL, 0));

    vector<Edge> mstEdges;
    long long totalWeight = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        long long w = pq.top().first;
        pq.pop();

        if (inMst[u]) {
            continue;
        }
        inMst[u] = true;
        totalWeight += w;

        if (parent[u] != -1) {
            mstEdges.push_back({parent[u], u, w});
        }

        for (const auto& neighbor : adj[u]) {
            int v = neighbor.first;
            long long edgeWeight = neighbor.second;
            if (!inMst[v] && edgeWeight < minKey[v]) {
                minKey[v] = edgeWeight;
                parent[v] = u;
                pq.push(make_pair(edgeWeight, v));
            }
        }
    }

    printMstResult("Prim's MST", vertices, mstEdges, totalWeight);
}

int main() {
    int vertices = 0;
    int edgeCount = 0;

    cout << "Enter number of vertices (V) and edges (E): ";
    if (!(cin >> vertices >> edgeCount) || vertices <= 0 || edgeCount < 0) {
        cout << "Error: Invalid number of vertices or edges.\n";
        return 1;
    }

    vector<Edge> edges;
    edges.reserve(edgeCount);
    vector<vector<pair<int, long long>>> adj(vertices);

    cout << "Enter " << edgeCount << " undirected weighted edges (u v w) [0.."
         << vertices - 1 << "]:\n";
    for (int i = 0; i < edgeCount; ++i) {
        int u = 0;
        int v = 0;
        long long w = 0;
        if (!(cin >> u >> v >> w) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cout << "Error: Invalid edge input.\n";
            return 1;
        }
        edges.push_back({u, v, w});
        if (u != v) {
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }
    }

    kruskalMst(vertices, edges);
    primMst(vertices, adj);
    return 0;
}
