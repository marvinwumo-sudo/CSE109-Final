#include <string>
#include "pack109.hpp"


namespace linkedlist{
class Node {
  public:
    string key;
    struct File item;
    size_t length;
    linkedlist::Node* next;
    Node();
    Node(string key, File value);
    ~Node();
};

Node::Node()
{
    this->key = "";
    this->next = NULL;
}

Node::Node(string key, File item)
{
    this->key = key;
    this->item = item;
    this->next = NULL;
}

Node::~Node()
{

}
}
