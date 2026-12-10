#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        pos.reserve(nums.size());

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int old_val = op[0];
            int new_val = op[1];
            auto it = pos.find(old_val);
            if (it != pos.end()) {
                int idx = it->second;
                pos.erase(it);
                pos[new_val] = idx;
            }
        }

        for (const auto& [val, idx] : pos) {
            nums[idx] = val;
        }

        return nums;
    }
};