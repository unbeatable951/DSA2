class Solution {
public:
    long long appealSum(string s) {
        long long last[26];
        fill(begin(last), end(last), -1LL);

        long long cur = 0;
        long long total = 0;

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            total += cur;
        }

        return total;
    }
};