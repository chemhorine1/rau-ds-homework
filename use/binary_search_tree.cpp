
#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <queue>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};


TreeNode* insert(TreeNode* root, int val) {
    if (root == nullptr) {
        return new TreeNode(val);
    }

    if (val < root->val) {
        root->left = insert(root->left, val);
    }
    else if (val > root->val) {
        root->right = insert(root->right, val);
    }

    return root;
}


bool search(TreeNode* root, int val) {
    if (root == nullptr) {
        return false;
    }

    if (root->val == val) {
        return true;
    }

    if (val < root->val) {
        return search(root->left, val);
    }

    return search(root->right, val);
}


int findMinBST(TreeNode* root) {
    while (root->left != nullptr) {
        root = root->left;
    }

    return root->val;
}


int findMaxBST(TreeNode* root) {
    while (root->right != nullptr) {
        root = root->right;
    }

    return root->val;
}


bool isValidBSTHelper(TreeNode* root, long long minVal, long long maxVal) {
    if (root == nullptr) {
        return true;
    }

    if (root->val <= minVal || root->val >= maxVal) {
        return false;
    }

    return isValidBSTHelper(root->left, minVal, root->val) &&
           isValidBSTHelper(root->right, root->val, maxVal);
}


bool isValidBST(TreeNode* root) {
    return isValidBSTHelper(root, LLONG_MIN, LLONG_MAX);
}


void kthSmallestHelper(TreeNode* root, int k, int& count, int& result) {
    if (root == nullptr) {
        return;
    }

    kthSmallestHelper(root->left, k, count, result);

    count++;

    if (count == k) {
        result = root->val;
        return;
    }

    kthSmallestHelper(root->right, k, count, result);
}


int kthSmallest(TreeNode* root, int k) {
    int count = 0;
    int result = -1;

    kthSmallestHelper(root, k, count, result);

    return result;
}


TreeNode* sortedArrayToBSTHelper(std::vector<int>& arr, int left, int right) {
    if (left > right) {
        return nullptr;
    }

    int mid = left + (right - left) / 2;

    TreeNode* root = new TreeNode(arr[mid]);

    root->left = sortedArrayToBSTHelper(arr, left, mid - 1);
    root->right = sortedArrayToBSTHelper(arr, mid + 1, right);

    return root;
}


TreeNode* sortedArrayToBST(std::vector<int>& arr) {
    return sortedArrayToBSTHelper(arr, 0, arr.size() - 1);
}


TreeNode* deleteNode(TreeNode* root, int val) {
    if (root == nullptr) {
        return nullptr;
    }

    if (val < root->val) {
        root->left = deleteNode(root->left, val);
    }
    else if (val > root->val) {
        root->right = deleteNode(root->right, val);
    }
    else {
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        int minVal = findMinBST(root->right);
        root->val = minVal;
        root->right = deleteNode(root->right, minVal);
    }

    return root;
}


int countInRange(TreeNode* root, int low, int high) {
    if (root == nullptr) {
        return 0;
    }

    if (root->val < low) {
        return countInRange(root->right, low, high);
    }

    if (root->val > high) {
        return countInRange(root->left, low, high);
    }

    return 1 + countInRange(root->left, low, high) +
               countInRange(root->right, low, high);
}


bool hasPathSum(TreeNode* root, int targetSum) {
    if (root == nullptr) {
        return false;
    }

    if (root->left == nullptr && root->right == nullptr) {
        return targetSum == root->val;
    }

    return hasPathSum(root->left, targetSum - root->val) ||
           hasPathSum(root->right, targetSum - root->val);
}


void inorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    std::cout << root->val << ' ';
    inorder(root->right);
}


void deleteTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}


int main() {

    TreeNode* root = nullptr;

    root = insert(root, 5);
    root = insert(root, 3);
    root = insert(root, 7);
    root = insert(root, 1);
    root = insert(root, 4);
    root = insert(root, 9);

    /*
    // 1. insert
    inorder(root);
    std::cout << '\n';
    */

    /*
    // 2. search
    std::cout << search(root, 3) << '\n';
    std::cout << search(root, 10) << '\n';
    */

    /*
    // 3. findMinBST and findMaxBST
    std::cout << findMinBST(root) << '\n';
    std::cout << findMaxBST(root) << '\n';
    */

    /*
    // 4. isValidBST
    std::cout << isValidBST(root) << '\n';
    */

    /*
    // 5. kthSmallest
    std::cout << kthSmallest(root, 3) << '\n';
    */

    /*
    // 6. sortedArrayToBST
    std::vector<int> arr = {1, 3, 5, 7, 9};

    TreeNode* newRoot = sortedArrayToBST(arr);

    inorder(newRoot);
    std::cout << '\n';

    deleteTree(newRoot);
    */

    /*
    // 7. deleteNode
    root = deleteNode(root, 7);

    inorder(root);
    std::cout << '\n';
    */

    /*
    // 8. countInRange
    std::cout << countInRange(root, 3, 7) << '\n';
    */

    /*
    // 9. hasPathSum
    std::cout << hasPathSum(root, 9) << '\n';
    */

    deleteTree(root);

    return 0;
}
