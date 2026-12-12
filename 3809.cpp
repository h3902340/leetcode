using namespace std;


class Solution {
   public:
    vector<int> bestTower(vector<vector<int>>& towers, vector<int>& center,
                          int radius) {
        int n = towers.size();
        int idx = -1;
        int mx = -1;
        for (int i = 0; i < n; i++) {
            int d =
                abs(towers[i][0] - center[0]) + abs(towers[i][1] - center[1]);
            if (d <= radius) {
                if (mx < towers[i][2]) {
                    mx = towers[i][2];
                    idx = i;
                } else if (mx == towers[i][2]) {
                    if (towers[idx][0] > towers[i][0]) {
                        idx = i;
                    } else if (towers[idx][0] == towers[i][0]) {
                        if (towers[idx][1] > towers[i][1]) {
                            idx = i;
                        }
                    }
                }
            }
        }
        if (idx == -1) {
            return {-1, -1};
        }
        return {towers[idx][0], towers[idx][1]};
    }
};
