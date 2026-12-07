using namespace std;


class Solution {
   public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == p || root == q || root == nullptr) {
            return root;
        }
        auto l = lowestCommonAncestor(root->left, p, q);
        auto r = lowestCommonAncestor(root->right, p, q);
        if (l && r) {
            return root;
        }
        if (l) {
            return l;
        }
        if (r) {
            return r;
        }
        return nullptr;
    }
};
