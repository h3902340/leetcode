using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int D = 31;
int prefix[D];
int inverse[D];
int mul(int a, int b) { return (ll)a * b % MOD; }
int pow(int a, int b) {
    if (a == 0) return 0;
    if (a == 1) return 1;
    if (b == 0) return 1;
    if (b & 1) {
        int temp = pow(a, b - 1);
        return mul(a, temp);
    }
    int temp = pow(a, b >> 1);
    return mul(temp, temp);
}
int inv(int a) { return pow(a, MOD - 2); }

class Solution {
   public:
    vector<int> productQueries(int n, vector<vector<int>>& queries) {
        int i = 0;
        int a = n & -n;
        prefix[i] = a;
        inverse[i] = inv(a);
        i++;
        n ^= a;
        while (n > 0) {
            int a = n & -n;
            prefix[i] = mul(prefix[i - 1], a);
            inverse[i] = inv(prefix[i]);
            i++;
            n ^= a;
        }
        int m = queries.size();
        vector<int> res(m);
        for (int k = 0; k < m; k++) {
            int l = queries[k][0];
            int r = queries[k][1];
            res[k] = prefix[r];
            if (l > 0) {
                res[k] = mul(res[k], inverse[l - 1]);
            }
        }
        return res;
    }
};
