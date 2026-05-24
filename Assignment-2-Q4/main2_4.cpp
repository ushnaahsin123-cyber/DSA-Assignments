#include <iostream>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include "bst.h"
using namespace std;
using namespace chrono;

int main() {
    srand((unsigned)time(nullptr));

    const int SETS = 5;
    const int COUNT = 100;

    double insertTimes[SETS];
    double traverseTimes[SETS];

    for (int s = 0; s < SETS; s++) {

        int nums[COUNT];
        for (int i = 0; i < COUNT; i++)
            nums[i] = rand() % 10000;

        BST tree;

        auto t1 = high_resolution_clock::now();
        for (int i = 0; i < COUNT; i++)
            tree.insert(nums[i]);
        auto t2 = high_resolution_clock::now();
        insertTimes[s] = duration<double, micro>(t2 - t1).count();

        streambuf* oldBuf = cout.rdbuf(nullptr);
        auto t3 = high_resolution_clock::now();
        tree.inorder();
        auto t4 = high_resolution_clock::now();
        cout.rdbuf(oldBuf); 

        traverseTimes[s] = duration<double, micro>(t4 - t3).count();
    }


    double avgInsert = 0, avgTraverse = 0;
    for (int s = 0; s < SETS; s++) { avgInsert += insertTimes[s]; avgTraverse += traverseTimes[s]; }
    avgInsert /= SETS;
    avgTraverse /= SETS;

    cout << fixed << setprecision(4);
    cout << "\n+-------+---------------------+---------------------------+\n";
    cout << "| Set # | Time for Insertions | Time for Inorder Traversal|\n";
    cout << "|       |     (microseconds)  |       (microseconds)      |\n";
    cout << "+-------+---------------------+---------------------------+\n";
    for (int s = 0; s < SETS; s++) {
        cout << "|   " << s + 1 << "   |"
            << setw(20) << insertTimes[s] << " |"
            << setw(26) << traverseTimes[s] << " |\n";
    }
    cout << "+-------+---------------------+---------------------------+\n";
    cout << "| Avg   |"
        << setw(20) << avgInsert << " |"
        << setw(26) << avgTraverse << " |\n";
    cout << "+-------+---------------------+---------------------------+\n";

    return 0;
}