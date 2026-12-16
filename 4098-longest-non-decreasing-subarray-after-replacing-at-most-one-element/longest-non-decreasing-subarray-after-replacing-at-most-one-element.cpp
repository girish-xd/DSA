class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        // inc[i]: length of non-decreasing subarray ending at i
        vector<int> inc(n, 1);
        int ans = 1;
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                inc[i] = inc[i - 1] + 1;
            }
            ans = max(ans, inc[i]);
        }

        // dec[i]: length of non-decreasing subarray starting at i
        vector<int> dec(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                dec[i] = dec[i + 1] + 1;
            }
        }

        // Try replacing nums[i] (or extending boundaries)
        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, inc[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, 1 + dec[i + 1]);
            }
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, inc[i - 1] + 1 + dec[i + 1]);
            }
        }

        return ans;
    }
};