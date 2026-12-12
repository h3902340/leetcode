using namespace std;


class Solution {
   public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime,
                    vector<int>& endTime) {
        int n = startTime.size();
        int gap = startTime[0];
        int cnt = 0;
        if (k >= n) {
            for (int i = 0; i < n - 1; i++) {
                gap += startTime[i + 1] - endTime[i];
            }
            gap += eventTime - endTime[n - 1];
            return gap;
        } else {
            for (int i = 0; i < k; i++) {
                gap += startTime[i + 1] - endTime[i];
            }
        }
        int res = gap;
        gap -= startTime[0];
        for (int i = k; i < n - 1; i++) {
            gap += startTime[i + 1] - endTime[i];
            res = max(res, gap);
            gap -= (startTime[i + 1 - k] - endTime[i - k]);
        }
        gap += eventTime - endTime[n - 1];
        res = max(res, gap);
        return res;
    }
};
