#include <vector>


using namespace std;


class Solution {
   public:
    string answerString(string word, int numFriends) {
        if (numFriends == 1) {
            return word;
        }
        int n = word.size();
        int i = 0;
        int j = 1;
        int k = 0;
        while (j + k < n) {
            while (j + k < n && word[i + k] == word[j + k]) {
                k++;
            }
            if (j + k < n) {
                if (word[i + k] < word[j + k]) {
                    int t = i;
                    i = j;
                    j = max(j + 1, t + k + 1);
                } else {
                    j = j + k + 1;
                }
                k = 0;
            }
        }
        int len = n - i;
        int limit = n - numFriends + 1;
        if (len > limit) {
            return word.substr(i, limit);
        } else {
            return word.substr(i, len);
        }
    }
};
