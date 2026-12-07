#include <vector>


using namespace std;


struct Res {
    int noRoot;
    int withRoot;
};
class Solution {
   public:
    int rob(TreeNode* root) {
        Res res = f(root);
        return max(res.noRoot, res.withRoot);
    }
    Res f(TreeNode* root) {
        if (root == nullptr) return {0, 0};
        Res l = f(root->left);
        Res r = f(root->right);
        int noRoot = max(l.noRoot, l.withRoot) + max(r.noRoot, r.withRoot);
        int withRoot = root->val + l.noRoot + r.noRoot;
        return {noRoot, withRoot};
    }
};
