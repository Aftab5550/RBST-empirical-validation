#include <iostream>
#include <vector>
#include <random>
#include <fstream>
#include <algorithm>
#include "RBST.h"
#include "BST.h"

using namespace std;

int main() {
    int N = 5000;
    int M = 50000000;
    int track_interval = 10000;

    ofstream outfile("results/phase3_eppinger_long.csv");
    outfile << "Iterations,RBST_IPL,BST_IPL\n";

    RBST<int> rbst;
    BST<int> bst;

    vector<int> active_keys;
    random_device rd;
    mt19937 g(rd());
    uniform_int_distribution<int> dist(1, 10000000);

    while (active_keys.size() < (size_t)N) {
        int key = dist(g);
        if (find(active_keys.begin(), active_keys.end(), key) == active_keys.end()) {
            active_keys.push_back(key);
            rbst.insert(key);
            bst.insert(key);
        }
    }

    outfile << "0," << rbst.getIPL() << "," << bst.getIPL() << "\n";

    for (int i = 1; i <= M; ++i) {
        uniform_int_distribution<int> index_dist(0, active_keys.size() - 1);
        int del_idx = index_dist(g);
        int key_to_delete = active_keys[del_idx];

        rbst.remove(key_to_delete);
        bst.remove(key_to_delete);

        int new_key;
        while (true) {
            new_key = dist(g);
            if (find(active_keys.begin(), active_keys.end(), new_key) == active_keys.end()) {
                break;
            }
        }

        active_keys[del_idx] = new_key;
        rbst.insert(new_key);
        bst.insert(new_key);

        if (i % track_interval == 0) {
            outfile << i << "," << rbst.getIPL() << "," << bst.getIPL() << "\n";
            cout << "Completed " << i << " insertion/deletion pairs...\n";
        }
    }

    outfile.close();
    return 0;
}