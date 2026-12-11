class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        // prefix[i] = earliest position in t
        // after matching s[0 ... i-1]
        vector<int> prefix(n + 1, m + 1);

        prefix[0] = 0;

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            prefix[i + 1] = j + 1;
            j++;
        }

        // If s is already a subsequence of t
        if (prefix[n] <= m) {
            return true;
        }

        // suffix[i] = latest starting position in t
        // where s[i ... n-1] can be matched
        vector<int> suffix(n + 1, -1);

        suffix[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suffix[i] = j;
            j--;
        }

        // Try replacing each character of s
        for (int i = 0; i < n; i++) {
            if (prefix[i] < suffix[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
