#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <fstream>
#include "RBST.h"
#include "BST.h"

using namespace std;

int main() {
    int M = 50;
    vector<int> n_values = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};
    
    ofstream outfile("results/phase1_ipl.csv");
    outfile << "n,RBST_Inc_Avg,RBST_Inc_Max,RBST_Dec_Avg,RBST_Dec_Max,RBST_Rand_Avg,RBST_Rand_Max,BST_Rand_Avg,BST_Rand_Max\n";

    random_device rd;
    mt19937 g(rd());

    for (int n : n_values) {
        long long total_rbst_inc = 0, max_rbst_inc = 0;
        long long total_rbst_dec = 0, max_rbst_dec = 0;
        long long total_rbst_rand = 0, max_rbst_rand = 0;
        long long total_bst_rand = 0, max_bst_rand = 0;

        for (int i = 0; i < M; ++i) {
            RBST<int> rbst_inc, rbst_dec, rbst_rand;
            BST<int> bst_rand;

            vector<int> keys(n);
            iota(keys.begin(), keys.end(), 1);

            for (int k : keys) {
                rbst_inc.insert(k);
            }

            for (int j = n; j >= 1; --j) {
                rbst_dec.insert(j);
            }

            shuffle(keys.begin(), keys.end(), g);
            for (int k : keys) {
                rbst_rand.insert(k);
                bst_rand.insert(k);
            }

            long long val_inc = rbst_inc.getIPL();
            long long val_dec = rbst_dec.getIPL();
            long long val_rand = rbst_rand.getIPL();
            long long val_bst = bst_rand.getIPL();

            total_rbst_inc += val_inc;
            if (val_inc > max_rbst_inc) max_rbst_inc = val_inc;

            total_rbst_dec += val_dec;
            if (val_dec > max_rbst_dec) max_rbst_dec = val_dec;

            total_rbst_rand += val_rand;
            if (val_rand > max_rbst_rand) max_rbst_rand = val_rand;

            total_bst_rand += val_bst;
            if (val_bst > max_bst_rand) max_bst_rand = val_bst;
        }

        outfile << n << ","
                << total_rbst_inc / M << "," << max_rbst_inc << ","
                << total_rbst_dec / M << "," << max_rbst_dec << ","
                << total_rbst_rand / M << "," << max_rbst_rand << ","
                << total_bst_rand / M << "," << max_bst_rand << "\n";
        
        cout << "Processed n = " << n << "\n";
    }

    outfile.close();
    return 0;
}