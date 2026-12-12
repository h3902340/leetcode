#include <vector>


using namespace std;


const int MOD = 1e9 + 7;
const int N = 1e5;
bool isInit = false;
int fac[N];
static void init() {
    if (isInit) return;
    fac[0] = 1;
    for (int i = 1; i < N; i++) {
        fac[i] = (long long)fac[i - 1] * i % MOD;
    }
    isInit = true;
}

class Solution {
   public:
    int countPermutations(vector<int>& complexity) {
        init();
        int n = complexity.size();
        for (int i = 1; i < n; i++) {
            if (complexity[0] >= complexity[i]) {
                return 0;
            }
        }
        return fac[n - 1];
    }
};
