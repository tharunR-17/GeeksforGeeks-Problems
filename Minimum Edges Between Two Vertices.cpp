class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        // code here
        
        int n = adj.size();
        vector<int> dist(n, INT_MAX);
        queue<int> q;
        
        dist[u] = 0;
        q.push(u);
        
        while (!q.empty()) {
            
            int node = q.front();
            q.pop();
            
            if (node == v) {
                return dist[node];
            }
            
            for (int& nbr : adj[node]) {
                
                int d = 1 + dist[node];
                
                if (dist[nbr] > d) {
                    dist[nbr] = d;
                    q.push(nbr);
                }
            }
        }
        
        
        return -1;
    }
};
