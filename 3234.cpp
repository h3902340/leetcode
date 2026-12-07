using namespace std;


const int N = 4e4;
int pre[N + 1];
// time: O(Nsqrt(N)), space: O(N)
class Solution {
   public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        int res = 0;
        int sz = 1;
        int cnt = 0;
        pre[0] = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                pre[sz] = cnt;
                pre[sz] += pre[sz - 1];
                if (cnt > 0) {
                    res += (((cnt + 1) * cnt) >> 1);
                    cnt = 0;
                }
                sz++;
            } else {
                cnt++;
            }
        }
        pre[sz] = cnt;
        pre[sz] += pre[sz - 1];
        if (cnt > 0) {
            res += (((cnt + 1) * cnt) >> 1);
        }
        sz++;
        if (res == 0) {
            return 0;
        }
        for (int z = 1; z < sz; z++) {
            int one = z * z;
            if (z + one > n) {
                break;
            }
            for (int i = 1; i + z < sz; i++) {
                if (pre[i + z] - pre[i - 1] < one) {
                    continue;
                }
                int d = one - (pre[i + z - 1] - pre[i]);
                int l = pre[i] - pre[i - 1] + 1;
                int r = pre[i + z] - pre[i + z - 1] + 1;
                if (d > 0) {
                    if (l > d) {
                        res += (l - d) * r;
                    }
                    int ll = min(l, d);
                    int rr = r - d + ll;
                    int h = min(ll, rr);
                    res += rr * h - ((h + 1) * h >> 1);
                } else {
                    res += l * r;
                }
            }
        }
        return res;
    }
};
