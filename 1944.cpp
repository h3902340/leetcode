using namespace std;


struct Data {
    int h;
    int i;
};
const int N = 1e5;
Data st[N];
class Solution {
   public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        int n = heights.size();
        int j = 0;
        vector<int> res(n);
        st[0] = {heights[0], 0};
        for (int i = 1; i < n; i++) {
            while (j >= 0 && st[j].h < heights[i]) {
                res[st[j].i]++;
                j--;
            }
            if (j >= 0) {
                res[st[j].i]++;
            }
            st[++j] = {heights[i], i};
        }
        return res;
    }
};
