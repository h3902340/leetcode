using namespace std;


class Solution {
public:
    int minAllOneMultiple(int k) {
        if (k % 2 == 0 || k % 5 == 0) {
            return -1;
        }
        int a = 11;
        int res = 2;
        while (a % k != 0) {
            a = (a % k) * 10 + 1;
            res++;
        }
        return res;
    }
};
