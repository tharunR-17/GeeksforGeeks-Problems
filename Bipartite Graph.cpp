class Solution {
  public:
    enum Color { Red, Blue };
    bool isBipartite(vector<vector<int>> &adj) {
      // code here
      int V = adj.size();

      // node, color (0, 1)
      queue<pair<int, Color>> q;
      q.push({0, Color::Red});

      vector<pair<bool, Color>> vis(V, {false, Color::Red});

      while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
          auto [node, color] = q.front();
          q.pop();

          vis[node] = {true, color};

          for (int edge : adj[node]) {
            auto [visited, next_color] = vis[edge];
            if (visited) {
              if (color == next_color)
                return false;
            } else {
              next_color = (color == Color::Red ? Color::Blue : Color::Red);
              q.push({edge, next_color});
            }
          }
        }
      }

      return true;
    }
};
