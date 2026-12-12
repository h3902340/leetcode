using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int K = 2000;
// running length
vector<int> rl;
vector<int> pre(K - 1);
vector<int> cur(K - 1);
class Solution {
   public:
    int possibleStringCount(string word, int k) {
        int total = calcRL(word);
        int sz = rl.size();
        int goal = k - 1 - sz;
        if (goal < 0) {
            return total;
        }
        int cap = min(goal, rl[0] - 1);
        pre[0] = 1;
        for (int x = 1; x <= cap; x++) {
            pre[x] = 1;
            pre[x] = add(pre[x], pre[x - 1]);
        }
        for (int x = cap + 1; x <= goal; x++) {
            pre[x] = 0;
            pre[x] = add(pre[x], pre[x - 1]);
        }
        for (int i = 1; i < sz; i++) {
            cur[0] = 1;
            for (int x = 1; x <= goal; x++) {
                int cap = min(x, rl[i] - 1);
                cur[x] = pre[x];
                if (x != cap) {
                    cur[x] = sub(cur[x], pre[x - cap - 1]);
                }
                cur[x] = add(cur[x], cur[x - 1]);
            }
            swap(pre, cur);
        }
        return sub(total, pre[goal]);
    }
    int calcRL(string &word) {
        int n = word.size();
        rl.clear();
        int total = 1;
        int i = 0;
        while (i < n) {
            int j = i + 1;
            for (; j < n; j++) {
                if (word[i] != word[j]) {
                    break;
                }
            }
            int len = j - i;
            rl.push_back(len);
            total = mul(total, len);
            i = j;
        }
        return total;
    }
    int mul(int a, int b) {
        if (a == 0 || b == 0) {
            return 0;
        }
        return (ll)a * b % MOD;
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
};
