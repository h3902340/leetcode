using namespace std;


class Solution {
   public:
    int maxTotalFruits(vector<vector<int>>& fruits, int startPos, int k) {
        int n = fruits.size();
        for (int i = 1; i < n; i++) {
            fruits[i][1] += fruits[i - 1][1];
        }
        int i = findLeft(fruits, startPos - k, n, false);
        int j = findLeft(fruits, startPos, n, true);
        int res = 0;
        if (j >= 0) {
            res = fruits[j][1];
        }
        if (i >= 0) {
            res -= fruits[i][1];
        }
        j++;
        while (j < n) {
            int left = startPos - fruits[i + 1][0];
            int right = fruits[j][0] - startPos;
            if (left < 0) {
                if (k < right) {
                    break;
                }
            } else if (k < left + right * 2 && k < right + left * 2) {
                i++;
                continue;
            }
            int a = fruits[j][1];
            if (i >= 0) {
                a -= fruits[i][1];
            }
            res = max(res, a);
            j++;
        }
        return res;
    }
    int findLeft(vector<vector<int>>& fruits, int i, int n, bool inclusive) {
        int l = 0;
        int r = n - 1;
        int res = -1;
        if (inclusive) {
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (i < fruits[mid][0]) {
                    r = mid - 1;
                } else {
                    l = mid + 1;
                    res = mid;
                }
            }
        } else {
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (i <= fruits[mid][0]) {
                    r = mid - 1;
                } else {
                    l = mid + 1;
                    res = mid;
                }
            }
        }
        return res;
    }
};
