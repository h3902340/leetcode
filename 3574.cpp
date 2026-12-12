#include <vector>


using namespace std;


#define ll long long

class Solution {
   public:
    long long maxGCDScore(vector<int>& nums, int k) {
        int n = nums.size();
        ll res = 1;
        for (int i = 0; i < n; i++) {
            int a = nums[i];
            int b = twoFactor(nums[i]);
            int c = 1;
            int m = 1;
            if (c <= k) {
                m = 2;
            }
            ll score = (ll)a * m;
            if (res < score) {
                res = score;
            }
            for (int l = 1; i + l < n; l++) {
                a = gcd(a, nums[i + l]);
                int btemp = twoFactor(nums[i + l]);
                if (b == btemp) {
                    c++;
                } else if (b > btemp) {
                    b = btemp;
                    c = 1;
                }
                m = 1;
                if (c <= k) {
                    m = 2;
                }
                score = (ll)a * (l + 1) * m;
                if (res < score) {
                    res = score;
                }
            }
        }
        return res;
    }
    int gcd(int a, int b) {
        while (a != 0) {
            if (a < b) {
                swap(a, b);
            }
            a = a % b;
        }
        return b;
    }
    int twoFactor(int a) {
        int res = 0;
        while (!(a & 1)) {
            res++;
            a >>= 1;
        }
        return res;
    }
};
