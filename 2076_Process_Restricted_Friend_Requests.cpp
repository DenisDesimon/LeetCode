//#2076 Process Restricted Friend Requests - https://leetcode.com/problems/process-restricted-friend-requests/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;


class Solution {
    int find(int cur, vector<int> &parents)
    {
        if(parents[cur] == -1)
            return cur;
        return parents[cur] = find(parents[cur], parents);
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parents(n, -1);
        vector<bool> result;
        for(auto &request : requests)
        {
            int parentLeft = find(request[0], parents);
            int parentRight = find(request[1], parents);
            if(parentLeft == parentRight)
            {
                result.push_back(true);
                continue;
            }
            int i = 0;
            for(; i < (int)restrictions.size(); i++)
            {
                int restrictLeft = find(restrictions[i][0], parents);
                int restrictRight = find(restrictions[i][1], parents);
                if((parentLeft == restrictLeft && parentRight == restrictRight) || (parentLeft == restrictRight && parentRight == restrictLeft))
                    break;
            }
            if(i != (int)restrictions.size())
                result.push_back(false);
            else
            {
                result.push_back(true);
                parents[parentLeft] = parentRight;
            }
        }
        return result;
    }
};


int main()
{
    Solution solution;
    int givenN = 3;
    vector<vector<int>> givenRestrictions = {{0, 1}};
    vector<vector<int>> givenRequests = {{0, 2}, {2, 1}};
    vector<bool> expectedAnswer = {true, false};
    assert(solution.friendRequests(givenN, givenRestrictions, givenRequests) == expectedAnswer);

    givenN = 5;
    givenRestrictions = {{0, 1}, {1, 2}, {2, 3}};
    givenRequests = {{0, 4}, {1, 2}, {3, 1}, {3, 4}};
    expectedAnswer = {true, false, true, false};
    assert(solution.friendRequests(givenN, givenRestrictions, givenRequests) == expectedAnswer);

    return 0;
}
