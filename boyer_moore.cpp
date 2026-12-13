// Lab 3: Boyer-Moore Pattern Matching vs. Brute-Force Search

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
using namespace std;

vector<int> bruteForceSearch(const string& T, const string& P, long long& comps) {
    vector<int> matches;
    int n = T.size(), m = P.size();
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m) {
            comps++;
            if (T[i + j] != P[j]) break;
            j++;
        }
        if (j == m) matches.push_back(i);
    }
    return matches;
}

vector<int> boyerMooreSearch(const string& T, const string& P, long long& comps) {
    vector<int> matches;
    int n = T.size(), m = P.size();
    if (m == 0 || m > n) return matches;

    vector<int> badChar(256, -1);
    for (int i = 0; i < m; i++) badChar[(unsigned char)P[i]] = i;

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0) {
            comps++;
            if (P[j] != T[s + j]) break;
            j--;
        }
        if (j < 0) {
            matches.push_back(s);
            s += (s + m < n) ? m - badChar[(unsigned char)T[s + m]] : 1;
        } else {
            s += max(1, j - badChar[(unsigned char)T[s + j]]);
        }
    }
    return matches;
}

void printMatches(const vector<int>& matches) {
    cout << "[";
    for (size_t i = 0; i < matches.size(); i++) {
        cout << matches[i] << (i + 1 < matches.size() ? ", " : "");
    }
    cout << "]";
}

int main() {
    cout << "=== Boyer-Moore Pattern Matching Test Cases ===\n";

    vector<pair<string, pair<string, string>>> testCases = {
        {"TC-01 (Normal)  ", {"BIGDATAANALYSISDATA", "DATA"}},
        {"TC-02 (Boundary)", {"HELLO", "HELLO"}},
        {"TC-03 (Special) ", {"ABCDEFG", "XYZ"}}
    };

    for (const auto& tc : testCases) {
        long long bfComps = 0, bmComps = 0;
        const string& T = tc.second.first;
        const string& P = tc.second.second;

        bruteForceSearch(T, P, bfComps);
        vector<int> bmRes = boyerMooreSearch(T, P, bmComps);

        cout << tc.first << " | T=\"" << T << "\", P=\"" << P << "\" -> ";
        printMatches(bmRes);
        cout << " (BM Comps: " << bmComps << ", BF Comps: " << bfComps << ")\n";
    }

    // --- Performance Benchmark ---
    cout << "\n=== Performance Benchmark ===\n";
    for (int n : {10000, 50000, 200000, 1000000}) {
        string T(n, 'A');
        for (int i = 0; i < n; i += 7) T[i] = 'B';
        string P = "XYZABCDE";
        T.replace(n - 20, P.size(), P);

        long long bfComps = 0, bmComps = 0;
        auto t1 = chrono::high_resolution_clock::now();
        bruteForceSearch(T, P, bfComps);
        auto t2 = chrono::high_resolution_clock::now();
        boyerMooreSearch(T, P, bmComps);
        auto t3 = chrono::high_resolution_clock::now();

        cout << "n=" << n
             << " | BF: " << chrono::duration<double, milli>(t2 - t1).count() << " ms (" << bfComps << " comps)"
             << " | BM: " << chrono::duration<double, milli>(t3 - t2).count() << " ms (" << bmComps << " comps)\n";
    }
    return 0;
}
