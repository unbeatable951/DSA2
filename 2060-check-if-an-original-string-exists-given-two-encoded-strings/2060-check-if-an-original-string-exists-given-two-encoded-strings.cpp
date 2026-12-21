class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        // Memoize failed states: key = (i << 16) | (j << 8) | (diff + 1000)
        // Using a 3D array works cleanly since |diff| < 1000 for length <= 40.
        vector<vector<vector<uint8_t>>> memo(
            n + 1, vector<vector<uint8_t>>(m + 1, vector<uint8_t>(2001, 0))
        );

        auto getLengths = [](const string& s, int start) {
            vector<pair<int, int>> res; // (length_value, next_index)
            int val = 0;
            int idx = start;
            while (idx < (int)s.size() && isdigit(s[idx])) {
                val = val * 10 + (s[idx] - '0');
                res.push_back({val, idx + 1});
                idx++;
            }
            return res;
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m && diff == 0) return true;

            int dIdx = diff + 1000;
            if (memo[i][j][dIdx]) return false;

            bool ok = false;

            if (diff > 0) {
                if (j < m) {
                    if (isdigit(s2[j])) {
                        for (auto [val, nj] : getLengths(s2, j)) {
                            if (self(self, i, nj, diff - val)) {
                                ok = true;
                                break;
                            }
                        }
                    } else {
                        ok = self(self, i, j + 1, diff - 1);
                    }
                }
            } else if (diff < 0) {
                if (i < n) {
                    if (isdigit(s1[i])) {
                        for (auto [val, ni] : getLengths(s1, i)) {
                            if (self(self, ni, j, diff + val)) {
                                ok = true;
                                break;
                            }
                        }
                    } else {
                        ok = self(self, i + 1, j, diff + 1);
                    }
                }
            } else { // diff == 0
                if (i < n && j < m && isalpha(s1[i]) && isalpha(s2[j])) {
                    if (s1[i] == s2[j]) {
                        ok = self(self, i + 1, j + 1, 0);
                    }
                } else {
                    if (i < n && isdigit(s1[i])) {
                        for (auto [val, ni] : getLengths(s1, i)) {
                            if (self(self, ni, j, val)) {
                                ok = true;
                                break;
                            }
                        }
                    }
                    if (!ok && j < m && isdigit(s2[j])) {
                        for (auto [val, nj] : getLengths(s2, j)) {
                            if (self(self, i, nj, -val)) {
                                ok = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (!ok) memo[i][j][dIdx] = 1;
            return ok;
        };

        return dfs(dfs, 0, 0, 0);
    }
};