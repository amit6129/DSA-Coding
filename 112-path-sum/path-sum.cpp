class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (root == nullptr) {
            return false;
        }

        // Check if current node is a leaf and matches the remaining sum
        if (root->left == nullptr && root->right == nullptr) {
            return targetSum == root->val;
        }

        int remaining = targetSum - root->val;
        return hasPathSum(root->left, remaining) || hasPathSum(root->right, remaining);
    }
};
