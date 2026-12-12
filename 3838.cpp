using namespace std;


class Solution {
   public:
    string mapWordWeights(vector<string>& words, vector<int>& weights) {
        int n = words.size();
        string res = "";
        for (int i = 0; i < n; i++) {
            int w = 0;
            for (int j = 0; j < words[i].size(); j++) {
                w += weights[words[i][j] - 'a'];
            }
            res += 25 - (w % 26) + 'a';
        }
        return res;
    }
};
