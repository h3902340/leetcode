#include <vector>


using namespace std;


class Solution {
   public:
    long long minOperations(vector<vector<int>>& queries) {
        long long res = 0;
        for (auto& e : queries) {
            long long sum = 0;
            int l = e[0];
            int r = e[1];
            long long a = 1;
            int b = 0;
            while (l <= r) {
                while (a <= l) {
                    a <<= 2;
                    b++;
                }
                if (a <= r) {
                    sum += (a - l) * b;
                    l = a;
                } else {
                    sum += (long long)(r - l + 1) * b;
                    break;
                }
            }
            res += (sum + 1) >> 1;
        }
        return res;
    }
};
