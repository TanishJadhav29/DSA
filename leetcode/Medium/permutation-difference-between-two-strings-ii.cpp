// Problem: Permutation Difference Between Two Strings II
// Platform: leetcode
// Rating/Difficulty: Medium
// Language: cpp
// Verdict: Accepted
// URL: https://leetcode.com/problems/permutation-difference-between-two-strings-ii/
// Solved on: 2027-01-01T13:04:35.791Z

class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        vector<int> posS[26], posT[26];
        int n = s.size();

        for (int i = 0; i < n; i++) {
            posS[s[i] - 'a'].push_back(i);
            posT[t[i] - 'a'].push_back(i);
        }

        long long ans = 0;
        for (int c = 0; c < 26; c++) {
            for (int k = 0; k < posS[c].size(); k++) {
                ans += abs(posS[c][k] - posT[c][k]);
            }
        }
        return ans;
    }
};
