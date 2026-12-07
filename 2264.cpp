using namespace std;


class Solution {
   public:
    string largestGoodInteger(string num) {
        int n = num.size();
        int c = 1;
        char d = num[0];
        char best = 0;
        for (int i = 1; i < n; i++) {
            if (d == num[i]) {
                c++;
                if (c == 3) {
                    if (best < d) {
                        best = d;
                    }
                    i++;
                    if (i < n) {
                        c = 1;
                        d = num[i];
                    }
                }
            } else {
                c = 1;
                d = num[i];
            }
        }
        if (best == 0) {
            return "";
        }
        string res(3, best);
        return res;
    }
};
