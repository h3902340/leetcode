using namespace std;


const int M = 100;
int prefix[M];
unordered_map<int, int> freq;

class Solution {
   public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int m = matrix.size();
        int n = matrix[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 1; j < n; j++) {
                matrix[i][j] += matrix[i][j - 1];
            }
        }
        int res = 0;
        for (int i1 = -1; i1 < n; i1++) {
            for (int i2 = i1 + 1; i2 < n; i2++) {
                res += subarraySum(matrix, i1, i2, target);
            }
        }
        return res;
    }
    int subarraySum(vector<vector<int>>& matrix, int i1, int i2, int target) {
        int m = matrix.size();
        freq.clear();
        int sum = matrix[0][i2];
        if (i1 != -1) {
            sum -= matrix[0][i1];
        }
        freq[sum]++;
        prefix[0] = sum;
        for (int i = 1; i < m; i++) {
            sum += matrix[i][i2];
            if (i1 != -1) {
                sum -= matrix[i][i1];
            }
            freq[sum]++;
            prefix[i] = sum;
        }
        int res = freq[target];
        if (target == 0) {
            for (auto f : freq) {
                res += f.second * (f.second - 1) >> 1;
            }
        } else {
            for (int i = 0; i < m; i++) {
                int right = prefix[i] + target;
                res += freq[right];
                freq[prefix[i]]--;
            }
        }
        return res;
    }
};
