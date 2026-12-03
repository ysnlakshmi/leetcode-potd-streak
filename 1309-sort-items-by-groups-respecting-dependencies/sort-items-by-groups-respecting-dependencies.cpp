class Solution {
private:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree, int count) {
        queue<int> q;
        for (int i = 0; i < count; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (int next : adj[curr]) {
                indegree[next]--;
                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        return order.size() == count ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(groupId);
        vector<int> groupIndegree(groupId, 0);

        for (int curr = 0; curr < n; curr++) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIndegree, n);
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree, groupId);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        vector<vector<int>> itemsInGroup(groupId);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> ans;
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};