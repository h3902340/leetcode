using namespace std;


const int N = 1e5;
int avail[N];
int evenCnt[N];
class Solution {
   public:
    vector<int> kthRemainingInteger(vector<int>& nums,
                                    vector<vector<int>>& queries) {
        int n = nums.size();
        int q = queries.size();
        int c = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] % 2 == 0) {
                c++;
            }
            avail[i] = nums[i] / 2 - c;
            evenCnt[i] = c;
        }
        vector<int> res(q);
        for (int i = 0; i < q; i++) {
            int l = queries[i][0];
            int r = queries[i][1];
            int k = queries[i][2];
            int d = 0;
            if (l > 0) {
                d = evenCnt[l - 1];
            }
            int x = -1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (avail[mid] + d < k) {
                    l = mid + 1;
                } else {
                    x = mid;
                    r = mid - 1;
                }
            }
            if (x == -1) {
                r = queries[i][1];
                res[i] = (k - avail[r] - d) * 2 + nums[r];
                if (res[i] % 2 == 1) {
                    res[i]--;
                }
            } else {
                res[i] = nums[x] - 2 - (avail[x] + d - k) * 2;
                if (res[i] % 2 == 1) {
                    res[i]++;
                }
            }
        }
        return res;
    }
};
