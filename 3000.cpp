using namespace std;


class Solution {
   public:
    int areaOfMaxDiagonal(vector<vector<int>>& dimensions) {
        int res = 0;
        int diagonal = 0;
        for (auto& d : dimensions) {
            int a = d[0] * d[0] + d[1] * d[1];
            if (diagonal < a) {
                diagonal = a;
                res = d[0] * d[1];
            } else if (diagonal == a) {
                int b = d[0] * d[1];
                if (res < b) {
                    res = b;
                }
            }
        }
        return res;
    }
};
