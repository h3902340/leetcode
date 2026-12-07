#include <vector>


using namespace std;


#define ll long long
struct Data {
    int val;
    int sum;
    int cnt;
    int begin;
    int end;
};
const int MOD = 1e9 + 7;
const int N = 1e5;
Data st[N];
class Solution {
   public:
    int totalStrength(vector<int>& strength) {
        int n = strength.size();
        int begin = 0;
        int end = 0;
        int res = 0;
        int r = -1;
        int prefix = 0;
        for (int i = 0; i < n; i++) {
            Data d;
            d.val = strength[i];
            d.sum = prefix;
            prefix = add(prefix, strength[i]);
            d.cnt = 1;
            while (r >= 0 && st[r].val > d.val) {
                d.sum = add(d.sum, st[r].sum);
                d.cnt += st[r].cnt;
                begin = sub(begin, st[r].begin);
                end = sub(end, st[r].end);
                r--;
            }
            d.end = mul(d.val, d.cnt);
            d.begin = mul(d.val, d.sum);
            st[++r] = d;
            begin = add(begin, d.begin);
            end = add(end, d.end);
            res = add(res, sub(mul(end, prefix), begin));
        }
        return res;
    }
    int add(int a, int b) {
        a += b;
        if (a >= MOD) {
            a -= MOD;
        }
        return a;
    }
    int sub(int a, int b) {
        a -= b;
        if (a < 0) {
            a += MOD;
        }
        return a;
    }
    int mul(int a, int b) { return (ll)a * b % MOD; }
};
