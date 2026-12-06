#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> out_deg, in_deg;

        adj.reserve(pairs.size());
        out_deg.reserve(pairs.size());
        in_deg.reserve(pairs.size());

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            out_deg[u]++;
            in_deg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, deg] : out_deg) {
            if (deg - in_deg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> stk;
        stk.reserve(pairs.size() + 1);
        stk.push_back(start);

        vector<int> path;
        path.reserve(pairs.size() + 1);

        while (!stk.empty()) {
            int curr = stk.back();
            auto it = adj.find(curr);
            if (it != adj.end() && !it->second.empty()) {
                int nxt = it->second.back();
                it->second.pop_back();
                stk.push_back(nxt);
            } else {
                path.push_back(curr);
                stk.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }
        return ans;
    }
};