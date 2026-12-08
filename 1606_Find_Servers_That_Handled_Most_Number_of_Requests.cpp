//#1606 Find Servers That Handled Most Number of Requests - https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/
#include <iostream>
#include <cassert>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        priority_queue<int, vector<int>, greater<int>> freeServers;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busyServers;
        for(int i = 0; i < k; i++)
            freeServers.push(i);
        vector<int> workCount(k);
        vector<int> result;
        for(int i = 0; i < (int)arrival.size(); i++)
        {
            while(!busyServers.empty() && busyServers.top().first <= arrival[i])
            {
                int curServer = busyServers.top().second;
                busyServers.pop();
                freeServers.push(i + (curServer - i % k + k) % k);
            }
            if(freeServers.empty())
                continue;
            int curServer = freeServers.top() % k;
            freeServers.pop();
            workCount[curServer]++;
            busyServers.push({arrival[i] + load[i], curServer});
        }
        int bestCount = INT_MIN;
        for(int i = 0; i < k; i++)
        {
            bestCount = max(bestCount, workCount[i]);
        }
        for(int i = 0; i < k; i++)
        {
            if(workCount[i] == bestCount)
                result.push_back(i);
        }
        return result;
    }
};

int main()
{
    Solution solution;
    int givenK = 3;
    vector<int> givenArrival = {1, 2, 3, 4, 5};
    vector<int> givenLoad = {5, 2, 3, 3, 3};;
    vector<int> expectedAnswer = {1};
    assert(solution.busiestServers(givenK, givenArrival, givenLoad) == expectedAnswer);

    givenK = 3;
    givenArrival = {1, 2, 3, 4};
    givenLoad = {1, 2, 1, 2};
    expectedAnswer = {0};
    assert(solution.busiestServers(givenK, givenArrival, givenLoad) == expectedAnswer);

    return 0;
}
