using namespace std;


#define ll long long
int arr[16];
int grid[4][4];
bool isPath[16];
ll memo[16][10][2];
class Solution {
   public:
    ll countGoodIntegersOnPath(ll l, ll r, string directions) {
        return f(r, directions) - f(l - 1, directions);
    }
    ll f(ll r, string& directions) {
        int d = 15;
        while (r > 0) {
            arr[d--] = r % 10;
            r /= 10;
        }
        for (; d >= 0; d--) {
            arr[d] = 0;
        }
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                grid[i][j] = arr[15 - i * 4 - j];
            }
        }
        for (int i = 1; i < 16; i++) {
            isPath[i] = false;
        }
        isPath[0] = true;
        int x = 0;
        int y = 0;
        for (int i = 0; i < 6; i++) {
            if (directions[i] == 'R') {
                isPath[x * 4 + (++y)] = true;
            } else {
                isPath[(++x) * 4 + y] = true;
            }
        }
        memset(memo, -1, sizeof(memo));
        return g(0, 0, 0);
    }
    ll g(int i, int pre, bool free) {
        if (i == 16) {
            return 1;
        }
        if (memo[i][pre][free] != -1) {
            return memo[i][pre][free];
        }
        ll res = 0;
        int hi = free ? 9 : arr[i];
        int lo = isPath[i] ? pre : 0;
        for (int j = lo; j < hi; j++) {
            if (isPath[i]) {
                res += g(i + 1, j, true);
            } else {
                res += g(i + 1, pre, true);
            }
        }
        if (lo <= hi) {
            if (isPath[i]) {
                res += g(i + 1, hi, free);
            } else {
                res += g(i + 1, pre, free);
            }
        }
        memo[i][pre][free] = res;
        return res;
    }
};
