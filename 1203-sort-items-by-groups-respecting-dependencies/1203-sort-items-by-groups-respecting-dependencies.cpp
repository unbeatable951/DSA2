#include <queue>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int>& inDeg) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (inDeg[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--inDeg[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {};
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemInDeg(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<unordered_set<int>> groupEdges(totalGroups);
        vector<int> groupInDeg(totalGroups, 0);

        for (int i = 0; i < n; ++i) {
            int gCurr = group[i];
            for (int prev : beforeItems[i]) {
                // Item dependency: prev -> i
                itemAdj[prev].push_back(i);
                ++itemInDeg[i];

                // Group dependency: group[prev] -> group[i]
                int gPrev = group[prev];
                if (gPrev != gCurr && groupEdges[gPrev].insert(gCurr).second) {
                    groupAdj[gPrev].push_back(gCurr);
                    ++groupInDeg[gCurr];
                }
            }
        }

        vector<int> itemOrder = topoSort(n, itemAdj, itemInDeg);
        if (itemOrder.empty()) {
            return {};
        }

        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupInDeg);
        if (groupOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(totalGroups);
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