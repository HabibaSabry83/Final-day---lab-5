#include <iostream>
using namespace std;

class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

//Queue (linked list)
class QueueNode {
public:
    TreeNode* tree;
    QueueNode* next;

    QueueNode(TreeNode* t) {
        tree = t;
        next = nullptr;
    }
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    Queue() {
        front = rear = nullptr;
        count = 0;
    }

    ~Queue() {
        while (!isEmpty())
            dequeue();
    }

    bool isEmpty() { return front == nullptr; }

    int size() { return count; }

    void enqueue(TreeNode* t) {
        QueueNode* n = new QueueNode(t);
        if (rear == nullptr)
            front = rear = n;
        else {
            rear->next = n;
            rear = n;
        }
        count++;
    }

    TreeNode* dequeue() {
        if (isEmpty()) return nullptr;
        QueueNode* temp = front;
        TreeNode* t = temp->tree;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
        return t;
    }
};

///Recursive (DFS)
int maxDepthDFS(TreeNode* root) {
    if (root == nullptr)
        return 0;

    int leftDepth  = maxDepthDFS(root->left);
    int rightDepth = maxDepthDFS(root->right);

    return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
}

/// Iterative (BFS)
int maxDepthBFS(TreeNode* root) {
    if (root == nullptr)
        return 0;

    Queue q;
    q.enqueue(root);
    int depth = 0;

    while (!q.isEmpty()) {
        int levelSize = q.size();   // no of nodes in the current level

        for (int i = 0; i < levelSize; i++) {
            TreeNode* curr = q.dequeue();

            if (curr->left)  q.enqueue(curr->left);
            if (curr->right) q.enqueue(curr->right);
        }
        depth++;                    // end level
    }
    return depth;
}

/// delete tree
void freeTree(TreeNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {

    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->left->left->left = new TreeNode(6);

    cout << "Max Depth (DFS - Recursive) = " << maxDepthDFS(root) << endl;
    cout << "Max Depth (BFS - Iterative) = " << maxDepthBFS(root) << endl;

    freeTree(root);
    return 0;
}
