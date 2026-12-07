class Solution {
public:
    int guessNumber(int n) {
        while (guess(n >> 31))
            ;
        return n >> 31;
    }
};