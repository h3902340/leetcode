using namespace std;


class Solution {
   public:
    int minMoves(int sx, int sy, int tx, int ty) {
        if (sx == tx && sy == ty) {
            return 0;
        }
        if (sx > tx || sy > ty) {
            return -1;
        }
        int res = 1;
        if (tx > ty) {
            if (tx > (ty << 1)) {
                if (tx & 1) {
                    return -1;
                }
                tx >>= 1;
            } else {
                tx -= ty;
            }
            int a = minMoves(sx, sy, tx, ty);
            if (a == -1) {
                return -1;
            }
            res += a;
        } else if (ty > tx) {
            if (ty > (tx << 1)) {
                if (ty & 1) {
                    return -1;
                }
                ty >>= 1;
            } else {
                ty -= tx;
            }
            int a = minMoves(sx, sy, tx, ty);
            if (a == -1) {
                return -1;
            }
            res += a;
        } else {
            int a = minMoves(sx, sy, 0, ty);
            int b = minMoves(sx, sy, tx, 0);
            if (a == -1) {
                if (b == -1) {
                    return -1;
                } else {
                    res += b;
                }
            } else {
                if (b == -1) {
                    res += a;
                } else {
                    res += min(a, b);
                }
            }
        }
        return res;
    }
};
