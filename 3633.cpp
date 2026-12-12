using namespace std;


class Solution {
   public:
    int earliestFinishTime(vector<int>& landStartTime,
                           vector<int>& landDuration,
                           vector<int>& waterStartTime,
                           vector<int>& waterDuration) {
        int m = landStartTime.size();
        int n = waterStartTime.size();
        int landEndMin = INT32_MAX;
        for (int i = 0; i < m; i++) {
            int a = landStartTime[i] + landDuration[i];
            landEndMin = min(landEndMin, a);
        }
        int waterEndMin = INT32_MAX;
        int res = INT32_MAX;
        for (int i = 0; i < n; i++) {
            int b = waterStartTime[i] + waterDuration[i];
            waterEndMin = min(waterEndMin, b);
            if (landEndMin < waterStartTime[i]) {
                int a = waterStartTime[i] + waterDuration[i];
                res = min(res, a);
                continue;
            }
            int a = landEndMin + waterDuration[i];
            res = min(res, a);
        }
        for (int i = 0; i < m; i++) {
            if (waterEndMin < landStartTime[i]) {
                int a = landStartTime[i] + landDuration[i];
                res = min(res, a);
                continue;
            }
            int a = waterEndMin + landDuration[i];
            res = min(res, a);
        }
        return res;
    }
};
