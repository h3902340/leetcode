#include <vector>


using namespace std;


const int K = 1e4;
int fre[K];

class Solution {
   public:
    int subarraysDivByK(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i < k; i++) {
            fre[i] = 0;
        }
        int res = 0;
        int a = 0;
        for (int i = 0; i < n; i++) {
            a = (a + nums[i]) % k;
            if (a < 0) {
                a += k;
            }
            res += fre[a];
            fre[a]++;
        }
        res += fre[0];
        return res;
    }
};
