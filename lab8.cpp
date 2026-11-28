#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

struct TreeNode {
    int key;
    string value;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int k, const string& v)
        : key(k), value(v), left(nullptr), right(nullptr) {}
};

class AssociativeArrayBST {
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, int key, const string& value) {
        if (node == nullptr) {
            return new TreeNode(key, value);
        }
        if (key < node->key) {
            node->left = insertNode(node->left, key, value);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key, value);
        } else {
            node->value = value;
        }
        return node;
    }

    TreeNode* findNode(TreeNode* node, int key) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (key == node->key) {
            return node;
        }
        if (key < node->key) {
            return findNode(node->left, key);
        }
        return findNode(node->right, key);
    }

    TreeNode* findMin(TreeNode* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    TreeNode* removeNode(TreeNode* node, int key, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }

        if (key < node->key) {
            node->left = removeNode(node->left, key, removed);
        } else if (key > node->key) {
            node->right = removeNode(node->right, key, removed);
        } else {
            removed = true;

            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* successor = findMin(node->right);
            node->key = successor->key;
            node->value = successor->value;
            bool dummy = false;
            node->right = removeNode(node->right, successor->key, dummy);
        }
        return node;
    }

    void printInOrder(TreeNode* node) const {
        if (node == nullptr) {
            return;
        }
        printInOrder(node->left);
        cout << "  [" << node->key << "] -> " << node->value << "\n";
        printInOrder(node->right);
    }

    void clearTree(TreeNode* node) {
        if (node == nullptr) {
            return;
        }
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

public:
    AssociativeArrayBST() : root(nullptr) {}

    ~AssociativeArrayBST() {
        clearTree(root);
    }

    void insert(int key, const string& value) {
        root = insertNode(root, key, value);
    }

    bool find(int key, string& outValue) const {
        TreeNode* found = findNode(root, key);
        if (found == nullptr) {
            return false;
        }
        outValue = found->value;
        return true;
    }

    bool remove(int key) {
        bool removed = false;
        root = removeNode(root, key, removed);
        return removed;
    }

    void print() const {
        if (root == nullptr) {
            cout << "  (ассоциативный массив пуст)\n";
            return;
        }
        printInOrder(root);
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    AssociativeArrayBST dict;

    dict.insert(40, "Alpha");
    dict.insert(27, "Beta");
    dict.insert(70, "Alpha");
    dict.insert(15, "Gamma");
    dict.insert(61, "Delta");

    dict.insert(27, "Beta_Updated");

    cout << "Содержимое ассоциативного массива:\n";
    dict.print();

    string val;
    int searchKey = 61;
    cout << "\nПоиск ключа " << searchKey << ": ";
    if (dict.find(searchKey, val)) {
        cout << "найдено значение \"" << val << "\"\n";
    } else {
        cout << "не найдено\n";
    }

    int delKey = 27;
    cout << "\nУдаление ключа " << delKey << "...\n";
    dict.remove(delKey);

    cout << "Содержимое после удаления:\n";
    dict.print();

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}