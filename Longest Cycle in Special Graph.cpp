class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int V = adj.size();
            vector<bool> visited(V, false);
            vector<int> indegree(V, 0);

        
            for (int u = 0; u < V; u++)
            {
                for (int nbr : adj[u])
                {
                    indegree[nbr]++;
                }
            }

        
            queue<int> q;
            for (int i = 0; i < V; i++)
            {
                if (indegree[i] == 0)
                {
                    q.push(i);
                }
            }

         
            while (!q.empty())
            {
                int node = q.front();
                q.pop();

              
                visited[node] = true;

                for (int nbr : adj[node])
                {
                    indegree[nbr]--;

                   
                    if (indegree[nbr] == 0)
                    {
                        q.push(nbr);
                    }
                }
            }

         
            int ans = -1;
            for (int i = 0; i < V; i++)
            {
                if (!visited[i])
                {
                    int count = 0;
                    int node = i;

                
                    while (!visited[node])
                    {
                        visited[node] = true;
                        count++;
                        if (!adj[node].empty())
                        {
                            node = adj[node][0];
                        }
                        else
                        {
                            break;
                        }
                    }

                 
                    ans = max(ans, count);
                }
            }

            return ans;
    }
};
