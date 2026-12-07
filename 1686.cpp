#include <vector>


using namespace std;


const int MINDIFF = 2;
const int MAXDIFF = 200;
int fre[MAXDIFF + 1];

class Solution {
   public:
    int stoneGameVI(vector<int>& aliceValues, vector<int>& bobValues) {
        int n = aliceValues.size();
        int b = 0;
        for (int i = MINDIFF; i <= MAXDIFF; i++) {
            fre[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            fre[aliceValues[i] + bobValues[i]]++;
            b += bobValues[i];
        }
        bool aliceTurn = true;
        for (int i = MAXDIFF; i >= MINDIFF; i--) {
            for (int j = 0; j < fre[i]; j++) {
                if (aliceTurn) {
                    b -= i;
                }
                aliceTurn = !aliceTurn;
            }
        }
        if (b < 0) {
            return 1;
        }
        if (b == 0) {
            return 0;
        }
        return -1;
    }
};
