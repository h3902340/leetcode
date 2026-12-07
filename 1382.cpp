using namespace std;


#define lg2(x) (31 - __builtin_clz(x))
class Solution {
   public:
    TreeNode* balanceBST(TreeNode* root) {
        auto head = TreeNode(0);
        head.right = root;
        int sz = treeToVine(&head);
        vineToTree(&head, sz);
        return head.right;
    }
    int treeToVine(TreeNode* root) {
        auto tail = root;
        auto rest = tail->right;
        int sz = 0;
        while (rest) {
            if (rest->left) {
                auto temp = rest->left;
                rest->left = temp->right;
                temp->right = rest;
                rest = temp;
                tail->right = temp;
            } else {
                tail = rest;
                rest = rest->right;
                sz++;
            }
        }
        return sz;
    }
    void vineToTree(TreeNode* root, int size) {
        auto leaves = size + 1 - (1 << lg2(size + 1));
        compress(root, leaves);
        size -= leaves;
        while (size > 1) {
            size >>= 1;
            compress(root, size);
        }
    }
    void compress(TreeNode* root, int count) {
        auto scanner = root;
        for (int i = 0; i < count; i++) {
            auto child = scanner->right;
            scanner->right = child->right;
            scanner = scanner->right;
            child->right = scanner->left;
            scanner->left = child;
        }
    }
};
