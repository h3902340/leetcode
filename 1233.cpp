using namespace std;


class Solution {
   public:
    vector<string> removeSubfolders(vector<string> &folder) {
        int n = folder.size();
        sort(folder.begin(), folder.end());
        int i = 0;
        for (int j = 1; j < n; j++) {
            if (folder[i].size() > folder[j].size()) {
                i++;
                folder[i] = folder[j];
                continue;
            }
            if (folder[i].size() == folder[j].size()) {
                bool isEqual = true;
                int len = folder[i].size();
                for (int k = 0; k < len; k++) {
                    if (folder[i][k] != folder[j][k]) {
                        isEqual = false;
                        break;
                    }
                }
                if (!isEqual) {
                    i++;
                    folder[i] = folder[j];
                }
                continue;
            }
            bool isPrefix = true;
            int len = folder[i].size();
            for (int k = 0; k < len; k++) {
                if (folder[i][k] != folder[j][k]) {
                    isPrefix = false;
                    break;
                }
            }
            if (folder[j][len] != '/') {
                isPrefix = false;
            }
            if (!isPrefix) {
                i++;
                folder[i] = folder[j];
            }
        }
        folder.resize(i + 1);
        return folder;
    }
};
