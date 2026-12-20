class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> st;

        auto sumExtremes = [&](bool isMax) -> long long {
            vector<long long> left(n), right(n);
            st.clear();

            // Distance to previous strictly greater/smaller element
            for (int i = 0; i < n; ++i) {
                while (!st.empty() &&
                       (isMax ? nums[st.back()] <= nums[i] : nums[st.back()] >= nums[i])) {
                    st.pop_back();
                }
                left[i] = st.empty() ? (i + 1) : (i - st.back());
                st.push_back(i);
            }

            st.clear();

            // Distance to next greater/smaller-or-equal element (breaks ties cleanly)
            for (int i = n - 1; i >= 0; --i) {
                while (!st.empty() &&
                       (isMax ? nums[st.back()] < nums[i] : nums[st.back()] > nums[i])) {
                    st.pop_back();
                }
                right[i] = st.empty() ? (n - i) : (st.back() - i);
                st.push_back(i);
            }

            long long total = 0;
            for (int i = 0; i < n; ++i) {
                total += static_cast<long long>(nums[i]) * left[i] * right[i];
            }
            return total;
        };

        return sumExtremes(true) - sumExtremes(false);
    }
};