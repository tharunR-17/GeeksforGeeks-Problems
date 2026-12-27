class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        // code here
        if(n>2*(r-l)+1){
            return {-1};
        }
        vector<int>ans;
        int n2=r-l+1;
        if(n2>=n){
            ans.push_back(r-1);
            n--;
            while(n--){
                ans.push_back(r);
                r--;
            }
        }else{
            int n3=n-n2;
            for(int i=r-n3;i<r;i++){
                ans.push_back(i);
            }
            n= n-n3;
            while(n--){
                ans.push_back(r);
                r--;
            }
        }
        return ans;
    }
};

