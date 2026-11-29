class Solution {
    struct DSU {
        vector<int> parent, rank;

        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) rank[a]++;
        }
    };

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int pu = dsu.find(req[0]);
            int pv = dsu.find(req[1]);

            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& res : restrictions) {
                int px = dsu.find(res[0]);
                int py = dsu.find(res[1]);

                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    allowed = false;
                    break;
                }
            }

            ans.push_back(allowed);
            if (allowed) {
                dsu.unite(pu, pv);
            }
        }

        return ans;
    }
};