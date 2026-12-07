#include <vector>


using namespace std;


struct Data {
    int u;
    int i;
};
const int N = 1000;
Data arr[N];
bool pick[N];
class Solution {
   public:
    vector<int> maxSubsequence(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            arr[i] = {nums[i], i};
        }
        for (int i = 0; i < n; i++) {
            pick[i] = false;
        }
        auto cmp = [&](Data a, Data b) { return a.u > b.u; };
        sort(begin(arr), begin(arr) + n, cmp);
        for (int i = 0; i < k; i++) {
            pick[arr[i].i] = true;
        }
        vector<int> res(k);
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (pick[i]) {
                res[j++] = nums[i];
                if (j == n) {
                    break;
                }
            }
        }
        return res;
    }
};
