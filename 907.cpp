#include <vector>


using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int N = 3e4;
struct Data {
    int v;
    int cnt;
};
Data st[N];
class Solution {
   public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        ll res = 0;
        int sum = 0;
        int r = -1;
        for (int i = 0; i < n; i++) {
            int c = 1;
            while (r >= 0 && st[r].v >= arr[i]) {
                sum = sum - (st[r].v - arr[i]) * st[r].cnt;
                c += st[r].cnt;
                r--;
            }
            st[++r] = {arr[i], c};
            sum += arr[i];
            res += sum;
            if (res >= MOD) {
                res -= MOD;
            }
        }
        return res;
    }
};
