#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include "solver.h"
using namespace std;
using namespace FastSubsetSum;

//Benchmark declarations
bool pureDFS(const vector<int>& list, int target, int index);
bool pureDP(const vector<int>& list, int target);
bool pureMITM(const vector<int>& list, int target);

template<typename Func>
void runTest(const string& name, Func func) {
    auto start = chrono::high_resolution_clock::now();
    bool res = func();
    auto end = chrono::high_resolution_clock::now();
    auto ms = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "[" << name << "]\tResult: " << (res ? "TRUE" : "FALSE")
        << "\tTime: " << ms << " ms" << endl;
}

int main() {

    //Test 1: normal data
    cout << "=== Test 1: Fixed array (n=20, target=500) ===" << endl;
    vector<int> nums1 = { 15, 22, 8, 19, 3, 41, 50, 11, 7, 29, 33, 17, 5, 60, 42, 13, 25, 48, 9, 36 };
    int target1 = 500;

    runTest("Pure DFS ", [&]() { return pureDFS(nums1, target1, 0); });
    runTest("Pure DP  ", [&]() { return pureDP(nums1, target1); });
    runTest("Pure MITM", [&]() { return pureMITM(nums1, target1); });

    vector<int> copy1 = nums1;
    runTest("My Hybrid", [&]() { return solve(copy1, target1); });

    //Test 2: big dataset and small data
    cout << "\n=== Test 2: All ones (n=100, target=50) ===" << endl;
    vector<int> nums2(100, 1);
    int target2 = 50;
    runTest("Pure DFS ", [&]() { return pureDFS(nums2, target2, 0); });
    runTest("Pure DP  ", [&]() { return pureDP(nums2, target2); });

    vector<int> copy2 = nums2;
    runTest("My Hybrid", [&]() { return solve(copy2, target2); });

    //Test 3: big target and data but with same gcd
    cout << "\n=== Test 3: Big target, GCD reducible (n=50, target=500000) ===" << endl;
    vector<int> nums3(50, 10000);
    int target3 = 500000;
    vector<int> copy3 = nums3;
    runTest("Pure DP  ", [&]() { return pureDP(nums3, target3); });
    runTest("My Hybrid", [&]() { return solve(copy3, target3); });
    cout << endl;

    //Test 4: big dataset, random numbers and big target.
    int n = 40;
    int target4 = 100001;
    vector<int> randNums_1(n);

    //Initializing random seed as the time now
    mt19937 gen(chrono::system_clock::now().time_since_epoch().count());

    //Set random range
    uniform_int_distribution<int> dist(1, 50000);

    //Generate random numbers and fill them in the vector 
    for (int i = 0; i < n; i++) {
        randNums_1[i] = dist(gen);
    }

    //Print generated numbers
    cout << "Generated 40 random numbers: ";
    for (int x : randNums_1) cout << x << " ";
    cout << "\n";

    cout << "\n=== Test 4: Big target, Big set and random numbers (n=40, target=500001) ===" << endl;
    runTest("Pure DFS ", [&]() { return pureDFS(randNums_1, target4, 0); });
    runTest("Pure DP  ", [&]() { return pureDP(randNums_1, target4); });
    runTest("Pure MITM", [&]() { return pureMITM(randNums_1, target4); });

    vector<int> copy4 = randNums_1;
    runTest("My Hybrid", [&]() { return solve(copy4, target4); });
    cout << endl;

    //Test 5: An unreachable case
    vector<int> randNums_2(40);
    uniform_int_distribution<int> dist4(1, 25000);
    for (int& x : randNums_2) x = dist4(gen) * 2;
    
    cout << "Generated 40 random even numbers: ";
    for (int x : randNums_2) cout << x << " ";
    cout << "\n";

    int target5 = 500001; 

    cout << "\n=== Test 5: Unreachable (all random even numbers, odd target)(n=40, target=500001) ===" << endl;
    //runTest("Pure DFS ", [&]() { return pureDFS(randNums_2, target5, 0); });
    runTest("Pure DP  ", [&]() { return pureDP(randNums_2, target5); });
    runTest("Pure MITM", [&]() { return pureMITM(randNums_2, target5); });

    vector<int> copy5 = randNums_2;
    runTest("My Hybrid", [&]() { return solve(copy5, target5); });

    return 0;
}

//1. Pure DFS
bool pureDFS(const vector<int>& list, int target, int index)
{
    //Base case
    if (target == 0)
        return true;
    if (target < 0 || index >= list.size())
        return false;

    //Exclusion/Inclusion model
    if (pureDFS(list, target - list[index], index + 1))
        return true;
    else return pureDFS(list, target, index + 1);
}

//2. Pure DP
bool pureDP(const vector<int>& list, int target)
{
    if (target == 0)
        return true;
    if (target < 0 || list.size() <= 0)
        return false;

    vector<int> sums(target + 1);
    sums[0] = 1;

    int len = list.size();

    for (int i = 0; i < len; i++)
    {
        if (list[i] == target)
            return true;
        if (list[i] > 0 && list[i] < target)
        {
            for (int j = target; j >= list[i]; j--)
            {
                if (sums[j - list[i]] == 1)
                {
                    sums[j] = 1;
                }
            }
            if (sums[target] == 1)
                return true;
        }
    }
    return false;
}

//3. Pure MITM
void generateSums(const vector<int>& list, vector<int>& sums, int start, int end, int res)
{
    //Base case
    if (start > end)
    {
        sums.push_back(res);
        return;
    }

    //Exclusion/Inclusion model
    generateSums(list, sums, start + 1, end, res);
    generateSums(list, sums, start + 1, end, res + list[start]);
}

bool pureMITM(const vector<int>& list, int target)
{
    int n = list.size() - 1;
    int mid = n / 2;
    vector<int> leftSum;
    vector<int> rightSum;

    generateSums(list, leftSum, 0, mid, 0);
    generateSums(list, rightSum, mid + 1, n, 0);

    sort(leftSum.begin(), leftSum.end());
    sort(rightSum.begin(), rightSum.end());

    //Using two pointers
    int i = 0; int j = rightSum.size() - 1;
    while (i < leftSum.size() && j >= 0)
    {
        int cur = leftSum[i] + rightSum[j];
        if (cur == target)
            return true;
        else if (cur < target)
            i++;
        else j--;
    }
    return false;
}
