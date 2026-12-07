using namespace std;


class Solution {
   public:
    vector<string> spellchecker(vector<string>& wordlist,
                                vector<string>& queries) {
        int n = wordlist.size();
        int q = queries.size();
        unordered_set<string> ori;
        unordered_map<string, int> low;
        unordered_map<string, int> lowA;
        for (int i = 0; i < n; i++) {
            string& w = wordlist[i];
            ori.insert(w);
            string key = toLower(w);
            if (!low.count(key)) {
                low[key] = i;
            }
            string keyA = toVowelA(key);
            if (!lowA.count(keyA)) {
                lowA[keyA] = i;
            }
        }
        vector<string> res(q);
        for (int i = 0; i < q; i++) {
            string& w = queries[i];
            if (ori.count(w)) {
                res[i] = queries[i];
                continue;
            }
            string key = toLower(w);
            if (low.count(key)) {
                res[i] = wordlist[low[key]];
                continue;
            }
            string keyA = toVowelA(key);
            if (lowA.count(keyA)) {
                res[i] = wordlist[lowA[keyA]];
                continue;
            }
            res[i] = "";
        }
        return res;
    }
    string toLower(string s) {
        for (auto& c : s) {
            if (c >= 'A' && c <= 'Z') {
                c = c - 'A' + 'a';
            }
        }
        return s;
    }
    string toVowelA(string s) {
        for (auto& c : s) {
            if (c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                c = 'a';
            }
        }
        return s;
    }
};
