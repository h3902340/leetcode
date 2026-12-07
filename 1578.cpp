using namespace std;


class Solution {
   public:
    int minCost(string colors, vector<int>& neededTime) {
        int n = colors.size();
        char pre = 0;
        int biggest = 0;
        int sum = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (colors[i] == pre) {
                sum += neededTime[i];
                if (biggest < neededTime[i]) {
                    biggest = neededTime[i];
                }
            } else {
                res += (sum - biggest);
                pre = colors[i];
                sum = neededTime[i];
                biggest = neededTime[i];
            }
        }
        res += (sum - biggest);
        return res;
    }
};
