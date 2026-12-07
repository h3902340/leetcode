using namespace std;


class Solution {
   public:
    bool checkOnesSegment(string s) {
        int n = s.size();
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                a = 0;
            } else {
                if (a == 0) {
                    b++;
                }
                a++;
            }
            if (b == 2) {
                return false;
            }
        }
        return true;
    }
};
