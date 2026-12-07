using namespace std;


class Solution {
   public:
    int countCollisions(string& directions) {
        int n = directions.size();
        char pre = directions[0];
        int r = 0;
        if (pre == 'R') {
            r++;
        }
        int res = 0;
        for (int i = 1; i < n; i++) {
            if (directions[i] == 'L') {
                if (pre == 'L') {
                    continue;
                }
                if (pre == 'S') {
                    res++;
                } else {
                    res += 1 + r;
                    r = 0;
                    pre = 'S';
                }
            } else if (directions[i] == 'S') {
                if (pre == 'L') {
                    pre = 'S';
                    continue;
                }
                if (pre == 'S') {
                    continue;
                }
                res += r;
                pre = 'S';
                r = 0;
            } else {
                r++;
                if (pre == 'L') {
                    pre = 'R';
                    continue;
                }
                if (pre == 'S') {
                    pre = 'R';
                }
            }
        }
        return res;
    }
};
