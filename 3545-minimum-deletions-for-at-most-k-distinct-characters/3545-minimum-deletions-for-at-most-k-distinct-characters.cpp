
class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};

        for (char c : s) {
            freq[c - 'a']++;
        }

        sort(freq, freq + 26);

        int distinct = 0;
        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                distinct++;
            }
        }

        int ans = 0;

        for (int i = 0; i < 26 && distinct > k; i++) {
            if (freq[i] > 0) {
                ans += freq[i];
                distinct--;
            }
        }

        return ans;
    }
};