class Solution {
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        int n = adj.size();
        for (int i = 0; i < n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(n);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return order.size() == n ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to ungrouped items
        int groupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }

        // 2. Build item and group graphs
        vector<vector<int>> itemAdj(n), groupAdj(groupId);
        vector<int> itemIndegree(n, 0), groupIndegree(groupId, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // 3. Topologically sort both graphs
        vector<int> itemOrder = topoSort(itemAdj, itemIndegree);
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // 4. Bucket sorted items by group
        vector<vector<int>> orderedGroups(groupId);
        for (int item : itemOrder) {
            orderedGroups[group[item]].push_back(item);
        }

        // 5. Flatten buckets in group topological order
        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : orderedGroups[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};