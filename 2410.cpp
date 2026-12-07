using namespace std;


class Solution {
   public:
    int matchPlayersAndTrainers(vector<int>& players, vector<int>& trainers) {
        int n = players.size();
        int m = trainers.size();
        sort(players.begin(), players.end());
        sort(trainers.begin(), trainers.end());
        int res = 0;
        int i = n - 1;
        for (int j = m - 1; j >= 0; j--) {
            while (i >= 0 && players[i] > trainers[j]) {
                i--;
            }
            if (i < 0) {
                break;
            }
            res++;
            i--;
        }
        return res;
    }
};
