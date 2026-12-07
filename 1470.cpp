class Solution {
public:
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int>res(n<<1);
        int k=0;
        for(int i=0;i<n;i++){
            res[k++]=nums[i];
            res[k++]=nums[n+i];
        }
        return res;
    }
};