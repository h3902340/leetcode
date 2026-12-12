#include <vector>


using namespace std;


const int C = 26;
int fre[C];

class Solution {
   public:
    int maxDifference(string s) {
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        for (auto e : s) {
            fre[e - 'a']++;
        }
        int evenMin = INT32_MAX;
        int oddMax = 0;
        for (int i = 0; i < C; i++) {
            if (fre[i] == 0) continue;
            if (fre[i] & 1) {
                if (oddMax < fre[i]) {
                    oddMax = fre[i];
                }
            } else {
                if (evenMin > fre[i]) {
                    evenMin = fre[i];
                }
            }
        }
        return oddMax - evenMin;
    }
};
