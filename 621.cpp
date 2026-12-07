#include <vector>


using namespace std;


const int C = 26;
int fre[C];
class Solution {
   public:
    int leastInterval(vector<char>& tasks, int n) {
        int t = tasks.size();
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        for (auto& e : tasks) {
            fre[e - 'A']++;
        }
        int freMax = 0;
        for (int i = 0; i < C; i++) {
            if (freMax < fre[i]) {
                freMax = fre[i];
            }
        }
        int freMaxCount = 0;
        for (int i = 0; i < C; i++) {
            if (fre[i] == freMax) {
                freMaxCount++;
            }
        }
        // Idle only happens when there are not enough tasks to fill the gaps
        // formed by the tasks with the highest frequency.
        // For example, A..A..A --> AB.AB.A --> ABCABCA, if there is one D left,
        // we can adjust the schedule: A...A..A --> AB..AB.A --> ABC.ABCA -->
        // ABCDABCA
        // Idle case: A..A..A --> AB.AB.A --> ABCAB.A and there is no more task
        return max((freMax - 1) * (n + 1) + freMaxCount, t);
    }
};
