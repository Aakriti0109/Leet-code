class Solution {
public:

    vector<int> parent, sz;

    // Find the ultimate parent
    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two groups
    void unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        if (pa == pb)
            return;

        if (sz[pa] < sz[pb])
            swap(pa, pb);

        parent[pb] = pa;
        sz[pa] += sz[pb];
    }

    string smallestStringWithSwaps(
        string s, vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        // Initially, every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Connect all given pairs
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Store characters according to their groups
        unordered_map<int, vector<char>> groups;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push_back(s[i]);
        }

        // Sort characters in every group
        for (auto &g : groups) {
            sort(g.second.begin(), g.second.end(),
                 greater<char>());
        }

        // Reconstruct the smallest string
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;
    }
};
