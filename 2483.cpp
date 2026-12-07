using namespace std;


const char YES = 'Y';
class Solution {
   public:
    int bestClosingTime(string customers) {
        int n = customers.size();
        int cur = 0;
        int mi = 0;
        int res = 0;
        for (int j = 0; j < n; j++) {
            if (customers[j] == YES) {
                mi++;
                if (mi > cur) {
                    mi = cur;
                    res = j + 1;
                }
            } else {
                cur++;
            }
        }
        return res;
    }
};
