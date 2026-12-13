// Lab 1(c): Topological Sorting using DFS (with Cycle Detection)

#include <iostream>
#include <vector>
#include <stack>
#include <chrono>
using namespace std;

// Uses 3-state coloring: 0 = unvisited, 1 = visiting (in recursion stack), 2 = visited
bool dfsTopo(int u, const vector<vector<int>>& adj, vector<int>& state, stack<int>& st) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return false; // Directed cycle detected
        if (state[v] == 0) {
            if (!dfsTopo(v, adj, state, st)) return false;
        }
    }
    state[u] = 2;
    st.push(u);
    return true;
}

vector<int> topologicalSortDFS(int V, const vector<vector<int>>& adj) {
    vector<int> state(V, 0);
    stack<int> st;
    for (int i = 0; i < V; i++) {
        if (state[i] == 0) {
            if (!dfsTopo(i, adj, state, st)) {
                return {}; // Return empty vector if cycle exists
            }
        }
    }
    vector<int> order;
    while (!st.empty()) {
        order.push_back(st.top());
        st.pop();
    }
    return order;
}

void printOrder(const vector<int>& order) {
    if (order.empty()) {
        cout << "Empty (Cycle detected)";
        return;
    }
    for (size_t i = 0; i < order.size(); i++) {
        cout << order[i] << (i + 1 < order.size() ? " " : "");
    }
}

int main() {
    cout << "=== Topological Sorting (DFS) Test Cases ===\n";

    // TC-01 (Normal): 6-vertex DAG (5->2, 5->0, 4->0, 4->1, 2->3, 3->1) -> 5 4 2 3 1 0
    vector<vector<int>> g1(6);
    g1[5].push_back(2); g1[5].push_back(0);
    g1[4].push_back(0); g1[4].push_back(1);
    g1[2].push_back(3); g1[3].push_back(1);
    cout << "TC-01 (Normal)   | 6-vertex DAG      -> ";
    printOrder(topologicalSortDFS(6, g1));
    cout << "\n";

    // TC-02 (Boundary): Single vertex V=1, E=0 -> 0
    vector<vector<int>> g2(1);
    cout << "TC-02 (Boundary) | Single vertex V=1 -> ";
    printOrder(topologicalSortDFS(1, g2));
    cout << "\n";

    // TC-03 (Special): Graph with cycle 0->1, 1->2, 2->0 -> Empty (Cycle detected)
    vector<vector<int>> g3(3);
    g3[0].push_back(1); g3[1].push_back(2); g3[2].push_back(0);
    cout << "TC-03 (Special)  | Cyclic graph V=3  -> ";
    printOrder(topologicalSortDFS(3, g3));
    cout << "\n\n";

    // --- Performance Benchmark ---
    cout << "=== Performance Benchmark ===\n";
    for (int V : {1000, 5000, 10000, 50000}) {
        vector<vector<int>> adj(V);
        long long E = 0;
        for (int u = 0; u < V; u++) {
            for (int step = 1; step <= 3; step++) {
                if (u + step < V) {
                    adj[u].push_back(u + step);
                    E++;
                }
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        vector<int> res = topologicalSortDFS(V, adj);
        auto t2 = chrono::high_resolution_clock::now();

        cout << "V=" << V << " | E=" << E
             << " | Execution Time: " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";
    }
    return 0;
}
