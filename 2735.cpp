#include <set>
#include <vector>


using namespace std;


// TODO: optimize to O(n) based on lee's solution
#define ll long long
const int N = 1000;
ll arr[N];
class Solution {
   public:
    long long minCost(vector<int>& nums, int x) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            arr[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            arr[i] += (ll)x * i;
            ll cur = nums[i];
            arr[0] += cur;
            for (int shift = 1; shift < n; shift++) {
                ll tmp = nums[(i - shift + n) % n];
                cur = min(cur, tmp);
                arr[shift] += cur;
            }
        }
        ll res = arr[0];
        for (int i = 1; i < n; i++) {
            if (res > arr[i]) {
                res = arr[i];
            }
        }
        return res;
    }
};
