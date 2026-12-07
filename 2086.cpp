#include <string>
#include <vector>
using namespace std;

class Solution {
   public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') {
                continue;
            }
            if (i > 0 && hamsters[i - 1] == 'F') {
                continue;
            }
            if (i + 1 < n && hamsters[i + 1] == '.') {
                res++;
                hamsters[i + 1] = 'F';
            } else {
                if (i == 0 || hamsters[i - 1] == 'H') {
                    return -1;
                }
                if (hamsters[i - 1] == '.') {
                    res++;
                    hamsters[i - 1] = 'F';
                }
            }
        }
        return res;
    }
};
