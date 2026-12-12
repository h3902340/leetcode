#include <vector>


using namespace std;


struct Data {
    int used;
    long long quot;
    int index;
};
const int NMAX = 12;
Data q[1 << (NMAX + 1)];

class Solution {
   public:
    bool checkEqualPartitions(vector<int>& nums, long long target) {
        int n = nums.size();
        int l = 0;
        int r = 0;
        int i = 0;
        while (i < n && target % nums[i] != 0) {
            i++;
        }
        if (i == n) return false;
        q[r] = {1 << i, target / nums[i], i};
        r++;
        while (l < r) {
            int f = q[l].used;
            long long f_quot = q[l].quot;
            int f_index = q[l].index;
            l++;
            if (f_quot == 1) {
                long long tmp = target;
                for (int i = 0; i < n; i++) {
                    if (!(f & (1 << i))) {
                        if (tmp % nums[i] != 0) return false;
                        tmp /= nums[i];
                    }
                }
                if (tmp > 1) {
                    return false;
                }
                return true;
            }
            if (f_quot == 0) continue;
            for (int i = f_index + 1; i < n; i++) {
                int m = 1 << i;
                if (!(f & m)) {
                    if (f_quot % nums[i] != 0) continue;
                    q[r].used = f | m;
                    q[r].quot = f_quot / nums[i];
                    q[r].index = i;
                    r++;
                }
            }
        }
        return false;
    }
};
