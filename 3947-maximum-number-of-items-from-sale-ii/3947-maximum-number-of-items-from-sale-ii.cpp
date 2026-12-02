#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // 1. Count frequency of each factor and find the cheapest item price
        vector<int> freq(n + 1, 0);
        long long min_price = LLONG_MAX;

        for (const auto& item : items) {
            int factor = item[0];
            long long price = item[1];
            freq[factor]++;
            min_price = min(min_price, price);
        }

        // 2. Count how many items have a factor that is a multiple of f
        vector<long long> multiples_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= n; multiple += f) {
                multiples_count[f] += freq[multiple];
            }
        }

        // 3. Collect only "value-2" batches that beat buying copies of min_price
        // Each batch entry: {price, gain} where up to `gain` copies give 2 items each
        vector<pair<long long, long long>> value2_items;
        value2_items.reserve(n);

        for (const auto& item : items) {
            long long factor = item[0];
            long long price = item[1];
            long long gain = multiples_count[factor] - 1; // Exclude item itself

            if (gain > 0 && price < 2 * min_price) {
                value2_items.push_back({price, gain});
            }
        }

        // 4. Greedily buy cheapest value-2 copies first
        sort(value2_items.begin(), value2_items.end());

        long long rem_budget = budget;
        long long total_items = 0;

        for (const auto& [price, gain] : value2_items) {
            if (rem_budget < price) break;

            long long can_buy = min(gain, rem_budget / price);
            total_items += can_buy * 2; // 1 purchased + 1 free item
            rem_budget -= can_buy * price;
        }

        // 5. Spend any remaining budget on the cheapest item (1 item per copy)
        if (rem_budget >= min_price) {
            total_items += rem_budget / min_price;
        }

        return total_items;
    }
};