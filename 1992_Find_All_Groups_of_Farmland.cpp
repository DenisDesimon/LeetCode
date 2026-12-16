//#1992 Find All Groups of Farmland - https://leetcode.com/problems/find-all-groups-of-farmland/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> result;
        int n = land.size();
        int m = land.front().size();
        for(int row = 0; row < n; row++)
        {
            for(int col = 0; col < m; col++)
            {
                if(!land[row][col])
                    continue;
                int i = row, j = col;
                for(; i < n && land[i][col]; i++)
                {
                    for(j = col; j < m && land[i][j]; j++)
                    {
                        land[i][j] = 0;
                    }
                }
                result.push_back({row, col, i - 1, j - 1});
            }
        }
        return result;
    }
};

int main()
{
    Solution solution;
    vector<vector<int>> givenLand = {{1, 0, 0}, {0, 1, 1}, {0, 1, 1}};
    vector<vector<int>> expectedAnswer = {{0, 0, 0, 0}, {1, 1, 2, 2}};
    assert(solution.findFarmland(givenLand) == expectedAnswer);

    givenLand = {{1, 1}, {1, 1}};
    expectedAnswer = {{0, 0, 1, 1}};
    assert(solution.findFarmland(givenLand) == expectedAnswer);

    return 0;
}
