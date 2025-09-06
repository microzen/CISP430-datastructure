struct Node {
    int val;
    Node *left;
    Node *right;
};

Node *treeLeftEnd(Node *);

Node* treeInsert(Node *node, int val);

Node* treeDelete(Node *root, int val);

Node* newNode(int val);



Node* treeInsert(Node *node, int val) {
    if (node == nullptr) {
        return newNode(val);
    }
    if (val < node->val) {
        node->left = treeInsert(node->left, val);
    } else {
        node->right = treeInsert(node->right, val);
    }
    return node;
}

Node* treeDelete(Node *root, int val) {
    if (root != nullptr) {
        if (val < root->val) {
            Node* temp = treeDelete(root->left, val);
            if(temp != root->left){
                delete root->left;
                root->left = temp;
            }
        } else if (root->val < val) {
            Node* temp = treeDelete(root->right, val);
            if (temp != root->left){
                delete root->right;
                root->right = temp;
            }
        } else {
            if(root -> right != nullptr && root->left != nullptr){
                Node *temp = treeLeftEnd(root->right);
                root->val = temp->val;
                temp = treeDelete(root->right,root->val);
                if(root->right != temp){
                    delete root->right;
                    root->right = temp;
                }
            }else if (root->right != nullptr) {
                return root->right;
            } else if (root->left != nullptr) {
                return root->left;
            } else {
                return nullptr;
            }
        }
    }
    return root;
}

Node *newNode(int val){
    Node* node  = new Node();
    node->val = val;
    node->right = nullptr;
    node->left = nullptr;
    return node;
}

Node *treeLeftEnd(Node *node) {
    if (node->left != nullptr)
        return treeLeftEnd(node->left);
    else
        return node;
}

class BSTree {
private:
    Node *root;
public:
    BSTree() {
        this->root = nullptr;
    }

    void Add(int val) {
       this->root = treeInsert(this->root,val);
    }

    void Remove(int val) {
        treeDelete(root, val);
    }
};

int main() {
    BSTree tree;
    tree.Add(10);
    tree.Add(15);
    tree.Add(1);
    tree.Add(2);
    tree.Add(3);
    tree.Add(8);
    tree.Add(18);
    tree.Add(19);
    tree.Add(17);
    tree.Add(13);
    tree.Add(14);
    tree.Remove(10);
}