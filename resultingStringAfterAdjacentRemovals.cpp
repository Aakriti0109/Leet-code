class Solution {
public:
    string resultingString(string s) {
        string st = "";

        for (char c : s) {
            if (!st.empty()) {
                char top = st.back();

                // Check if characters are consecutive in circular alphabet
                if (abs(top - c) == 1 || abs(top - c) == 25) {
                    st.pop_back();
                    continue;
                }
            }

            st.push_back(c);
        }

        return st;
    }
};
