using namespace std;


class Solution {
   public:
    int numberOfWeakCharacters(vector<vector<int>>& properties) {
        int n = properties.size();
        sort(begin(properties), end(properties));
        vector<int> suf(n);
        suf[n - 1] = properties[n - 1][1];
        for (int i = n - 2; i >= 0; i--) {
            suf[i] = max(suf[i + 1], properties[i][1]);
        }
        int j = 1;
        int res = 0;
        for (int i = 0; i < n; i++) {
            while (j < n && properties[i][0] == properties[j][0]) {
                j++;
            }
            if (j == n) {
                break;
            }
            if (properties[i][1] < suf[j]) {
                res++;
            }
        }
        return res;
    }
};
