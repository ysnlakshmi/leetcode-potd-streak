class Solution {
    bool visited[41][41][2000] = {};

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        if (i < s1.size() && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < s1.size() && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    return true;
                }
            }
            return false;
        }

        if (j < s2.size() && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < s2.size() && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    return true;
                }
            }
            return false;
        }

        if (diff == 0) {
            if (i < s1.size() && j < s2.size() && s1[i] == s2[j]) {
                return dfs(s1, s2, i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < s2.size()) {
                return dfs(s1, s2, i, j + 1, diff - 1);
            }
        } else {
            if (i < s1.size()) {
                return dfs(s1, s2, i + 1, j, diff + 1);
            }
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        return dfs(s1, s2, 0, 0, 0);
    }
};
