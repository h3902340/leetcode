#include <cmath>


using namespace std;


class Solution {
   public:
    int maxBottlesDrunk(int numBottles, int numExchange) {
        // (numExchange*2+x-1)x/2=numBottles =>
        // numExchange*2x+x^2-x=numBottles*2 =>
        // x^2+(numExchange*2-1)x-numBottles*2=0
        // x=(-numExchange*2+1+sqrt(numExchange^2*4-numExchange*4+1+numBottles*8))/2
        int a = 1;
        int b = numExchange * 2 - 1;
        int c = -numBottles * 2;
        int x = (-b + sqrt((double)b * b - 4 * a * c)) / (2 * a);
        int r = numBottles - (numExchange * 2 + x - 1) * x / 2;
        if (r >= numExchange) {
            x++;
        }
        return numBottles + x;
    }
};
