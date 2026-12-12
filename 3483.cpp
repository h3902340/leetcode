#include <vector>


using namespace std;


const int N = 3;
const int D = 10;
bool memo[D][D][D];

class Solution {
   public:
    int totalNumbers(vector<int>& digits) {
        int res = 0;
        int n = digits.size();
        for (int i = 0; i < D; i++) {
            for (int j = 0; j < D; j++) {
                for (int k = 0; k < D; k++) {
                    memo[i][j][k] = false;
                }
            }
        }
        int dg[N];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    dg[0] = digits[i];
                    dg[1] = digits[j];
                    dg[2] = digits[k];
                    res += perm(0, dg);
                }
            }
        }
        return res;
    }
    int perm(int i, int digits[N]) {
        if (i == N) {
            if (digits[0] == 0) return 0;
            if (digits[2] & 1) return 0;
            if (memo[digits[0]][digits[1]][digits[2]]) {
                return 0;
            }
            memo[digits[0]][digits[1]][digits[2]] = true;
            return 1;
        }
        int res = 0;
        for (int j = i; j < N; j++) {
            swap(digits[i], digits[j]);
            res += perm(i + 1, digits);
            swap(digits[i], digits[j]);
        }
        return res;
    }
};
