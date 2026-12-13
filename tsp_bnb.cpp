// Lab 4: Traveling Salesperson Problem (TSP) via Branch-and-Bound vs. Brute Force

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <chrono>
using namespace std;

int tspBruteForce(const vector<vector<int>>& dist) {
    int n = dist.size();
    vector<int> nodes;
    for (int i = 1; i < n; i++) nodes.push_back(i);
    int best = INT_MAX;
    do {
        int curr = 0, prev = 0;
        for (int nxt : nodes) {
            curr += dist[prev][nxt];
            prev = nxt;
        }
        curr += dist[prev][0];
        best = min(best, curr);
    } while (next_permutation(nodes.begin(), nodes.end()));
    return best;
}

class TSPBranchAndBound {
    int n, bestCost;
    vector<vector<int>> dist;
    vector<int> min1, min2;

    void dfs(int level, int currCost, int currBound, int currCity, vector<bool>& visited) {
        if (level == n) {
            if (dist[currCity][0] != 0)
                bestCost = min(bestCost, currCost + dist[currCity][0]);
            return;
        }
        for (int nxt = 0; nxt < n; nxt++) {
            if (!visited[nxt] && dist[currCity][nxt] != 0) {
                int tempBound = currBound;
                int newCost = currCost + dist[currCity][nxt];

                int reduction = (level == 1)
                    ? ((min1[currCity] + min1[nxt]) / 2)
                    : ((min2[currCity] + min1[nxt]) / 2);
                int newBound = tempBound - reduction;

                if (newBound + newCost < bestCost) {
                    visited[nxt] = true;
                    dfs(level + 1, newCost, newBound, nxt, visited);
                    visited[nxt] = false;
                }
            }
        }
    }

public:
    int solve(const vector<vector<int>>& graph) {
        dist = graph;
        n = dist.size();
        bestCost = INT_MAX;
        min1.assign(n, INT_MAX);
        min2.assign(n, INT_MAX);

        int initBound = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                if (dist[i][j] <= min1[i]) {
                    min2[i] = min1[i];
                    min1[i] = dist[i][j];
                } else if (dist[i][j] < min2[i]) {
                    min2[i] = dist[i][j];
                }
            }
            initBound += (min1[i] + min2[i]);
        }
        initBound = (initBound + 1) / 2;

        vector<bool> visited(n, false);
        visited[0] = true;
        dfs(1, 0, initBound, 0, visited);
        return bestCost;
    }
};

int main() {
    TSPBranchAndBound bnb;

    cout << "=== TSP Branch-and-Bound Test Cases ===\n";

    // TC-01 (Normal): Standard 4-city symmetric matrix -> Optimal Cost: 80
    vector<vector<int>> tc1 = {
        { 0, 10, 15, 20},
        {10,  0, 35, 25},
        {15, 35,  0, 30},
        {20, 25, 30,  0}
    };
    cout << "TC-01 (Normal)   | 4-city symmetric matrix          -> "
         << bnb.solve(tc1) << "\n";

    // TC-02 (Boundary): 2-city graph with edges 0 <-> 1 of weight 12 -> Optimal Cost: 24
    vector<vector<int>> tc2 = {
        { 0, 12},
        {12,  0}
    };
    cout << "TC-02 (Boundary) | 2-city graph (weight 12)         -> "
         << bnb.solve(tc2) << "\n";

    // TC-03 (Special): Uniform complete graph (n = 5, all weights 10) -> Optimal Cost: 50
    vector<vector<int>> tc3(5, vector<int>(5, 10));
    for (int i = 0; i < 5; i++) tc3[i][i] = 0;
    cout << "TC-03 (Special)  | Uniform 5-city graph (weight 10) -> "
         << bnb.solve(tc3) << "\n\n";

    // --- Performance Benchmark ---
    cout << "=== Performance Benchmark ===\n";
    for (int n : {6, 8, 10, 11}) {
        vector<vector<int>> g(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j) g[i][j] = ((i * 7 + j * 13) % 40) + 5;

        auto t1 = chrono::high_resolution_clock::now();
        int ans1 = tspBruteForce(g);
        auto t2 = chrono::high_resolution_clock::now();
        int ans2 = bnb.solve(g);
        auto t3 = chrono::high_resolution_clock::now();

        cout << "n=" << n << " | Cost=" << ans2
             << " | BruteForce: " << chrono::duration<double, milli>(t2 - t1).count() << " ms"
             << " | Branch&Bound: " << chrono::duration<double, milli>(t3 - t2).count() << " ms\n";
    }
    return 0;
}
