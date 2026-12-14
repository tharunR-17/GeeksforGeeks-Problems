class Solution {
  public:
  void dfs1(int node, vector<vector<int>>& graph,
            vector<bool>& visited, vector<int>& order) {
      visited[node] = true;

      for (int next : graph[node]) {
          if (!visited[next])
              dfs1(next, graph, visited, order);
      }

      order.push_back(node);
  }

  // Find an SCC in the transposed graph.
  void dfs2(int node, vector<vector<int>>& graphT,
            vector<int>& component, int id) {
      component[node] = id;

      for (int next : graphT[node]) {
          if (component[next] == -1)
              dfs2(next, graphT, component, id);
      }
  }

    int reachableRooms(int n, vector<vector<int>>& gates) {
        // code here
        vector<vector<int>> graph(n + 1);
            vector<vector<int>> graphT(n + 1);

            // Build the original and transposed graphs.
            for (auto& edge : gates) {
                int u = edge[0];
                int v = edge[1];

                graph[u].push_back(v);
                graphT[v].push_back(u);
            }

            // Step 1: Find the finishing order using DFS.
            vector<bool> visited(n + 1, false);
            vector<int> order;

            for (int i = 1; i <= n; i++) {
                if (!visited[i])
                    dfs1(i, graph, visited, order);
            }

            // Step 2: Find all SCCs using the transposed graph.
            vector<int> component(n + 1, -1);
            int componentCount = 0;

            reverse(order.begin(), order.end());

            for (int node : order) {
                if (component[node] == -1)
                    dfs2(node, graphT, component, componentCount++);
            }

            vector<int> outDegree(componentCount, 0);
            vector<int> componentSize(componentCount, 0);

            // Count the number of rooms in each SCC.
            for (int i = 1; i <= n; i++)
                componentSize[component[i]]++;

            // Step 3: Find outgoing edges between different SCCs.
            for (auto& edge : gates) {
                int u = edge[0];
                int v = edge[1];

                if (component[u] != component[v])
                    outDegree[component[u]]++;
            }

            // Step 4: Find the unique sink SCC.
            int sink = -1;

            for (int i = 0; i < componentCount; i++) {
                if (outDegree[i] == 0) {
                    // Multiple sink SCCs mean no valid answer.
                    if (sink != -1)
                        return 0;

                    sink = i;
                }
            }

            // Return the size of the unique sink SCC.
            return componentSize[sink];
        
        
    }
};

