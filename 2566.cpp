#include <vector>


using namespace std;


class Solution {
   public:
    int minMaxDifference(int num) {
        vector<int> dg;
        while (num > 0) {
            dg.push_back(num % 10);
            num /= 10;
        }
        int a = dg[dg.size() - 1];
        int min = 0;
        for (int i = dg.size() - 1; i >= 0; i--) {
            if (dg[i] == a) {
                min = min * 10;
            } else {
                min = min * 10 + dg[i];
            }
        }
        int i = dg.size() - 1;
        int max = 0;
        while (i >= 0 && dg[i] == 9) {
            max = max * 10 + 9;
            i--;
        }
        if (i == -1) {
            return max - min;
        }
        a = dg[i];
        for (; i >= 0; i--) {
            if (dg[i] == a) {
                max = max * 10 + 9;
            } else {
                max = max * 10 + dg[i];
            }
        }
        return max - min;
    }
};
