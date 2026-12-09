class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {false};
        for (const auto& m : mappings) {
            canMap[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int start = 0; start <= n - m; ++start) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                unsigned char orig = static_cast<unsigned char>(sub[j]);
                unsigned char target = static_cast<unsigned char>(s[start + j]);
                if (orig != target && !canMap[orig][target]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }

        return false;
    }
};