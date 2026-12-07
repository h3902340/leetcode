class Solution {
public:
    int minimumSwaps(vector<int>& nums) {
        int n=nums.size();
        int c=0;
        for(int i=0;i<n;i++){
            if(nums[i]==0){
                c++;
            }
        }
        for(int i=n-c;i<n;i++){
            if(nums[i]==0){
                c--;
            }
        }
        return c;
    }
};