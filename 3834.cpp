using namespace std;


#define ll long long
const int N = 1e5;
int nxt[N];
int pre[N];
class Solution {
   public:
    vector<long long> mergeAdjacent(vector<int>& nums) {
        int n = nums.size();
        vector<ll> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = nums[i];
            nxt[i] = i + 1;
            pre[i] = i - 1;
        }
        int i = 0;
        int len = n;
        while (i < n) {
            if (nxt[i] == n) {
                break;
            }
            if (res[i] == res[nxt[i]]) {
                res[i] = res[i] << 1;
                int j = nxt[nxt[i]];
                nxt[i] = j;
                if (j < n) {
                    pre[j] = i;
                }
                if (pre[i] >= 0) {
                    i = pre[i];
                }
            } else {
                i = nxt[i];
            }
        }
        i = 0;
        int j = 0;
        while (i < n) {
            res[j++] = res[i];
            i = nxt[i];
        }
        res.resize(j);
        return res;
    }
};
