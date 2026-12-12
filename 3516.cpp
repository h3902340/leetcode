#include <cstdlib>

#include <fstream>




class Solution {
   public:
    int findClosest(int x, int y, int z) {
        int xDis = abs(x - z);
        int yDis = abs(y - z);
        if (xDis == yDis) {
            return 0;
        } else if (xDis < yDis) {
            return 1;
        }
        return 2;
    }
};
