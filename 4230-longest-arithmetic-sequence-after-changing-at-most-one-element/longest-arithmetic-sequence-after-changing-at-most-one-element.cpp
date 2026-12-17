class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        // left[i]: length of longest arithmetic subarray ending at i
        vector<int> left(n, 1);
        left[1] = 2;
        int ans = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
            ans = max(ans, left[i]);
        }

        // right[i]: length of longest arithmetic subarray starting at i
        vector<int> right(n, 1);
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        // Try replacing nums[i]
        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, right[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n) {
                long long diff = static_cast<long long>(nums[i + 1]) - nums[i - 1];
                if (diff % 2 == 0) {
                    long long d = diff / 2;
                    int lLen = (i >= 2 && static_cast<long long>(nums[i - 1]) - nums[i - 2] == d)
                                   ? left[i - 1]
                                   : 1;
                    int rLen = (i + 2 < n && static_cast<long long>(nums[i + 2]) - nums[i + 1] == d)
                                   ? right[i + 1]
                                   : 1;
                    ans = max(ans, lLen + 1 + rLen);
                }
            }
        }

        return ans;
    }
};