#include <vector>


using namespace std;


const int N = 5000;
long long fin[N];

class Solution {
   public:
    long long minTime(vector<int>& skill, vector<int>& mana) {
        int n = skill.size();
        int m = mana.size();
        for (int i = 1; i < n; i++) {
            skill[i] += skill[i - 1];
        }
        for (int i = 0; i < n; i++) {
            fin[i] = (long long)skill[i] * mana[0];
        }
        for (int j = 1; j < m; j++) {
            long long max = fin[0];
            for (int i = 1; i < n; i++) {
                long long t = fin[i] - (long long)skill[i - 1] * mana[j];
                if (max < t) {
                    max = t;
                }
            }
            for (int i = 0; i < n; i++) {
                fin[i] = max + (long long)skill[i] * mana[j];
            }
        }
        return fin[n - 1];
    }
};
