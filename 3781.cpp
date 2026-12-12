using namespace std;


#define ll long long

class Solution {
   public:
    long long maximumScore(vector<int>& nums, string s) {
        int n = nums.size();
        ll res = 0;
        priority_queue<int> pq;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                pq.push(nums[i]);
                continue;
            }
            if (pq.empty()) {
                res += nums[i];
                continue;
            }
            if (pq.top() > nums[i]) {
                res += pq.top();
                pq.pop();
                pq.push(nums[i]);
            } else {
                res += nums[i];
            }
        }
        return res;
    }
};
