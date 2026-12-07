#include <vector>


using namespace std;


const int MOD = 1e9 + 7;
const int N = 1e5;
int twoPower[N];
bool isInit = false;
static void init() {
    if (isInit) return;
    twoPower[0] = 1;
    for (int i = 1; i < N; i++) {
        twoPower[i] = twoPower[i - 1] << 1;
        if (twoPower[i] >= MOD) {
            twoPower[i] -= MOD;
        }
    }
    isInit = true;
}
class Solution {
   public:
    int numSubseq(vector<int>& nums, int target) {
        init();
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int res = 0;
        for (int i = 0; i < n; i++) {
            int a = target - nums[i];
            int l = i;
            int r = n - 1;
            int max = -1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (nums[mid] > a) {
                    r = mid - 1;
                } else {
                    max = mid;
                    l = mid + 1;
                }
            }
            if (max == -1) break;
            res += twoPower[max - i];
            if (res >= MOD) {
                res -= MOD;
            }
        }
        return res;
    }
};
