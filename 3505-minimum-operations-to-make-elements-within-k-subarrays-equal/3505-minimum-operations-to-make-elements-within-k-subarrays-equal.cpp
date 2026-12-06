
class MedianCost {
public:
    multiset<int> low, high;
    long long lowSum = 0, highSum = 0;

    void balance() {
        while (low.size() > high.size() + 1) {
            int v = *low.rbegin();
            low.erase(prev(low.end()));
            lowSum -= v;
            high.insert(v);
            highSum += v;
        }

        while (low.size() < high.size()) {
            int v = *high.begin();
            high.erase(high.begin());
            highSum -= v;
            low.insert(v);
            lowSum += v;
        }
    }

    void add(int v) {
        if (low.empty() || v <= *low.rbegin()) {
            low.insert(v);
            lowSum += v;
        } else {
            high.insert(v);
            highSum += v;
        }
        balance();
    }

    void remove(int v) {
        auto it = low.find(v);

        if (it != low.end()) {
            low.erase(it);
            lowSum -= v;
        } else {
            it = high.find(v);
            high.erase(it);
            highSum -= v;
        }

        balance();
    }

    long long cost() {
        long long med = *low.rbegin();

        return med * low.size() - lowSum
             + highSum - med * high.size();
    }
};

class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();

        vector<long long> cost;
        MedianCost mc;

        for (int i = 0; i < n; i++) {
            mc.add(nums[i]);

            if (i >= x) {
                mc.remove(nums[i - x]);
            }

            if (i >= x - 1) {
                cost.push_back(mc.cost());
            }
        }

        const long long INF = LLONG_MAX / 4;

        vector<vector<long long>> dp(
            n + 1, vector<long long>(k + 1, INF)
        );

        dp[0][0] = 0;

        for (int i = 1; i <= n; i++) {
            dp[i][0] = 0;

            for (int j = 1; j <= k; j++) {
                dp[i][j] = dp[i - 1][j];

                if (i >= x && dp[i - x][j - 1] != INF) {
                    dp[i][j] = min(
                        dp[i][j],
                        dp[i - x][j - 1] + cost[i - x]
                    );
                }
            }
        }

        return dp[n][k];
    }
};
