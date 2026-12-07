using namespace std;


const int N = 1e5;
int q[N];
class Solution {
   public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        if (s[n - 1] == '1') {
            return false;
        }
        int l = 0;
        int r = 1;
        q[0] = 0;
        int v = 0;
        while (l < r) {
            int u = q[l++];
            int x = max(u + minJump, v);
            int y = min(u + maxJump, n - 1);
            for (v = x; v <= y; v++) {
                if (v == n - 1) {
                    return true;
                }
                if (s[v] == '0') {
                    q[r++] = v;
                }
            }
        }
        return false;
    }
};
