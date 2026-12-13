// Lab 1(b): Generating Combinatorial Objects (Subsets, Permutations, Combinations)

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;

void genSubsets(const vector<int>& arr, int idx, vector<int>& curr, long long& count) {
    if (idx == (int)arr.size()) {
        count++;
        return;
    }
    curr.push_back(arr[idx]);
    genSubsets(arr, idx + 1, curr, count);
    curr.pop_back();
    genSubsets(arr, idx + 1, curr, count);
}

void genPermutations(vector<int>& arr, int l, long long& count) {
    if (l == (int)arr.size()) {
        count++;
        return;
    }
    for (int i = l; i < (int)arr.size(); i++) {
        swap(arr[l], arr[i]);
        genPermutations(arr, l + 1, count);
        swap(arr[l], arr[i]);
    }
}

void genCombinations(const vector<int>& arr, int idx, int r, vector<int>& curr, long long& count) {
    if ((int)curr.size() == r) {
        count++;
        return;
    }
    for (int i = idx; i <= (int)arr.size() - (r - (int)curr.size()); i++) {
        curr.push_back(arr[i]);
        genCombinations(arr, i + 1, r, curr, count);
        curr.pop_back();
    }
}

void runCase(const string& label, int n, int r) {
    vector<int> arr(n), curr;
    for (int i = 0; i < n; i++) arr[i] = i + 1;
    long long subCnt = 0, permCnt = 0, combCnt = 0;

    genSubsets(arr, 0, curr, subCnt);
    genPermutations(arr, 0, permCnt);
    genCombinations(arr, 0, r, curr, combCnt);

    cout << label << " | n=" << n << ", r=" << r
         << " -> Subsets: " << subCnt
         << ", Perms: " << permCnt
         << ", Combs: " << combCnt << "\n";
}

int main() {
    cout << "=== Generating Combinatorial Objects Test Cases ===\n";
    // TC-01 (Normal): n = 4, r = 2 -> 16, 24, 6
    runCase("TC-01 (Normal)  ", 4, 2);
    // TC-02 (Boundary): n = 1, r = 1 -> 2, 1, 1
    runCase("TC-02 (Boundary)", 1, 1);
    // TC-03 (Special): n = 5, r = 0 -> 32, 120, 1
    runCase("TC-03 (Special) ", 5, 0);

    // --- Performance Benchmark ---
    cout << "\n=== Performance Benchmark ===\n";
    for (int n : {4, 6, 8, 10, 11}) {
        vector<int> arr(n), curr;
        for (int i = 0; i < n; i++) arr[i] = i + 1;
        long long subCnt = 0, permCnt = 0, combCnt = 0;

        auto t1 = chrono::high_resolution_clock::now();
        genSubsets(arr, 0, curr, subCnt);
        auto t2 = chrono::high_resolution_clock::now();
        genPermutations(arr, 0, permCnt);
        auto t3 = chrono::high_resolution_clock::now();
        genCombinations(arr, 0, n / 2, curr, combCnt);
        auto t4 = chrono::high_resolution_clock::now();

        cout << "n=" << n
             << " | Subsets(" << subCnt << "): " << chrono::duration<double, milli>(t2 - t1).count() << " ms"
             << " | Perms(" << permCnt << "): " << chrono::duration<double, milli>(t3 - t2).count() << " ms"
             << " | Combs(" << combCnt << "): " << chrono::duration<double, milli>(t4 - t3).count() << " ms\n";
    }
    return 0;
}
