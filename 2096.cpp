using namespace std;


class Solution {
   public:
    string getDirections(TreeNode* root, int startValue, int destValue) {
        int res1 = 0;
        string res2 = "";
        f(root, startValue, destValue, res1, res2);
        int n = res2.size();
        string res(res1 + n, 'U');
        for (int i = 0; i < n; i++) {
            res[res1 + n - 1 - i] = res2[i];
        }
        return res;
    }
    int f(TreeNode* root, int s, int t, int& res1, string& res2) {
        if (root == nullptr) {
            return 0;
        }
        int a = f(root->left, s, t, res1, res2);
        int b = f(root->right, s, t, res1, res2);
        if (a == 3 || b == 3) {
            return 3;
        }
        if (a & 1) {
            res1++;
        }
        if (a & 2) {
            res2 += 'L';
        }
        if (b & 1) {
            res1++;
        }
        if (b & 2) {
            res2 += 'R';
        }
        int c = a | b;
        if (root->val == s) {
            c |= 1;
        }
        if (root->val == t) {
            c |= 2;
        }
        return c;
    }
};
