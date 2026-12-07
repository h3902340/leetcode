using namespace std;


const int MOD = 1e9 + 7;
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}

class Solution {
   public:
    int numberOfWays(string corridor) {
        int n = corridor.size();
        int cnt = 0;
        int res = 1;
        for (int i = 0; i < n; i++) {
            if (corridor[i] == 'S') {
                if (cnt == 2) {
                    cnt = 1;
                } else {
                    cnt++;
                }
                continue;
            }
            if (cnt == 2) {
                int b = 0;
                while (i < n && corridor[i] == 'P') {
                    b = add(b, res);
                    i++;
                }
                if (i == n) {
                    return res;
                }
                res = add(res, b);
                cnt = 1;
            }
        }
        if (cnt == 2) {
            return res;
        }
        return 0;
    }
};
