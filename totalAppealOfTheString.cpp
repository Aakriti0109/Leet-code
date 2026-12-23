
class Solution {
public:
    long long appealSum(string s) {
        long long total = 0;
        long long curr = 0;

        vector<int> last(26, -1);

        for (int i = 0; i < s.length(); i++) {
            int index = s[i] - 'a';

            curr += i - last[index];

            total += curr;

            last[index] = i;
        }

        return total;
    }
};
