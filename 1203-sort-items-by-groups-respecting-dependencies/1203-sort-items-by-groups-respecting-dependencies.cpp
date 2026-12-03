
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndegree(n, 0), groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        queue<int> q;
        vector<int> groupOrder, itemOrder;

        for (int i = 0; i < m; i++)
            if (groupIndegree[i] == 0)
                q.push(i);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            groupOrder.push_back(u);

            for (int v : groupGraph[u]) {
                if (--groupIndegree[v] == 0)
                    q.push(v);
            }
        }

        if (groupOrder.size() != m)
            return {};

        for (int i = 0; i < n; i++)
            if (itemIndegree[i] == 0)
                q.push(i);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            itemOrder.push_back(u);

            for (int v : itemGraph[u]) {
                if (--itemIndegree[v] == 0)
                    q.push(v);
            }
        }

        if (itemOrder.size() != n)
            return {};

        vector<vector<int>> groups(m);

        for (int item : itemOrder)
            groups[group[item]].push_back(item);

        vector<int> ans;

        for (int g : groupOrder)
            for (int item : groups[g])
                ans.push_back(item);

        return ans;
    }
};