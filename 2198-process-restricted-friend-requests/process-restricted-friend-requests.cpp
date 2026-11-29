class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        vector<int> rank(n, 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];  // Path compression
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int rootA, int rootB) {
            if (rank[rootA] < rank[rootB]) {
                parent[rootA] = rootB;
            } else if (rank[rootA] > rank[rootB]) {
                parent[rootB] = rootA;
            } else {
                parent[rootB] = rootA;
                rank[rootA]++;
            }
        };

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool canConnect = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);
                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {
                    canConnect = false;
                    break;
                }
            }

            if (canConnect) {
                unite(rootU, rootV);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};