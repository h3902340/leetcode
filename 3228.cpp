using namespace std;


class Solution {
   public:
    int maxOperations(string s) {
        int n = s.size();
        int cnt = 0;
        int acc = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                if (cnt > 0) {
                    acc += cnt;
                    cnt = 0;
                    res += acc;
                }
            } else {
                cnt++;
            }
        }
        return res;
    }
};
