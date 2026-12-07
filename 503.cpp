#include <vector>


using namespace std;


struct Data {
    int i;
    int v;
};
const int N = 1e4;
Data st[N];
class Solution {
   public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1);
        int r = 0;
        st[r] = {0, nums[0]};
        for (int i = 1; i < n; i++) {
            while (r >= 0 && st[r].v < nums[i]) {
                res[st[r].i] = nums[i];
                r--;
            }
            st[++r] = {i, nums[i]};
        }
        for (int i = 0; i < n; i++) {
            while (r >= 0 && st[r].v < nums[i]) {
                res[st[r].i] = nums[i];
                r--;
            }
            if (r < 0) break;
        }
        return res;
    }
};
