using namespace std;


const int U = 31;
int basis[U];

class Solution {
   public:
    int maxXorSubsequences(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        for (int j = U - 1; j >= 0; j--) {
            basis[j] = 0;
        }
        for (int i = 0; i < n; i++) {
            for (int j = U - 1; j >= 0; j--) {
                int mask = 1 << j;
                if ((nums[i] & mask) == 0) {
                    continue;
                }
                if (basis[j] == 0) {
                    basis[j] = nums[i];
                    break;
                }
                nums[i] ^= basis[j];
            }
        }
        for (int i = U - 1; i >= 0; i--) {
            res = max(res, res ^ basis[i]);
        }
        return res;
    }
};
