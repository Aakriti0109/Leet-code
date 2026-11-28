class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Step 1: Count frequencies of factors
        vector<int> cnt(n + 1, 0);

        long long minPrice = LLONG_MAX;

        for (auto &item : items) {
            cnt[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Step 2: Calculate gain for each factor
        vector<int> gain(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                gain[i] += cnt[j];
            }

            // Exclude the item itself
            gain[i]--;
        }

        // Step 3: Store valuable purchases
        vector<pair<int, int>> deals;

        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            if (gain[factor] > 0 &&
                1LL * price < 2 * minPrice) {

                deals.push_back({price, gain[factor]});
            }
        }

        // Step 4: Sort by increasing price
        sort(deals.begin(), deals.end());

        long long ans = 0;
        long long remaining = budget;

        // Step 5: Buy the valuable copies first
        for (auto &[price, count] : deals) {

            long long buy = min(
                (long long)count,
                remaining / price
            );

            ans += 2 * buy;
            remaining -= buy * price;
        }

        // Step 6: Spend remaining budget on cheapest items
        ans += remaining / minPrice;

        return (int)ans;
    }
};
