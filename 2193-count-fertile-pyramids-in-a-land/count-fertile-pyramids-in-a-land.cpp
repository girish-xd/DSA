class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        if (m < 2 || n < 3) {
            return 0;
        }

        int ans = 0;

        // Regular pyramids: apex at (r, c), expanding downward (r from m - 1 down to 0)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    dp[r][c] = 0;
                } else if (r + 1 >= m || c - 1 < 0 || c + 1 >= n) {
                    dp[r][c] = 1;
                } else {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                }
                if (dp[r][c] > 1) {
                    ans += dp[r][c] - 1;
                }
            }
        }

        // Inverse pyramids: apex at (r, c), expanding upward (r from 0 up to m - 1)
        vector<vector<int>> inv(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    inv[r][c] = 0;
                } else if (r - 1 < 0 || c - 1 < 0 || c + 1 >= n) {
                    inv[r][c] = 1;
                } else {
                    inv[r][c] = 1 + min({inv[r - 1][c - 1], inv[r - 1][c], inv[r - 1][c + 1]});
                }
                if (inv[r][c] > 1) {
                    ans += inv[r][c] - 1;
                }
            }
        }

        return ans;
    }
};