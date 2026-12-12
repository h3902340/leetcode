#include <set>
#include <vector>


using namespace std;


const int N = 1e5;
int odd[N];
class Solution {
   public:
    int minSwaps(vector<int> &nums) {
        int n = nums.size();
        int oddCnt = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] & 1) {
                odd[oddCnt++] = i;
            }
        }
        int evenCnt = n - oddCnt;
        if (evenCnt == oddCnt + 1) {
            int res = 0;
            int j = 1;
            for (int i = 0; i < oddCnt; i++) {
                res += abs(j - odd[i]);
                j += 2;
            }
            return res;
        }
        if (oddCnt == evenCnt + 1) {
            int res = 0;
            int j = 0;
            for (int i = 0; i < oddCnt; i++) {
                res += abs(j - odd[i]);
                j += 2;
            }
            return res;
        }
        if (oddCnt == evenCnt) {
            int res = 0;
            int j = 0;
            for (int i = 0; i < oddCnt; i++) {
                res += abs(j - odd[i]);
                j += 2;
            }
            int res2 = 0;
            j = 1;
            for (int i = 0; i < oddCnt; i++) {
                res2 += abs(j - odd[i]);
                j += 2;
            }
            return min(res, res2);
        }
        return -1;
    }
};
