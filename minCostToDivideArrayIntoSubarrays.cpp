
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll eval(ll x) const {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> pn(n + 1, 0), pc(n + 1, 0);

        for (int i = 0; i < n; i++) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF);
        prev[0] = 0;

        ll ans = INF;

        // m = exact number of subarrays
        for (int m = 1; m <= n; m++) {
            vector<ll> curr(n + 1, INF);
            deque<Line> hull;

            for (int i = m; i <= n; i++) {

                int j = i - 1;

                // Insert transition from previous DP state
                if (prev[j] != INF) {
                    Line nw = {
                        -pc[j],
                        prev[j]
                    };

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2],
                               hull.back(), nw)) {
                        hull.pop_back();
                    }

                    hull.push_back(nw);
                }

                ll x = pn[i] + 1LL * k * m;

                // Query minimum
                while (hull.size() >= 2 &&
                       hull[1].eval(x) <= hull[0].eval(x)) {
                    hull.pop_front();
                }

                if (!hull.empty()) {
                    curr[i] = x * pc[i] + hull.front().eval(x);
                }
            }

            ans = min(ans, curr[n]);
            prev = move(curr);
        }

        return ans;
    }
};
