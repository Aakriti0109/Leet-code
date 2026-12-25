
class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<string> states;

        for (int mask = 0; mask < 16; mask++) {

            int bits = __builtin_popcount(mask);

            if (bits > presses || (presses - bits) % 2 != 0)
                continue;

            string s = "";

            for (int i = 1; i <= n; i++) {
                bool on = true;

                if (mask & 1)
                    on = !on;

                if ((mask & 2) && i % 2 == 0)
                    on = !on;

                if ((mask & 4) && i % 2 == 1)
                    on = !on;

                if ((mask & 8) && i % 3 == 1)
                    on = !on;

                s += on ? '1' : '0';
            }

            states.insert(s);
        }

        return states.size();
    }
};
