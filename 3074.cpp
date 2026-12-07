using namespace std;


const int U = 50;
int cnt[U + 1];

class Solution {
   public:
    int minimumBoxes(vector<int>& apple, vector<int>& capacity) {
        int n = apple.size();
        int m = capacity.size();
        int a = 0;
        for (int i = 0; i < n; i++) {
            a += apple[i];
        }
        int ma = 0;
        int mi = U + 1;
        for (int i = 0; i < m; i++) {
            cnt[capacity[i]]++;
            ma = max(ma, capacity[i]);
            mi = min(mi, capacity[i]);
        }
        int res = 0;
        for (int i = ma; i >= mi; i--) {
            int d = (a + i - 1) / i;
            if (cnt[i] < d) {
                a -= cnt[i] * i;
                res += cnt[i];
            } else {
                res += d;
                break;
            }
        }
        for (int i = 0; i < m; i++) {
            cnt[capacity[i]] = 0;
        }
        return res;
    }
};
