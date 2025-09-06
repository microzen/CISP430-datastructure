//
// Created by Microzenas on 9/13/23.
//

struct Node{
    int value;
    Node *next;
};
void addNode(Node *&head, int value){
    Node *node = new Node;
    node->value = value;
    node->next = head;
    head = node;
}
void deleteNode(Node *&head){
    if(head){
        deleteNode(head->next);
        delete head;
    }
}

Node* reverseNode(Node *head){
    Node *temp;
    if(head->next) {
        temp = reverseNode(head->next);
        head->next->next = head;
        head->next = nullptr;
    }else{
        temp = head;
    }
    return temp;
}