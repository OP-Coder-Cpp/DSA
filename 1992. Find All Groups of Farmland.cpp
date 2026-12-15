#include<bits/stdc++.h>;
using namespace std;
class Solution {
public:
int m, n;
    vector<vector<bool>> vis;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    pair<int, int> dfs(int i, int j, vector<vector<int>>& land) {
        vis[i][j] = true;

        pair<int, int> farthest = {i, j};

        for (int k = 0; k < 4; k++) {
            int ni = i + dx[k];
            int nj = j + dy[k];

            if (ni >= 0 && ni < m && nj >= 0 && nj < n &&
                land[ni][nj] == 1 && !vis[ni][nj]) {

                auto p = dfs(ni, nj, land);

                if (p.first > farthest.first ||
                    (p.first == farthest.first && p.second > farthest.second)) {
                    farthest = p;
                }
            }
        }

        return farthest;
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();

        vis.assign(m, vector<bool>(n, false));

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1 && !vis[i][j]) {

                    auto p = dfs(i, j, land);

                    ans.push_back({i, j, p.first, p.second});
                }
            }
        }

        return ans;
    }
};