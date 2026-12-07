struct Data{
    int j;
    int a;
    bool operator>(const Data& rhs) const { return a > rhs.a; }
};
class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        int n = nums.size();
        priority_queue<Data,vector<Data>,greater<Data>>pq1;
        priority_queue<Data,vector<Data>,greater<Data>>pq2;
        for(int i=0;i<n;i++){
            nums[i]%=k;
        }
        for (int j = 0; j < k; j++) {
            int a=0;
            for (int i = 0; i < n; i += 2) {
                if(nums[i]>j){
                    a+=min(nums[i]-j,k-nums[i]+j);
                }else{
                    a+=min(j-nums[i],nums[i]+k-j);
                }
            }
            pq1.push({j,a});
        }
        for (int j = 0; j < k; j++) {
            int a=0;
            for (int i = 1; i < n; i += 2) {
                if(nums[i]>j){
                    a+=min(nums[i]-j,k-nums[i]+j);
                }else{
                    a+=min(j-nums[i],nums[i]+k-j);
                }
            }
            pq2.push({j,a});
        }
        if(pq1.top().j==pq2.top().j){
            int a1=pq1.top().a;pq1.pop();
            int a2=pq1.top().a;
            int a3=pq2.top().a;pq2.pop();
            int a4=pq2.top().a;
            return min(a1+a4,a2+a3);
        }
        return pq1.top().a+pq2.top().a;
    }
};