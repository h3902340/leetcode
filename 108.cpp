#include <vector>


using namespace std;


class Solution {
   public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return f(nums, 0, nums.size() - 1);
    }
    TreeNode* f(vector<int>& nums, int i, int j) {
        if (i > j) {
            return nullptr;
        }
        int mid = (i + j) >> 1;
        TreeNode* node = new TreeNode(nums[mid]);
        node->left = f(nums, i, mid - 1);
        node->right = f(nums, mid + 1, j);
        return node;
    }
};
