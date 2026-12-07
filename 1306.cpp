using namespace std;


const int N = 5e4;
int q[N];
bool vis[N];
class Solution {
   public:
    bool canReach(vector<int>& arr, int start) {
        if (arr[start] == 0) {
            return true;
        }
        int n = arr.size();
        for (int i = 0; i < n; i++) {
            vis[i] = 0;
        }
        int l = 0;
        int r = 1;
        q[0] = start;
        vis[start] = 1;
        while (l < r) {
            int u = q[l++];
            int x = u - arr[u];
            int y = u + arr[u];
            if (x >= 0) {
                if (arr[x] == 0) {
                    return true;
                }
                if (!vis[x]) {
                    q[r++] = x;
                    vis[x] = 1;
                }
            }
            if (y < n) {
                if (arr[y] == 0) {
                    return true;
                }
                if (!vis[y]) {
                    q[r++] = y;
                    vis[y] = 1;
                }
            }
        }
        return false;
    }
};
