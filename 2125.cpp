using namespace std;


class Solution {
   public:
    int numberOfBeams(vector<string>& bank) {
        int n = bank.size();
        int res = 0;
        int pre = 0;
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur = 0;
            for (auto& c : bank[i]) {
                if (c == '1') {
                    cur++;
                }
            }
            if (cur == 0) {
                continue;
            }
            res += pre * cur;
            pre = cur;
        }
        return res;
    }
};
