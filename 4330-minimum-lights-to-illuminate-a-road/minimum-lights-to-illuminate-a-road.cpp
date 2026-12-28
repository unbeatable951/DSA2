class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // 1. Record illumination ranges of existing bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left]++;
                diff[right + 1]--;
            }
        }

        // 2. Sweep left-to-right and greedily cover dark positions
        int lit = 0;
        int added = 0;
        int coveredUntil = -1;

        for (int i = 0; i < n; ++i) {
            lit += diff[i];
            if (lit == 0 && i > coveredUntil) {
                added++;
                coveredUntil = i + 2; // Bulb at i + 1 covers [i, i + 2]
            }
        }

        return added;
    }
};