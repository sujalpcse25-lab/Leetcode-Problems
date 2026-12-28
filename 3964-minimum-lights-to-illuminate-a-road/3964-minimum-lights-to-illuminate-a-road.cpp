class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> d(n, 0);

        for (int i = 0; i < n; i++) {
            int v = lights[i];

            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                d[l]++;

                if (r + 1 < n) {
                    d[r + 1]--;
                }
            }
        }

        int sum = 0, cnt = 0, ans = 0;

        for (int x : d) {
            sum += x;

            if (sum == 0) {
                cnt++;
            } else {
                ans += (cnt + 2) / 3;
                cnt = 0;
            }
        }

        ans += (cnt + 2) / 3;

        return ans;
    }
};