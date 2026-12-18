class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        
        vector<long long> dp(n + 1, 0);
        long long totalCost = prefCost[n];
        
        for (int l = n - 1; l >= 0; --l) {
            long long best = LLONG_MAX;
            long long kTerm = (long long)k * (totalCost - prefCost[l]);
            
            for (int r = l; r < n; ++r) {
                long long cur = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l]) + kTerm + dp[r + 1];
                best = min(best, cur);
            }
            
            dp[l] = best;
        }
        
        return dp[0];
    }
};
