using namespace std;


#define ll long long
#define pa pair<ll, int>
const int N = 1e5;
int l[N];
int r[N];
ll s[N];

class Solution {
   public:
    int minimumPairRemoval(vector<int>& nums) {
        int n = nums.size();
        priority_queue<pa, vector<pa>, greater<pa>> pq;
        int bad = 0;
        for (int i = 0; i < n; i++) {
            l[i] = i - 1;
            r[i] = i + 1;
            s[i] = nums[i];
            if (i + 1 < n) {
                pq.emplace(nums[i] + nums[i + 1], i);
                if (nums[i] > nums[i + 1]) {
                    bad++;
                }
            }
        }
        int res = 0;
        while (bad > 0) {
            if (pq.empty()) {
                break;
            }
            pa t = pq.top();
            pq.pop();
            if (r[t.second] == n) {
                continue;
            }
            if (s[t.second] + s[r[t.second]] != t.first) {
                continue;
            }
            res++;
            ll tmp = s[t.second];
            s[t.second] = t.first;
            int nxt = r[r[t.second]];
            if (nxt < n) {
                pq.emplace(s[t.second] + s[nxt], t.second);
                if (s[r[t.second]] > s[nxt]) {
                    if (s[t.second] <= s[nxt]) {
                        bad--;
                    }
                } else {
                    if (s[t.second] > s[nxt]) {
                        bad++;
                    }
                }
                l[nxt] = t.second;
            }
            int pre = l[t.second];
            if (pre >= 0) {
                pq.emplace(s[pre] + s[t.second], pre);
                if (s[pre] > tmp) {
                    if (s[pre] <= s[t.second]) {
                        bad--;
                    }
                } else {
                    if (s[pre] > s[t.second]) {
                        bad++;
                    }
                }
            }
            if (tmp > s[r[t.second]]) {
                bad--;
            }
            r[r[t.second]] = n;
            l[r[t.second]] = -1;
            r[t.second] = nxt;
        }
        return res;
    }
};
