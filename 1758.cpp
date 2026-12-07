using namespace std;


class Solution {
   public:
    int minOperations(string s) {
        int n = s.size();
        int a0 = 0;
        int a1 = 0;
        int b0 = 0;
        int b1 = 0;
        for (int i = 0; i < n; i += 2) {
            if (s[i] == '0') {
                a0++;
            } else {
                a1++;
            }
        }
        for (int i = 1; i < n; i += 2) {
            if (s[i] == '0') {
                b0++;
            } else {
                b1++;
            }
        }
        return min(a0 + b1, a1 + b0);
    }
};
