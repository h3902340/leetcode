#include <vector>


using namespace std;


struct Data {
    int v;
    int cnt;
};
const int C = 26;
int fre[C];
Data uniqueFre[C];
class Solution {
   public:
    int minimumDeletions(string word, int k) {
        int n = word.size();
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        for (auto e : word) {
            fre[e - 'a']++;
        }
        sort(begin(fre), end(fre));
        int i = 0;
        while (fre[i] == 0) {
            i++;
        }
        int j = 0;
        while (i < C) {
            int f = fre[i];
            int c = 0;
            while (i < C && fre[i] == f) {
                c++;
                i++;
            }
            uniqueFre[j++] = {f, c};
        }
        i = 0;
        j--;
        int cost = 0;
        while (uniqueFre[j].v - uniqueFre[i].v > k) {
            cost += uniqueFre[i].v * uniqueFre[i].cnt;
            i++;
        }
        i--;
        int res = cost;
        while (i >= 0) {
            cost -= uniqueFre[i].v * uniqueFre[i].cnt;
            while (uniqueFre[j].v - uniqueFre[i].v > k) {
                cost += uniqueFre[j].cnt;
                uniqueFre[j].v--;
                if (uniqueFre[j].v == uniqueFre[j - 1].v) {
                    uniqueFre[j - 1].cnt += uniqueFre[j].cnt;
                    j--;
                }
            }
            i--;
            if (res > cost) {
                res = cost;
            }
        }
        return res;
    }
};
