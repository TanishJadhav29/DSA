// Problem: Maximum Number of Items From Sale I
// Platform: leetcode
// Rating/Difficulty: Medium
// Language: cpp
// Verdict: Accepted
// URL: https://leetcode.com/problems/maximum-number-of-items-from-sale-i/
// Solved on: 2026-11-27T12:43:26.413Z

class Solution {
public:
    int solve(const vector<vector<int>>& items, const vector<int>& factors,
              int budget, int i, int n, int minCost, vector<vector<int>>& dp) {
        // Base case: all items considered -> spend remaining budget on the cheapest item
        if (i == n) {
            return budget / minCost;
        }
        if (dp[i][budget] != -1) {
            return dp[i][budget];
        }

        // Option 1: skip item i (buy 0 copies)
        int nt = solve(items, factors, budget, i + 1, n, minCost, dp);

        // Option 2: buy 1st copy of item i (unlocks 1 + factors[i])
        int tk = 0;
        if (budget >= items[i][1]) {
            tk = (1 + factors[i]) + solve(items, factors, budget - items[i][1], i + 1, n, minCost, dp);
        }

        return dp[i][budget] = max(nt, tk);
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> factors(n, 0);
        int minCost = INT_MAX;

        for (int i = 0; i < n; i++) {
            minCost = min(minCost, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                if (items[i][0] != 0 && items[j][0] % items[i][0] == 0) {
                    factors[i]++;
                }
            }
        }

        vector<vector<int>> dp(n, vector<int>(budget + 1, -1));
        return solve(items, factors, budget, 0, n, minCost, dp);
    }
};