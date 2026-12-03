//#3947 Maximum Number of Items From Sale II - https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/
#include <iostream>
#include <cassert>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        sort(items.begin(), items.end(), [](vector<int> &left, vector<int> &right){
            return left[1] < right[1];
        });
        int result = 0;
        int n = items.size();
        vector<int> freq(n + 1);
        for(auto &items : items)
            freq[items[0]]++;
        for(int i = 0; i <= n; i++)
        {
            if(!freq[i])
                continue;
            for(int j = i * 2; j <= n; j += i)
            {
                freq[i] += freq[j];
            }
        }
        for(int i = 0; i < n; i++)
        {
            if(items[i][1] >= items.front()[1] * 2 || items[i][1] > budget)
                break;
            int countBuy = min(budget / items[i][1], freq[items[i][0]] - 1);
            result += countBuy * 2;
            budget -= countBuy * items[i][1];
        }
        return result + budget / items.front()[1];
    }
};

int main()
{
    Solution solution;
    vector<vector<int>> givenItems = {{1, 6}, {2, 4}, {3, 5}};
    int givenBudget = 19;
    int expectedAnswer = 5;
    assert(solution.maximumSaleItems(givenItems, givenBudget) == expectedAnswer);

    givenItems = {{2, 8}, {1, 10}, {6, 6}, {4, 12}, {5, 20}, {5, 17}};
    givenBudget = 35;
    expectedAnswer = 7;
    assert(solution.maximumSaleItems(givenItems, givenBudget) == expectedAnswer);

    return 0;
}
