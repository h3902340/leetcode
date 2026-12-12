using namespace std;


#define ll long long
const int N = 16;
int d[N];
int sz;
bool good[136];
bool isInit = false;
ll memo[N][10][4][136];
void init() {
    memset(memo, -1, sizeof(memo));
    for (int i = 0; i < 10; i++) {
        good[i] = true;
    }
    for (int i = 1; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            good[i * 10 + j] = true;
        }
        for (int j = i - 1; j >= 0; j--) {
            good[i * 10 + j] = true;
        }
    }
    for (int i = 3; i < 10; i++) {
        good[120 + i] = true;
    }
    for (int i = 4; i < 6; i++) {
        good[130 + i] = true;
    }
}
class Solution {
   public:
    long long countFancy(long long l, long long r) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return f(r) - f(l - 1);
    }
    ll f(ll r) {
        if (r < 10) {
            return r + 1;
        }
        sz = 0;
        while (r > 0) {
            d[sz++] = r % 10;
            r /= 10;
        }
        ll res = 0;
        int i = sz - 1;
        for (int j = 0; j <= d[i]; j++) {
            bool free = j < d[i];
            res += dfs(i - 1, j, 0, j, free);
        }
        return res;
    }
    ll dfs(int i, int pre, int dir, int s, bool free) {
        if (free && memo[i][pre][dir][s] != -1) {
            return memo[i][pre][dir][s];
        }
        int cap = free ? 9 : d[i];
        if (i == 0) {
            ll res = 0;
            for (int j = 0; j <= cap; j++) {
                if (dir == 0) {
                    if (j != pre) {
                        res++;
                        continue;
                    }
                } else if (dir == 1) {
                    if (j > pre) {
                        res++;
                        continue;
                    }
                } else if (dir == 2) {
                    if (j < pre) {
                        res++;
                        continue;
                    }
                }
                if (good[s + j]) {
                    res++;
                }
            }
            if (free) {
                memo[i][pre][dir][s] = res;
            }
            return res;
        }
        ll res = 0;
        if (dir == 0) {
            if (pre == 0) {
                for (int j = 0; j <= cap; j++) {
                    res += dfs(i - 1, j, 0, s + j, free || j < d[i]);
                }
            } else {
                int cap2 = min(pre - 1, cap);
                for (int j = 0; j <= cap; j++) {
                    if (j >= pre + 1 && j <= cap) {
                        res += dfs(i - 1, j, 1, s + j, free || j < d[i]);
                    } else if (j <= cap2) {
                        res += dfs(i - 1, j, 2, s + j, free || j < d[i]);
                    } else {
                        res += dfs(i - 1, j, 3, s + j, free || j < d[i]);
                    }
                }
            }
        } else if (dir == 1) {
            int cap2 = min(pre, cap);
            for (int j = 0; j <= cap2; j++) {
                res += dfs(i - 1, j, 3, s + j, free || j < d[i]);
            }
            for (int j = pre + 1; j <= cap; j++) {
                res += dfs(i - 1, j, 1, s + j, free || j < d[i]);
            }
        } else if (dir == 2) {
            int cap2 = min(pre - 1, cap);
            for (int j = 0; j <= cap2; j++) {
                res += dfs(i - 1, j, 2, s + j, free || j < d[i]);
            }
            for (int j = cap2 + 1; j <= cap; j++) {
                res += dfs(i - 1, j, 3, s + j, free || j < d[i]);
            }
        } else {
            for (int j = 0; j <= cap; j++) {
                res += dfs(i - 1, j, 3, s + j, free || j < d[i]);
            }
        }
        if (free) {
            memo[i][pre][dir][s] = res;
        }
        return res;
    }
};
