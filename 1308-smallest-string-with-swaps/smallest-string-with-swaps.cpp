#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
    vector<int> parent;

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& pair : pairs) {
            unite(pair[0], pair[1]);
        }

        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(i);
        }

        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            
            sort(chars.begin(), chars.end());
            
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};