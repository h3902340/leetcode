#include <vector>
using namespace std;


#define LOG2(X) (8 * sizeof(int) - __builtin_clz(X))
const int N = 1e5;
const int H = LOG2(N);
const int BASE = 1 << H;
int tree[BASE << 1];

class Solution {
   public:
    int numOfUnplacedFruits(vector<int>& fruits, vector<int>& baskets) {
        int n = fruits.size();
        int b = BASE;
        for (int i = 0; i < n; i++) {
            tree[b + i] = baskets[i];
        }
        int h = 0;
        int pre = n;
        int cur = (pre + 1) >> 1;
        int c = b;
        while (pre != 1) {
            if (pre & 1) {
                tree[b + pre] = 0;
            }
            b >>= 1;
            int j = 0;
            for (int i = 0; i < cur; i++) {
                tree[b + i] = max(tree[c + j], tree[c + j + 1]);
                j += 2;
            }
            h++;
            pre = cur;
            cur = (cur + 1) >> 1;
            c >>= 1;
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            int a = fruits[i];
            int idx = b;
            if (tree[idx] < a) {
                res++;
                continue;
            }
            for (int j = 0; j < h; j++) {
                int leftIdx = idx << 1;
                int rightIdx = leftIdx + 1;
                if (tree[leftIdx] >= a) {
                    idx = leftIdx;
                    continue;
                }
                idx = rightIdx;
            }
            tree[idx] = 0;
            for (int j = 0; j < h; j++) {
                int nxt = idx >> 1;
                if (idx & 1) {
                    tree[nxt] = max(tree[idx - 1], tree[idx]);
                } else {
                    tree[nxt] = max(tree[idx], tree[idx + 1]);
                }
                idx = nxt;
            }
        }
        return res;
    }
};
