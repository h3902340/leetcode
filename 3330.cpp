using namespace std;


class Solution {
   public:
    int possibleStringCount(string word) {
        int n = word.size();
        int res = n + 1;
        for (int i = 0; i < n; i++) {
            while (i + 1 < n && word[i] == word[i + 1]) {
                i++;
            }
            res--;
        }
        return res;
    }
};
