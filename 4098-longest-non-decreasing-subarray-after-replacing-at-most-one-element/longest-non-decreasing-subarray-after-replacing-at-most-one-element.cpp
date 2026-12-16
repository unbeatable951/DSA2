class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> pref(n, 1);
        vector<int> suff(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                pref[i] = pref[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
            }
        }

        // Base case: 0 replacements
        int ans = *max_element(pref.begin(), pref.end());

        // Try replacing at index 0 or index n - 1
        ans = max(ans, 1 + suff[1]);
        ans = max(ans, pref[n - 2] + 1);

        // Try replacing at every middle index i
        for (int i = 1; i < n - 1; ++i) {
            if (nums[i - 1] <= nums[i + 1]) {
                // Bridge left and right subarrays
                ans = max(ans, pref[i - 1] + 1 + suff[i + 1]);
            } else {
                // Extend either left or right subarray
                ans = max({ans, pref[i - 1] + 1, 1 + suff[i + 1]});
            }
        }

        return ans;
    }
};