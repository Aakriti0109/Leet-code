
class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};

        // Count frequency of each character
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Store frequencies of distinct characters
        vector<int> v;

        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                v.push_back(freq[i]);
            }
        }

        // Sort frequencies in ascending order
        sort(v.begin(), v.end());

        int deletions = 0;
        int distinct = v.size();

        // Remove least frequent characters
        for (int i = 0; i < distinct - k; i++) {
            deletions += v[i];
        }

        return deletions;
    }
};
