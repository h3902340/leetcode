#include <vector>


using namespace std;


class Solution {
   public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        int res = 0;
        int l = matrix[0][0];
        int r = matrix[n - 1][n - 1];
        while (l <= r) {
            int mid = (l + r) >> 1;
            // "no greater" area on the Young tableau
            int c = 0;
            int i = n - 1;
            int j = 0;
            while (i >= 0 && j < n) {
                if (matrix[i][j] > mid) {
                    i--;
                } else {
                    c += i + 1;
                    j++;
                }
            }
            if (c < k) {
                l = mid + 1;
            } else {
                r = mid - 1;
                // the matrix might contain duplicates, but the wanted element
                // is always the smallest element which satisfies c>=k
                res = mid;
            }
        }
        return res;
    }
};
