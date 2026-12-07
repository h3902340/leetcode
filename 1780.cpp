#include <vector>
using namespace std;

class Solution
{
public:
    bool checkPowersOfThree(int n)
    {
        return n % 3 == 2 ? false : (n == 0 ? true : checkPowersOfThree(n / 3));
    }
};
