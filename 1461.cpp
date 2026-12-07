using namespace std;


class Solution {
   public:
    bool hasAllCodes(string s, int k) {
        int n = s.size();
        vector<bool> seen(1 << k);
        int cnt = 1 << k;
        for (int i = 0; i <= n - k; i++) {
            int v = 0;
            for (int j = 0; j < k; j++) {
                v = (v << 1) + s[i + j] - '0';
            }
            if (!seen[v]) {
                seen[v] = true;
                cnt--;
            }
        }
        return cnt == 0;
    }
};
