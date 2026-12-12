#include <vector>


using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int U = 1e5;
int fre[U + 1];
ll fre2[U + 1];

class Solution {
   public:
    int specialTriplets(vector<int>& nums) {
        ll res = 0;
        for (auto& e : nums) {
            res += fre2[e];
            int e2 = e << 1;
            if (e2 <= U) {
                fre2[e2] += fre[e2];
            }
            fre[e]++;
        }
        for (auto& e : nums) {
            fre[e] = 0;
            int e2 = e << 1;
            if (e2 <= U) {
                fre2[e2] = 0;
            }
        }
        return res % MOD;
    }
};
