#include <vector>


using namespace std;


const int LO = 0;
const int HI = 1e5;
bitset<100001> mp;
class Solution {
   public:
    int partitionArray(vector<int> &nums, int k) {
        int n = nums.size();
        mp.reset();
        int minV = HI + 1;
        int maxV = LO - 1;
        for (auto e : nums) {
            mp[e] = true;
            if (minV > e) {
                minV = e;
            }
            if (maxV < e) {
                maxV = e;
            }
        }
        int res = 1;
        int cur = minV;
        for (int i = minV + k + 1; i <= maxV; i++) {
            if (mp[i] > 0) {
                res++;
                i += k;
            }
        }
        return res;
    }
};
