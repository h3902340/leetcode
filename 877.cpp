#include <vector>


using namespace std;


// First hand always wins because he can make sure that he will pick all the
// even index or odd index piles, because there are even number of piles and
// there is no tie, the sum of the even piles will not be equal to the sum of
// the odd piles, he can always choose the bigger one to win.
class Solution {
   public:
    bool stoneGame(vector<int>& piles) { return true; }
};
