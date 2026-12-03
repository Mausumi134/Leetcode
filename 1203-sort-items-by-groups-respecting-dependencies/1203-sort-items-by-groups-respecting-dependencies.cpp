class Solution {
    vector<int> topoSort(const vector<vector<int>>& graph, vector<int>& inDegree) {
        int count = graph.size();
        queue<int> q;
        vector<int> order;
        order.reserve(count);

        for (int i = 0; i < count; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            for (int neighbor : graph[curr]) {
                if (--inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        return (int)order.size() == count ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupCount = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupCount++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(groupCount);
        vector<int> itemInDegree(n, 0);
        vector<int> groupInDegree(groupCount, 0);

        for (int i = 0; i < n; i++) {
            int toGroup = group[i];
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemInDegree[i]++;

                int fromGroup = group[prev];
                if (fromGroup != toGroup) {
                    groupGraph[fromGroup].push_back(toGroup);
                    groupInDegree[toGroup]++;
                }
            }
        }

        vector<int> groupOrder = topoSort(groupGraph, groupInDegree);
        vector<int> itemOrder = topoSort(itemGraph, itemInDegree);

        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(groupCount);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};