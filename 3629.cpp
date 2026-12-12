using namespace std;


const int N = 1e5;
const int U = 1e6;
struct Data {
    int i;
    int d;
};
bool isInit = false;
bool prime[U + 1];
void init() {
    memset(prime, 1, sizeof(prime));
    prime[0] = 0;
    prime[1] = 0;
    for (int i = 2; i * i <= U; i++) {
        if (prime[i]) {
            for (int j = i * 2; j <= U; j += i) {
                prime[j] = 0;
            }
        }
    }
}
Data q[N];
bool vis[N];
bool check[U + 1];
vector<int> has[U + 1];
class Solution {
   public:
    int minJumps(vector<int>& nums) {
        if (!isInit) {
            init();
            isInit = true;
        }
        int n = nums.size();
        if (n == 1) {
            return 0;
        }
        int mx = 0;
        for (int i = 0; i < n; i++) {
            mx = max(mx, nums[i]);
            vis[i] = 0;
        }
        for (int i = 0; i <= mx; i++) {
            has[i].clear();
            check[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            has[nums[i]].push_back(i);
        }
        q[0] = {0, 0};
        vis[0] = 1;
        int l = 0;
        int r = 1;
        while (l < r) {
            Data u = q[l++];
            int p = nums[u.i];
            if (prime[p] && !check[p]) {
                for (int i = p; i <= mx; i += p) {
                    for (auto& h : has[i]) {
                        if (h == n - 1) {
                            return u.d + 1;
                        }
                        if (vis[h]) {
                            continue;
                        }
                        q[r++] = {h, u.d + 1};
                        vis[h] = 1;
                    }
                }
                check[p] = 1;
            }
            if (u.i > 0) {
                if (!vis[u.i - 1]) {
                    q[r++] = {u.i - 1, u.d + 1};
                    vis[u.i - 1] = 1;
                }
            }
            if (u.i + 1 < n) {
                if (u.i + 1 == n - 1) {
                    return u.d + 1;
                }
                if (!vis[u.i + 1]) {
                    q[r++] = {u.i + 1, u.d + 1};
                    vis[u.i + 1] = 1;
                }
            }
        }
        return -1;
    }
};
