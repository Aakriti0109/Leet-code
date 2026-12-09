class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool mp[128][128] = {};

        // A character can match itself
        for (int i = 0; i < 128; i++) {
            mp[i][i] = true;
        }

        // Store direct replacement mappings
        for (auto &p : mappings) {
            mp[(unsigned char)p[0]][(unsigned char)p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check all possible substrings
        for (int i = 0; i <= n - m; i++) {

            bool possible = true;

            for (int j = 0; j < m; j++) {

                unsigned char original = sub[j];
                unsigned char target = s[i + j];

                if (!mp[original][target]) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                return true;
            }
        }

        return false;
    }
};
