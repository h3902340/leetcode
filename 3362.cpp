#include <vector>


using namespace std;


const int NMAX = 1e5;
const int MMAX = 1e5;
int prefix[NMAX + 1];
vector<int> arr[NMAX];
class Solution {
   public:
    int maxRemoval(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int m = queries.size();
        for (int i = 0; i < n; i++) {
            prefix[i] = 0;
            arr[i].clear();
        }
        for (int i = 0; i < m; i++) {
            arr[queries[i][0]].push_back(queries[i][1]);
        }
        int res = m;
        int r = 0;
        priority_queue<int> pq;
        for (int j = 0; j < arr[r].size(); j++) {
            pq.push(arr[r][j]);
        }
        if (pq.size() < nums[0]) {
            return -1;
        }
        if (nums[0] > 0) {
            prefix[0] = nums[0];
            for (int j = 0; j < nums[0]; j++) {
                prefix[pq.top() + 1]--;
                pq.pop();
            }
            res -= nums[0];
        }
        for (int i = 1; i < n; i++) {
            r++;
            for (int j = 0; j < arr[r].size(); j++) {
                pq.push(arr[r][j]);
            }
            prefix[i] += prefix[i - 1];
            nums[i] -= prefix[i];
            if (nums[i] > 0) {
                prefix[i] += nums[i];
                for (int j = 0; j < nums[i]; j++) {
                    if (pq.empty()) {
                        return -1;
                    }
                    int t = pq.top();
                    if (t < i) {
                        return -1;
                    }
                    prefix[t + 1]--;
                    pq.pop();
                }
                res -= nums[i];
            }
        }
        return res;
    }
};
