using namespace std;


class Solution {
   public:
    vector<int> sumZero(int n) {
        vector<int> res(n);
        int sum = 0;
        for (int i = 1; i < n; i++) {
            res[i] = i;
            sum += i;
        }
        res[0] = -sum;
        return res;
    }
};
