#include <iostream>
#include <fstream>

using namespace std;
struct Node {
    int hight;
    int balance;
    Node *left;
    Node *right;
    int val;
};

// sever for output
struct TreeNodeLink {
    // node
    Node *node;
    // level of node
    int level;
    TreeNodeLink *next;
};

// Sever for output
class TreeNodeQueue {
private:
    TreeNodeLink *head;
    TreeNodeLink *tail;
public:
    // insert a node and level to queue
    void Enqueue(Node *node, int level) {
        TreeNodeLink *temp = new TreeNodeLink();
        temp->node = node;
        temp->level = level;
        if (head == nullptr) {
            head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            tail = tail->next;
        }
    }

    // remove the top element from queue, and return node
    Node *Dequeue() {
        if (this->IsEmpty()) return nullptr;
        Node *node;
        TreeNodeLink *temp = head;
        if (head == tail) {
            node = head->node;
            head->node = nullptr;
            head = nullptr;
            tail = nullptr;
            delete temp;
        } else {

            node = head->node;
            head = head->next;
            delete temp;
        }
        return node;
    }

    // sever for output, check the first level of node
    int seekLevel() {
        if (head)
            return head->level;
        else
            return -1;
    }

    // Check if empty
    bool IsEmpty() {
        if (tail == nullptr || head == nullptr) return true;
        return false;
    }
};

// return the max one
int max(int i, int j);

// insert a node to the tree
Node *treeInsert(Node *node, int val);

// rebalancd the node
Node *rebalance(Node *node);

// rotate to right
Node *treeRotateRight(Node *x);

// rotate to left
Node *treeRotateLeft(Node *x);

// Creat a new node by val
Node *newNode(int val);

// Update the high and balance of node
void updateNode(Node *node);

// AVL tree
class AVLTree {
private:
    Node *root;
public:
    // add
    void Add(int val) {
        this->root = treeInsert(this->root, val);
    }

    void PrintLevel(ostream &out) {
        // check if null
        if (root == nullptr) return;

        // init
        TreeNodeQueue *qu = new TreeNodeQueue();

        // level of tree root
        int level = root->hight;
        out << "Level " << level << ":      ";

        // add root to queue
        qu->Enqueue(root, level);

        // loop until queue to be empty
        while (!qu->IsEmpty()) {
            // check if level is different, go to next line
            if (level != qu->seekLevel() && level > 0) {
                out << "\nLevel " << --level << ":      ";
            }
            Node *node = qu->Dequeue();
            if (node) {
                if(node->left)
                    qu->Enqueue(node->left, level - 1);
                if(node->right)
                    qu->Enqueue(node->right, level - 1);
                out << node->val << " ";
            }
        }
    }
};

int main() {
    AVLTree *tree = new AVLTree();

    // input path
    const string PATH = "input.txt";
    // output path
    const string OUTPATH = "output.txt";
    // input file stream
    ifstream ifs(PATH);

    if (!ifs.is_open()) {
        std::cerr << "Failed to open the file." << std::endl;
        return 1; // Return an error code
    }

    string str;
    // loop for reading file
    while (ifs >> str) {
        tree->Add(stoi(str));
    }

    ifs.close();

    // output file stream
    ofstream out(OUTPATH);
    // console output
    tree->PrintLevel(cout);
    // file outputAVL_tree.cpp
    tree->PrintLevel(out);

    out.close();

}

// insert a node to AVL tree
Node *treeInsert(Node *node, int val) {
    if (node == nullptr) {
        return newNode(val);
    }
    if (val < node->val) {
        node->left = treeInsert(node->left, val);
    } else {
        node->right = treeInsert(node->right, val);
    }

    return rebalance(node);
}

Node *rebalance(Node *node) {
    // update the high and balance
    updateNode(node);

    if (node->balance == 2) {
        if (node->left->balance == 1) {
            return treeRotateRight(node);
        } else {
            node->left = treeRotateLeft(node->left);
            return treeRotateRight(node);
        }
    } else if (node->balance == -2) {
        if (node->right->balance == 1) {
            node->right = treeRotateRight(node->right);
            return treeRotateLeft(node);
        } else {
            return treeRotateLeft(node);
        }
    }
    return node;
}

Node *treeRotateRight(Node *x) {
    Node *y = x->left;
    Node *z = y->right;
    y->right = x;
    x->left = z;
    // update high of x and y
    updateNode(x);
    updateNode(y);
    return y;
}

Node *treeRotateLeft(Node *x) {
    Node *y = x->right;
    Node *z = y->left;
    y->left = x;
    x->right = z;
    // update high of x and y
    updateNode(x);
    updateNode(y);
    return y;
}


int max(int i, int j) {
    if (i > j)return i;
    else return j;
}

Node *newNode(int val) {
    Node *node = new Node();
    node->val = val;
    node->hight = 0;
    node->balance = 0;
    node->right = nullptr;
    node->left = nullptr;
    return node;
}

void updateNode(Node *node) {
    int right = -1, left = -1;

    if (node->right) {
        right = node->right->hight;
    }
    if (node->left) {
        left = node->left->hight;
    }

    node->hight = max(left, right) + 1;
    node->balance = left - right;
}