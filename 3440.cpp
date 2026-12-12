using namespace std;


class Solution {
   public:
    int maxFreeTime(int eventTime, vector<int>& startTime,
                    vector<int>& endTime) {
        int n = startTime.size();
        int res = 0;
        int hole1 = 0;
        int hole2 = 0;
        for (int i = 0; i < n; i++) {
            int a = startTime[i] - (i == 0 ? 0 : endTime[i - 1]);
            int b = (i == n - 1 ? eventTime : startTime[i + 1]) - endTime[i];
            int c = endTime[i] - startTime[i];
            if (hole1 < c) {
                res = max(res, a + b);
            } else {
                res = max(res, a + b + c);
            }
            hole1 = max(hole1, a);
            int j = n - 1 - i;
            a = startTime[j] - (j == 0 ? 0 : endTime[j - 1]);
            b = (j == n - 1 ? eventTime : startTime[j + 1]) - endTime[j];
            c = endTime[j] - startTime[j];
            if (hole2 < c) {
                res = max(res, a + b);
            } else {
                res = max(res, a + b + c);
            }
            hole2 = max(hole2, b);
        }
        return res;
    }
};
