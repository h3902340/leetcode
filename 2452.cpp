using namespace std;


class Solution {
   public:
    vector<string> twoEditWords(vector<string>& queries,
                                vector<string>& dictionary) {
        int n = queries[0].size();
        if (n <= 2) {
            return queries;
        }
        vector<string> res;
        for (auto& e : queries) {
            int diff = 0;
            for (auto& f : dictionary) {
                diff = 0;
                for (int i = 0; i < n; i++) {
                    if (e[i] != f[i]) {
                        diff++;
                        if (diff > 2) {
                            break;
                        }
                    }
                }
                if (diff <= 2) {
                    break;
                }
            }
            if (diff <= 2) {
                res.push_back(e);
            }
        }
        return res;
    }
};
