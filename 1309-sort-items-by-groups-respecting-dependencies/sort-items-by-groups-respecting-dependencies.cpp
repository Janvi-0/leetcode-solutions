class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }
        int totalGroups = m;
        vector<vector<int>> groupItems(totalGroups);
        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                if (group[prev] == group[i]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }
        auto topoSort = [&](vector<vector<int>>& graph,
                            vector<int> indegree,
                            vector<int>& nodes) {
            queue<int> q;
            for (int node : nodes) {
                if (indegree[node] == 0) {
                    q.push(node);
                }
            }
            vector<int> order;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);
                for (int v : graph[u]) {
                    indegree[v]--;
                    if (indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }
            return order;
        };
        vector<int> allGroups(totalGroups);
        iota(allGroups.begin(), allGroups.end(), 0);
        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree, allGroups);
        if (sortedGroups.size() != totalGroups) {
            return {};
        }
        vector<int> ans;
        for (int g : sortedGroups) {
            vector<int> sortedItems =
                topoSort(itemGraph, itemIndegree, groupItems[g]);
            if (sortedItems.size() != groupItems[g].size()) {
                return {};
            }
            for (int item : sortedItems) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};