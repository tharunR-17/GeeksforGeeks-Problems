class Solution {
  private:
    vector<set<int>> vec;
    vector<int> inBound;
    int n;
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        n = adj.size();
        vec.resize(n,set<int>());
        inBound.resize(n,0);
        
        for(int node=0; node<n; node++ ){
            for(auto & adjNode : adj[node]){
                inBound[adjNode]++;
            }
        }
        
        queue<int> q;
        
        for(int node=0; node<n; node++){
            if(inBound[node]==0) q.push(node);
        }

        while(!q.empty()){
            int node = q.front();
            q.pop();
            
            for(int adjNode : adj[node]){
                inBound[adjNode]--;
                if(inBound[adjNode]==0){
                    q.push(adjNode);
                }
                
                for(int val : vec[node]){
                    vec[adjNode].insert(val);
                }
                
                vec[adjNode].insert(node);
            }
        }
        
        vector<vector<int>> res(n);
        for(int node=0; node<n; node++){
            for(int val : vec[node])
                res[node].push_back(val);
        }
        
        return res;
    }
};
