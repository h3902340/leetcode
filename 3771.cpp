using namespace std;


#define ll long long
class Solution {
   public:
    long long totalScore(int hp, vector<int>& damage,
                         vector<int>& requirement) {
        int n = damage.size();
        ll res = 0;
        if (hp - damage[0] >= requirement[0]) {
            res++;
        }
        for (int i = 1; i < n; i++) {
            damage[i] += damage[i - 1];
            int l = 0;
            int r = i;
            int left = i + 1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                int d = damage[i];
                if (mid > 0) {
                    d -= damage[mid - 1];
                }
                if (hp - d < requirement[i]) {
                    l = mid + 1;
                } else {
                    left = mid;
                    r = mid - 1;
                }
            }
            res += i - left + 1;
        }
        return res;
    }
};
