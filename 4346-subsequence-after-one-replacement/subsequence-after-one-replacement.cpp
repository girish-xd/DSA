#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // pref[i]: earliest ending index in t for s[0..i-1], or m if impossible
        vector<int> pref(n + 1, m);
        pref[0] = -1;
        int tIdx = 0;
        for (int i = 0; i < n; ++i) {
            while (tIdx < m && t[tIdx] != s[i]) {
                ++tIdx;
            }
            if (tIdx == m) {
                break;
            }
            pref[i + 1] = tIdx;
            ++tIdx;
        }

        // Already a subsequence without any replacement
        if (pref[n] < m) {
            return true;
        }

        // suff[i]: latest starting index in t for s[i..n-1], or -1 if impossible
        vector<int> suff(n + 1, -1);
        suff[n] = m;
        tIdx = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (tIdx >= 0 && t[tIdx] != s[i]) {
                --tIdx;
            }
            if (tIdx < 0) {
                break;
            }
            suff[i] = tIdx;
            --tIdx;
        }

        // Try replacing s[i]
        for (int i = 0; i < n; ++i) {
            if (pref[i] + 1 < m && suff[i + 1] >= pref[i] + 2) {
                return true;
            }
        }

        return false;
    }
};