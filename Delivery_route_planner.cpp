#include <bits/stdc++.h>
using namespace std;

const int INF = INT_MAX;

void dijkstra(int source,
              vector<vector<int>> &G,
              vector<vector<int>> &Cost,
              vector<int> &Dis,
              vector<int> &Parent,
              vector<int> &Color) {

    queue<int> Q;

    Dis[source] = 0;
    Q.push(source);
    Color[source] = 0;

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        for (int i = 0; i < G[u].size(); i++) {
            int v = G[u][i];

            if (Dis[u] != INF && Dis[u] + Cost[u][v] < Dis[v]) {
                Dis[v] = Dis[u] + Cost[u][v];
                Parent[v] = u;

                if (Color[v] != 0) {
                    Q.push(v);
                    Color[v] = 0;
                }
            }
        }

        Color[u] = 1;
    }
}

void printPath(int v, vector<int> &Parent) {
    if (v == -1) return;

    printPath(Parent[v], Parent);

    if (Parent[v] != -1) cout << " -> ";
    cout << v;
}

int main() {
    int nodes, edges;
    int source = 0;

    cout << "Enter number of customers and roads: ";
    cin >> nodes >> edges;

    vector<vector<int>> G(nodes + 1);
    vector<vector<int>> Cost(nodes + 1, vector<int>(nodes + 1, INF));

    vector<int> Dis(nodes + 1, INF);
    vector<int> Parent(nodes + 1, -1);
    vector<int> Color(nodes + 1, -1);

    cout << "Enter edges (u v w):\n";

    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        G[u].push_back(v);
        G[v].push_back(u);

        Cost[u][v] = w;
        Cost[v][u] = w;
    }

    dijkstra(source, G, Cost, Dis, Parent, Color);

    cout << "\nDelivery Results: \n\n";

    for (int i = 1; i <= nodes; i++) {
        if (Dis[i] == INF) {
            cout << "Customer " << i << ": Not reachable\n";
        } else {
            cout << "Customer " << i
                 << ": Minimum Distance = " << Dis[i]
                 << ", Path = ";

            printPath(i, Parent);
            cout << "\n";
        }
    }

    return 0;
}
