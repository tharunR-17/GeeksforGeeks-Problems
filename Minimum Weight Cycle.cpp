class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = adj.size();
        const long long INF = LLONG_MAX / 4;
        long long ans = INF;

        for (int u = 0; u < n; u++) {
            for (int i = 0; i < (int)adj[u].size(); i++) {
                int v = adj[u][i][0];
                int w = adj[u][i][1];

                if (v < u) continue;          // each undirected edge handled once
                if (v == u) {                 // self-loop is itself a cycle
                    ans = min(ans, (long long)w);
                    continue;
                }

                // Dijkstra from u to v, ignoring this particular edge (index i at u)
                vector<long long> dist(n, INF);
                priority_queue<pair<long long,int>,
                               vector<pair<long long,int>>,
                               greater<pair<long long,int>>> pq;
                dist[u] = 0;
                pq.push({0, u});

                while (!pq.empty()) {
                    auto [d, x] = pq.top();
                    pq.pop();
                    if (d > dist[x]) continue;
                    if (d + w >= ans) break;  // can't improve the answer
                    if (x == v) {
                        ans = min(ans, d + w);
                        break;
                    }
                    for (int j = 0; j < (int)adj[x].size(); j++) {
                        if (x == u && j == i) continue;   // skip the removed edge
                        int y = adj[x][j][0];
                        int wt = adj[x][j][1];
                        if (dist[y] > d + wt) {
                            dist[y] = d + wt;
                            pq.push({dist[y], y});
                        }
                    }
                }
            }
        }
        return (int)ans;
    }
};
