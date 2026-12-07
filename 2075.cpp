using namespace std;


class Solution {
   public:
    string decodeCiphertext(string encodedText, int rows) {
        int n = encodedText.size();
        int cols = n / rows;
        string res = "";
        int i = 0;
        int j = 0;
        while (i != 0 || j != cols) {
            res += encodedText[i * cols + j];
            i++;
            j++;
            if (i == rows || j == cols) {
                j = j - i + 1;
                i = 0;
            }
        }
        for (int k = res.size() - 1; k >= 0; k--) {
            if (res[k] == ' ') {
                res.pop_back();
            } else {
                break;
            }
        }
        return res;
    }
};
