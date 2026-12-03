class Solution {
public:

    // Topological sorting using Kahn's Algorithm
    vector<int> topoSort(
        int n,
        vector<vector<int>>& adj,
        vector<int> indegree
    ) {

        queue<int> q;
        vector<int> ans;

        // Push all nodes with indegree 0
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            // Process neighbors
            for (int neighbor : adj[node]) {

                indegree[neighbor]--;

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // Cycle detection
        if (ans.size() != n) {
            return {};
        }

        return ans;
    }


    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {

            if (group[i] == -1) {
                group[i] = m++;
            }
        }


        // Step 2: Create graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);


        // Step 3: Build both graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Item-level edge
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group-level edge (only if different groups)
                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);

                    groupIndegree[group[i]]++;
                }
            }
        }


        // Step 4: Topologically sort groups
        vector<int> sortedGroups = topoSort(
            m, groupGraph, groupIndegree
        );

        if (sortedGroups.empty()) {
            return {};
        }


        // Step 5: Topologically sort items
        vector<int> sortedItems = topoSort(
            n, itemGraph, itemIndegree
        );

        if (sortedItems.empty()) {
            return {};
        }


        // Step 6: Store sorted items group-wise
        vector<vector<int>> groupedItems(m);

        for (int item : sortedItems) {

            groupedItems[group[item]].push_back(item);
        }


        // Step 7: Construct final answer
        vector<int> ans;

        for (int g : sortedGroups) {

            for (int item : groupedItems[g]) {

                ans.push_back(item);
            }
        }

        return ans;
    }
};
