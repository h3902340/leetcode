#include <unordered_set>
#include <vector>


using namespace std;


struct Data {
    int i;
    int j;
};
const int NMAX = 20;
bool isVisited[NMAX * NMAX + 1];
int q[NMAX * NMAX];

class Solution {
   public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        int goal = n * n;
        for (int i = 1; i < goal; i++) {
            isVisited[i] = false;
        }
        int l = 0;
        int r = 0;
        int roll = 0;
        q[r++] = 1;
        isVisited[1] = true;
        while (l < r) {
            roll++;
            int rold = r;
            while (l < rold) {
                int f = q[l++];
                for (int i = 1; i <= 6; i++) {
                    int nxt = f + i;
                    if (nxt == goal) {
                        return roll;
                    }
                    Data tmp = indexToPos(nxt, n);
                    int b = board[tmp.i][tmp.j];
                    if (b == goal) {
                        return roll;
                    }
                    if (b == -1) {
                        if (!isVisited[nxt]) {
                            q[r++] = nxt;
                            isVisited[nxt] = true;
                        }
                    } else {
                        if (!isVisited[b]) {
                            q[r++] = b;
                            isVisited[b] = true;
                        }
                    }
                }
            }
        }
        return -1;
    }

   private:
    Data indexToPos(int index, int n) {
        int n2 = n << 1;
        int q = (index - 1) / n2;
        int r = (index - 1) % n2;
        int i = n - 1 - (q << 1);
        int j = r;
        if (j >= n) {
            j = n2 - j - 1;
            i--;
        }
        return {i, j};
    }
};
