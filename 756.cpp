using namespace std;


const int N = 6;
const int C = 6;
const char A = 'A';
int mp[C][C];
int pyr[N][N];
int st[N][N];

class Solution {
   public:
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        int n = bottom.size();
        int m = allowed.size();
        for (int i = 0; i < C; i++) {
            for (int j = 0; j < C; j++) {
                mp[i][j] = 0;
            }
        }
        for (int i = 0; i < m; i++) {
            int x = allowed[i][0] - A;
            int y = allowed[i][1] - A;
            int z = allowed[i][2] - A;
            mp[x][y] |= (1 << z);
        }
        for (int i = 0; i < n; i++) {
            pyr[0][i] = bottom[i] - A;
        }
        st[0][0] = 0;
        int i = 0;
        int j = 0;
        bool res = false;
        while (true) {
            int t = st[i][j];
            int a = mp[pyr[i][j]][pyr[i][j + 1]];
            if (a == 0) {
                if (i == 0) {
                    break;
                }
                i--;
                j++;
                continue;
            }
            int pre = -1;
            if (j > 0) {
                pre = pyr[i + 1][j - 1];
            }
            for (; t < C; t++) {
                if (a & (1 << t)) {
                    if (pre == -1) {
                        break;
                    }
                    if (mp[pre][t] != 0) {
                        break;
                    }
                }
            }
            if (t == C) {
                j--;
                if (j < 0) {
                    if (i == 0) {
                        break;
                    }
                    j = n - 1 - i;
                    i--;
                }
                continue;
            }
            if (i == n - 2) {
                res = true;
                break;
            }
            pyr[i + 1][j] = t;
            st[i][j] = ++t;
            j++;
            if (j == n - 1 - i) {
                i++;
                j = 0;
            }
            st[i][j] = 0;
        }
        return res;
    }
};
