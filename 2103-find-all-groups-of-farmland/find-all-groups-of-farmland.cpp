class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> ans;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] == 0) {
                    continue;
                }
                // Check if (r, c) is the top-left corner of a rectangle
                bool topClear = (r == 0 || land[r - 1][c] == 0);
                bool leftClear = (c == 0 || land[r][c - 1] == 0);
                if (!topClear || !leftClear) {
                    continue;
                }

                int r2 = r;
                while (r2 + 1 < m && land[r2 + 1][c] == 1) {
                    ++r2;
                }

                int c2 = c;
                while (c2 + 1 < n && land[r][c2 + 1] == 1) {
                    ++c2;
                }

                ans.push_back({r, c, r2, c2});
            }
        }

        return ans;
    }
};