#include <iostream>

using namespace std;

// 定义二叉树的节点结构
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// 二叉搜索树的类定义
class BinarySearchTree {
public:
    TreeNode* root;

    BinarySearchTree() : root(nullptr) {}

    // 插入新节点
    void insert(int val) {
        root = insert(root, val);
    }

    // 删除节点
    TreeNode* remove(int val) {
        root = remove(root, val);
        return root;
    }

    // 寻找节点
    TreeNode* search(int val) {
        return search(root, val);
    }

    // 前序遍历
    void preorderTraversal() {
        preorderTraversal(root);
    }

    // 中序遍历
    void inorderTraversal() {
        inorderTraversal(root);
    }

    // 后序遍历
    void postorderTraversal() {
        postorderTraversal(root);
    }

private:
    // 递归插入
    TreeNode* insert(TreeNode* node, int val) {
        if (node == nullptr) {
            return new TreeNode(val);
        }
        if (val < node->val) {
            node->left = insert(node->left, val);
        }
        else if (val > node->val) {
            node->right = insert(node->right, val);
        }
        return node;
    }

    // 递归删除
    TreeNode* remove(TreeNode* node, int val) {
        if (node == nullptr) return node;
        if (val < node->val) {
            node->left = remove(node->left, val);
        }
        else if (val > node->val) {
            node->right = remove(node->right, val);
        }
        else {
            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* temp = minValueNode(node->right);
            node->val = temp->val;
            node->right = remove(node->right, temp->val);
        }
        return node;
    }

    // 寻找最小值节点
    TreeNode* minValueNode(TreeNode* node) {
        TreeNode* current = node;
        while (current && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    // 递归搜索
    TreeNode* search(TreeNode* node, int val) {
        if (node == nullptr || node->val == val) {
            return node;
        }
        if (val < node->val) {
            return search(node->left, val);
        }
        else {
            return search(node->right, val);
        }
    }

    // 递归前序遍历
    void preorderTraversal(TreeNode* node) {
        if (node != nullptr) {
            cout << node->val << " ";
            preorderTraversal(node->left);
            preorderTraversal(node->right);
        }
    }

    // 递归中序遍历
    void inorderTraversal(TreeNode* node) {
        if (node != nullptr) {
            inorderTraversal(node->left);
            cout << node->val << " ";
            inorderTraversal(node->right);
        }
    }

    // 递归后序遍历
    void postorderTraversal(TreeNode* node) {
        if (node != nullptr) {
            postorderTraversal(node->left);
            postorderTraversal(node->right);
            cout << node->val << " ";
        }
    }
};

int main() {
    BinarySearchTree bst;
    bst.insert(8);
    bst.insert(3);
    bst.insert(10);
    bst.insert(1);
    bst.insert(6);
    bst.insert(14);
    bst.insert(4);
    bst.insert(7);
    bst.insert(13);

    cout << "Preorder traversal: ";
    bst.preorderTraversal();
    cout << endl;

    cout << "Inorder traversal: ";
    bst.inorderTraversal();
    cout << endl;

    cout << "Postorder traversal: ";
    bst.postorderTraversal();
    cout << endl;

    bst.remove(10);
    cout << "Inorder traversal after deletion of 10: ";
    bst.inorderTraversal();
    cout << endl;

    return 0;
}