#include <vector>


using namespace std;


const int N = 1e5;
int diff[N];
class Solution {
   public:
    int equalSubstring(string s, string t, int maxCost) {
        int n = s.size();
        for (int i = 0; i < n; i++) {
            diff[i] = abs(s[i] - t[i]);
        }
        int res = 0;
        int c = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            c += diff[j];
            // lee's trick
            if (c > maxCost) {
                c -= diff[i];
                i++;
            }
        }
        return n - i;
    }
};
