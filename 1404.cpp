using namespace std;


class Solution {
   public:
    int numSteps(string s) {
        int n = s.size();
        bool flip = false;
        int res = 0;
        for (int i = n - 1; i >= 1; i--) {
            if (s[i] == '0') {
                if (flip) {
                    res += 2;
                } else {
                    res++;
                }
            } else {
                if (flip) {
                    res++;
                } else {
                    res += 2;
                    flip = true;
                }
            }
        }
        if (flip) {
            res++;
        }
        return res;
    }
};
