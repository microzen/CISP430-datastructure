#include <iostream>

struct Node {
    int value;
    Node *next;
};

Node *MergeSort(Node *head);

Node *Merge(Node *left, Node *right);

void Split(Node *head, Node *&a, Node *&b);

Node *GetMidNode(Node *node);


class SingleLinked {
private:
    Node *head;
public:
    SingleLinked() {
        head = nullptr;
    }

    void Add(int value);

    void Sort();

    void Print();
};

int main() {

    SingleLinked linked;
    // additions
    linked.Add(10);
    linked.Add(9);
    linked.Add(1);
    linked.Add(99);
    linked.Add(3);

    // unsorted
    std::cout << "unsorted: ";
    linked.Print();

    std::cout << "sorted: ";
    linked.Sort();

    // sorted
    linked.Print();
    return 0;
}

void SingleLinked::Add(int value) {
    Node *node = new Node;
    node->value = value;
    node->next = this->head;
    this->head = node;
}

void SingleLinked::Sort() {
    this->head = MergeSort(this->head);
}

void SingleLinked::Print() {
    Node *temp = this->head;
    while (temp != nullptr) {
        std::cout << temp->value << " ";
        temp = temp->next;
    }
    std::cout << "\n";
}

void Split(Node *head, Node *&a, Node *&b) {
    if (head == nullptr) return;

    Node *midNode = GetMidNode(head);

    a = head; // left to mid
    b = midNode->next; // right, from mid's next to the end
    midNode->next = nullptr; //set mid node to null
}

Node *MergeSort(Node *head) {
    // in case there is any null
    if (head == nullptr) return nullptr;
    // the last node
    if (head->next == nullptr) return head;
    // git mid node

    Node *result = nullptr; // merge result, [return]
    //set mid node to null
    Node *left = nullptr;
    Node *right = nullptr;

    Split(head, left, right);

    left = MergeSort(left);
    right = MergeSort(right);

    // merge left and right
    result = Merge(left, right);
    return result;
}

Node *Merge(Node *left, Node *right) {
    Node *head = nullptr;
    // cursor
    Node *p = nullptr;
    while (left != nullptr && right != nullptr) {
        // head
        if (head == nullptr) {
            if (left->value < right->value) {
                head = left;
                left = left->next;
            } else {
                head = right;
                right = right->next;
            }
            p = head;
        } else {
            // there is already head
            if (left->value < right->value) {
                p->next = left;
                left = left->next;
            } else {
                p->next = right;
                right = right->next;
            }
            // move point
            p = p->next;
        }
    }
    if (left != nullptr) p->next = left;
    else p->next = right;
    return head;
}

Node *GetMidNode(Node *node) {
    // in case there is any null
    if (node == nullptr) return nullptr;
    Node *low = node;
    Node *high = node->next;

    while (high != nullptr && high->next != nullptr) {
        low = low->next;
        high = high->next->next;
    }
    return low;
}
