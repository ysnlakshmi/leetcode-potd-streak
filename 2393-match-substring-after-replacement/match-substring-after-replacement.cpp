class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};
        
        for (int i = 0; i < 128; ++i) {
            canReplace[i][i] = true;
        }
        
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }
        
        int n = s.length();
        int m = sub.length();
        
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (!canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }
        
        return false;
    }
};
