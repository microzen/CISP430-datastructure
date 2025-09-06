#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// *****
// A sort function at the end, but I didn't use it for this assignment because ordering when adding is more efficient.
// *****

/// Node struct
struct double_node {
    // value
    string name;
    double_node *next;
    double_node *previous;
};
/// List
struct list {
    double_node *head;
    double_node *tail;
};

/// Prepend a node to the list
void ListPrepend(list *, double_node *);

/// Insert a element before a node
void ListInsertBefore(list*, double_node*, double_node*);

/// Remove a node from list
void ListRemove(list *, double_node *);

/// DoubleLinked List
class OrderedDoubleLinkedList {
private:
    list *_l;

    double_node *findByName(const string name);

public:
    OrderedDoubleLinkedList();

    // add a name to the end of the list
    void add(const string name);

    // remove a element from list by name
    void remove(const string name);

    // get the first element
    double_node *begin();

    // to get the last element
    double_node *end();
};

int main(int argc, char **argv) {
    // input path
    const string PATH = "input.txt";
    // output path
    const string OUTPATH = "output.txt";
    OrderedDoubleLinkedList list;
    // input file stream
    ifstream ifs(PATH);

    if (!ifs.is_open()) {
        std::cerr << "Failed to open the file." << std::endl;
        return 1; // Return an error code
    }

    string str;
    // loop for reading file
    while (ifs >> str) {
        if (str == "delete") {
            ifs >> str;
            list.remove(str);
        } else {
            list.add(str);
        }
    }

    ifs.close();

    // output file stream
    ofstream out(OUTPATH);
    double_node *temp = list.begin();
    while (temp) {
        out << temp->name << endl;
        temp = temp->next;
    }
    out << "================" << endl;
    temp = list.end();
    while (temp) {
        out << temp->name << endl;
        temp = temp->previous;
    }
    out.close();

}


void ListPrepend(list *list, double_node *node) {
    if (list->tail == nullptr) {
        list->tail = node;
        list->head = node;
    } else {
        node->previous = list->tail;
        list->tail->next = node;
        list->tail = node;
    }
}
void ListInsertBefore(list* list,double_node*node, double_node* newnode){
    if (list->head == nullptr) {
        list->tail = node;
        list->head = node;
    }else if(node == list->head){
        list->head = newnode;
        node->previous = newnode;
        newnode->next = node;
    }else{
        newnode->previous = node->previous;
        newnode->next = node;
        node->previous->next = newnode;
        node->previous = newnode;
    }
}
void ListRemove(list *list, double_node *node) {
    if (list->head == list->tail) {
        list->head = nullptr;
        list->tail = nullptr;
    } else if (list->head == node) {
        list->head = node->next;
        list->head->previous = nullptr;
    } else if (list->tail == node) {
        list->tail = node->previous;
        list->tail->next = nullptr;
    } else {
        node->next->previous = node->previous;
        node->previous->next = node->next;
    }
}

OrderedDoubleLinkedList::OrderedDoubleLinkedList() {
    this->_l = new list();
    this->_l->head = nullptr;
    this->_l->tail = nullptr;
}

void OrderedDoubleLinkedList::add(const string name) {
    double_node *node = new double_node();
    node->name = name;
    node->next = nullptr;
    node->previous = nullptr;

    double_node *temp = this->_l->head;
    while (temp){
        if(name < temp->name){
            ListInsertBefore(this->_l,temp,node);
            clog << "log add: " << node->name << " before " <<temp->name << "." << endl;
            return;
        }
        temp = temp->next;
    }
    ListPrepend(this->_l, node);
    clog << "log add:" << node->name << "." << endl;
}

void OrderedDoubleLinkedList::remove(const string name) {
    double_node *node = findByName(name);
    if (node) {
        ListRemove(this->_l, node);
        clog << "log remove:" << node->name << "." << endl;
        delete node;
    }
}

double_node *OrderedDoubleLinkedList::findByName(const string name) {
    double_node *n = _l->head;
    while (n) {
        if (n->name == name) {
            clog << "log find: " << n->name << "." << endl;
            return n;
        }
        n = n->next;
    }
    clog << "log \"" << name << "\" can not be found." << endl;
    return nullptr;
}

double_node *OrderedDoubleLinkedList::begin() {
    return this->_l->head;
}

double_node *OrderedDoubleLinkedList::end() {
    return this->_l->tail;
}
