using namespace std;


class Solution {
   public:
    int countMonobit(int n) {
        int res = 1;
        int a = 1;
        while (a <= n) {
            res++;
            a = (a << 1) + 1;
        }
        return res;
    }
};
