using namespace std;


const int N = 500;
int v1[N >> 1];
int v2[N >> 1];

class Solution {
   public:
    int compareVersion(string version1, string version2) {
        int i = 0;
        int a = 0;
        for (auto& e : version1) {
            if (e == '.') {
                v1[i++] = a;
                a = 0;
            } else {
                a = a * 10 + (e - '0');
            }
        }
        v1[i++] = a;
        int j = 0;
        a = 0;
        for (auto& e : version2) {
            if (e == '.') {
                v2[j++] = a;
                a = 0;
            } else {
                a = a * 10 + (e - '0');
            }
        }
        v2[j++] = a;
        int cap = min(i, j);
        for (int k = 0; k < cap; k++) {
            if (v1[k] < v2[k]) {
                return -1;
            } else if (v1[k] > v2[k]) {
                return 1;
            }
        }
        if (i == j) {
            return 0;
        }
        if (i < j) {
            for (int k = cap; k < j; k++) {
                if (0 < v2[k]) {
                    return -1;
                }
            }
            return 0;
        }
        for (int k = cap; k < i; k++) {
            if (v1[k] > 0) {
                return 1;
            }
        }
        return 0;
    }
};
