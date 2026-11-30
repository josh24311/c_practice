/*
134. Gas Station

There are n gas stations along a circular route, where the amount of gas at the ith station is gas[i].

You have a car with an unlimited gas tank and it costs cost[i] of gas to travel from the ith station to its next (i + 1)th station. You begin the journey with an empty tank at one of the gas stations.

Given two integer arrays gas and cost, return the starting gas station's index if you can travel around the circuit 
once in the clockwise direction, otherwise return -1. If there exists a solution, it is guaranteed to be unique.


Example 1:

Input: gas = [1,2,3,4,5], cost = [3,4,5,1,2]
Output: 3
Explanation:
Start at station 3 (index 3) and fill up with 4 unit of gas. Your tank = 0 + 4 = 4
Travel to station 4. Your tank = 4 - 1 + 5 = 8
Travel to station 0. Your tank = 8 - 2 + 1 = 7
Travel to station 1. Your tank = 7 - 3 + 2 = 6
Travel to station 2. Your tank = 6 - 4 + 3 = 5
Travel to station 3. The cost is 5. Your gas is just enough to travel back to station 3.
Therefore, return 3 as the starting index.
Example 2:

Input: gas = [2,3,4], cost = [3,4,3]
Output: -1
Explanation:
You can't start at station 0 or 1, as there is not enough gas to travel to the next station.
Let's start at station 2 and fill up with 4 unit of gas. Your tank = 0 + 4 = 4
Travel to station 0. Your tank = 4 - 3 + 2 = 3
Travel to station 1. Your tank = 3 - 3 + 3 = 3
You cannot travel back to station 2, as it requires 4 unit of gas but you only have 3.
Therefore, you can't travel around the circuit once no matter where you start.
 

Constraints:

n == gas.length == cost.length
1 <= n <= 10^5
0 <= gas[i], cost[i] <= 10^4
The input is generated such that the answer is unique.
*/
#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <unordered_map>

using namespace std;

int cmp(const void* pa, const void* pb )// need include cstdlib
{
    const int *a = (int*)pa;
    const int *b = (int*)pb;
    if (*a > *b) 
        return 1;
    else if (*a < *b)
        return -1;

    return 0;
}

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        //想法一 暴力解: Time Limit Exceeded
        /*
        int cur_gas;
        int n = gas.size();
        for(int i = 0; i < n; i++) {
            cur_gas = gas[i];
            int tvl = 0;
            while(tvl < n) {
                if (cur_gas < cost[(i+tvl)%n]) {
                    break;
                }
                cur_gas -= cost[(i+tvl)%n];
                tvl++;
                cur_gas += gas[(i+tvl)%n];
            }
            if (tvl == n) {
                return i;
            }
        }
        return -1;
        */
        //想法二 , 紀錄start 出發到目前的油量tank, 動態修改起點 , greedy（O(n) 時間 / O(1) 空間）
        //如果從某個起點出發，途中油量已經變成負數，那麼這段路徑經過的所有站點，都不可能成為有效起點。
        
        int n = gas.size();
        int total = 0;//整圈淨油量
        int start = 0;
        int tank = 0;//start 出發到目前的油量
        /*
        diff: -2 -2 -2 3 3
        */
        for(int i = 0; i < n; i++) {
            int diff = gas[i] - cost[i];
            total += diff;
            tank += diff;
            if (tank < 0) {// 從 start 走不到 i+1
                start = i + 1;//更新start , 前面累積的油量都已經幫忙了，結果還是走不下去，那麼從中間任何一站重新出發，只會更沒有優勢。
                tank = 0;
            }
        }
        return total >= 0 ? start : -1;
    }
};

int main() 
{
    Solution s;
    vector<int> a = {1,2,3,4,5};// 2,3,4   1,2,3,4,5
    vector<int> b = {3,4,5,1,2};// 3,4,3   3,4,5,1,2
    int r = 0;
    r = s.canCompleteCircuit(a,b);
    cout << "r = " << r << endl;
    /*
    for(int element:a){
        cout<<element<<" ";
    }*/

    return 0;
}
