class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        vector<long long> suff(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            suff[i] = suff[i + 1] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int j = 1; j <= n; ++j) {
            for (int i = 0; i < j; ++i) {
                long long current = dp[i] + (pref[j] - pref[i] + k) * suff[i];
                dp[j] = min(dp[j], current);
            }
        }

        return dp[n];
    }
};