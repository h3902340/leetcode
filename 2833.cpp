using namespace std;


class Solution {
public:
    int furthestDistanceFromOrigin(string moves) {
        int n = moves.size();
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (moves[i] == 'L') {
                a--;
            } else if (moves[i] == 'R') {
                a++;
            } else {
                b++;
            }
        }
        return abs(a)+b;
    }
};
