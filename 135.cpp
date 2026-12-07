#include <vector>


using namespace std;


class Solution {
   public:
    int candy(vector<int>& ratings) {
        int n = ratings.size();
        if (n == 1) {
            return 1;
        }
        int c = 1;
        int peak = 0;
        int cur = 1;
        int i = 0;
        while (i < n - 1 && ratings[i] == ratings[i + 1]) {
            c++;
            i++;
        }
        if (i == n - 1) {
            return c;
        }
        bool isUp = ratings[i] < ratings[i + 1];
        i++;
        for (; i < n - 1; i++) {
            cur++;
            if (ratings[i] == ratings[i + 1]) {
                if (peak == 0) {
                    c += cur;
                } else {
                    c += max(peak, cur);
                }
                cur = 0;
                peak = 0;
                continue;
            }
            if (ratings[i] < ratings[i + 1]) {
                if (!isUp) {
                    if (peak == 0) {
                        c += cur;
                    } else {
                        c += max(cur, peak);
                        peak = 0;
                    }
                    cur = 1;
                    isUp = true;
                } else {
                    c += cur;
                }
            } else {
                if (isUp) {
                    peak = cur;
                    c++;
                    cur = 1;
                    isUp = false;
                } else {
                    c += cur;
                }
            }
        }
        cur++;
        if (peak == 0) {
            c += cur;
        } else {
            c += max(cur, peak);
        }
        return c;
    }
};
