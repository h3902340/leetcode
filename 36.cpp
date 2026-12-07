using namespace std;


const int DIM = 9;
int mp[DIM * 3];
class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
        for (int i = 0; i < DIM; i++) {
            memset(mp, 0, sizeof(mp));
            for (int j = 0; j < DIM; j++) {
                bool res = isValid(board[i][j], 0);
                if (!res) {
                    return false;
                }
                res = isValid(board[j][i], 1);
                if (!res) {
                    return false;
                }
                int x = (i / 3) * 3 + j / 3;
                int y = (i % 3) * 3 + j % 3;
                res = isValid(board[x][y], 2);
                if (!res) {
                    return false;
                }
            }
        }
        return true;
    }
    bool isValid(char c, int idx) {
        if (c == '.') {
            return true;
        }
        int key = c - '1' + idx * DIM;
        mp[key]++;
        return mp[key] == 1;
    }
};
