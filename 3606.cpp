using namespace std;


struct Data {
    int business;
    string code;
    Data(int b, string c) {
        business = b;
        code = c;
    }
};
unordered_map<string, int> mp{
    {"electronics", 0}, {"grocery", 1}, {"pharmacy", 2}, {"restaurant", 3}};
class Solution {
   public:
    vector<string> validateCoupons(vector<string>& code,
                                   vector<string>& businessLine,
                                   vector<bool>& isActive) {
        int n = code.size();
        vector<Data> tmp;
        for (int i = 0; i < n; i++) {
            if (!isActive[i]) continue;
            int business = getBusiness(businessLine[i]);
            if (business == -1) continue;
            if (!isCodeValid(code[i])) continue;
            tmp.emplace_back(business, code[i]);
        }
        auto cmp = [&](Data a, Data b) {
            if (a.business != b.business) {
                return a.business < b.business;
            }
            return a.code < b.code;
        };
        sort(tmp.begin(), tmp.end(), cmp);
        vector<string> res(tmp.size());
        for (int i = 0; i < tmp.size(); i++) {
            res[i] = tmp[i].code;
        }
        return res;
    }
    int getBusiness(string& s) {
        if (mp.count(s)) {
            return mp[s];
        }
        return -1;
    }
    bool isCodeValid(string& s) {
        int n = s.size();
        if (n == 0) {
            return false;
        }
        for (int i = 0; i < n; i++) {
            if ((s[i] < '0' || s[i] > '9') && (s[i] < 'a' || s[i] > 'z') &&
                (s[i] < 'A' || s[i] > 'Z') && s[i] != '_') {
                return false;
            }
        }
        return true;
    }
};
