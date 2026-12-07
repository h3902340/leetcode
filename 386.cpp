#include <vector>


using namespace std;


class Solution {
public:
    vector<int> lexicalOrder(int n) {
        vector<int> out(n);
        out[0] = 1;
        for (int i = 1; i < n; i++) {
            int prev = out[i - 1];
            int b = prev * 10;
            if (b > n) {
                if (prev == n) {
                    prev /= 10;
                }
                prev++;
                while (prev % 10 == 0) {
                    prev /= 10;
                }
                out[i] = prev;
            } else {
                out[i] = b;
            }
        }
        return out;
    }
};
