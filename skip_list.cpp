// Lab 2: Skip Lists (Insert, Search, Delete vs. Red-Black Tree std::set)

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <set>
#include <chrono>
using namespace std;

struct Node {
    int key;
    vector<Node*> forward;
    Node(int k, int level) : key(k), forward(level + 1, nullptr) {}
};

class SkipList {
    int maxLevel;
    float p;
    int level;
    Node* header;

    int randomLevel() {
        int lvl = 0;
        while (((float)rand() / RAND_MAX) < p && lvl < maxLevel) lvl++;
        return lvl;
    }

public:
    SkipList(int maxLvl = 16, float prob = 0.5) : maxLevel(maxLvl), p(prob), level(0) {
        header = new Node(-1, maxLevel);
    }

    void insert(int key) {
        vector<Node*> update(maxLevel + 1);
        Node* curr = header;
        for (int i = level; i >= 0; i--) {
            while (curr->forward[i] && curr->forward[i]->key < key)
                curr = curr->forward[i];
            update[i] = curr;
        }
        curr = curr->forward[0];
        if (!curr || curr->key != key) {
            int rLvl = randomLevel();
            if (rLvl > level) {
                for (int i = level + 1; i <= rLvl; i++) update[i] = header;
                level = rLvl;
            }
            Node* n = new Node(key, rLvl);
            for (int i = 0; i <= rLvl; i++) {
                n->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = n;
            }
        }
    }

    bool search(int key) {
        Node* curr = header;
        for (int i = level; i >= 0; i--) {
            while (curr->forward[i] && curr->forward[i]->key < key)
                curr = curr->forward[i];
        }
        curr = curr->forward[0];
        return curr && curr->key == key;
    }

    void erase(int key) {
        vector<Node*> update(maxLevel + 1);
        Node* curr = header;
        for (int i = level; i >= 0; i--) {
            while (curr->forward[i] && curr->forward[i]->key < key)
                curr = curr->forward[i];
            update[i] = curr;
        }
        curr = curr->forward[0];
        if (curr && curr->key == key) {
            for (int i = 0; i <= level; i++) {
                if (update[i]->forward[i] != curr) break;
                update[i]->forward[i] = curr->forward[i];
            }
            delete curr;
            while (level > 0 && !header->forward[level]) level--;
        }
    }
};

int main() {
    srand(42);
    cout << boolalpha;

    cout << "=== Skip List Test Cases ===\n";
    // TC-01 (Normal): Insert 10, 20, 30, Search 20 -> true
    SkipList testList;
    testList.insert(10);
    testList.insert(20);
    testList.insert(30);
    cout << "TC-01 (Normal)   | Insert 10, 20, 30, Search 20 -> " << testList.search(20) << "\n";

    // TC-02 (Boundary): Search 5 on empty Skip List -> false
    SkipList emptyList;
    cout << "TC-02 (Boundary) | Search 5 on empty Skip List -> " << emptyList.search(5) << "\n";

    // TC-03 (Special): Delete 20, then Search 20 -> false
    testList.erase(20);
    cout << "TC-03 (Special)  | Delete 20, then Search 20   -> " << testList.search(20) << "\n\n";

    // --- Performance Benchmark ---
    cout << "=== Performance Benchmark ===\n";
    for (int n : {1000, 5000, 10000, 50000}) {
        SkipList sl;
        set<int> rbt;

        auto t1 = chrono::high_resolution_clock::now();
        for (int i = 0; i < n; i++) sl.insert(i);
        for (int i = 0; i < n; i++) sl.search(i);
        auto t2 = chrono::high_resolution_clock::now();
        for (int i = 0; i < n; i++) rbt.insert(i);
        for (int i = 0; i < n; i++) rbt.find(i);
        auto t3 = chrono::high_resolution_clock::now();

        cout << "n=" << n
             << " | SkipList: " << chrono::duration<double, milli>(t2 - t1).count() << " ms"
             << " | Red-Black Tree (std::set): " << chrono::duration<double, milli>(t3 - t2).count() << " ms\n";
    }
    return 0;
}
