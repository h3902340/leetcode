#include <vector>


using namespace std;


const int N = 5e4;
int memo[N];

class Solution {
   public:
    string stoneGameIII(vector<int>& stoneValue) {
        int n = stoneValue.size();
        for (int i = 0; i < n; i++) {
            memo[i] = INT32_MIN;
        }
        for (int i = 1; i < n; i++) {
            stoneValue[i] += stoneValue[i - 1];
        }
        int a = dfs(0, n, stoneValue);
        int b = stoneValue[n - 1] - a;
        if (a > b) {
            return "Alice";
        }
        if (a < b) {
            return "Bob";
        }
        return "Tie";
    }
    int dfs(int i, int n, vector<int>& stoneValue) {
        if (memo[i] != INT32_MIN) {
            return memo[i];
        }
        int sum = stoneValue[n - 1];
        if (i > 0) {
            sum -= stoneValue[i - 1];
        }
        int res = INT32_MIN;
        for (int j = 1; j <= 3; j++) {
            if (i + j == n) {
                if (res < sum) {
                    res = sum;
                }
                break;
            }
            int a = sum - dfs(i + j, n, stoneValue);
            if (res < a) {
                res = a;
            }
        }
        memo[i] = res;
        return res;
    }
};
