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
    int numSub(string s) {
        int n = s.size();
        int cnt = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                cnt = 0;
            } else {
                cnt++;
            }
            res = add(res, cnt);
        }
        return res;
    }
};
