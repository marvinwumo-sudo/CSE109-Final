namespace linkedlist{
class Node {
  public:
    std::string key;
    File item;
    size_t length;
    linkedlist::Node* next;
    Node();
    Node(String key, File value);
    ~Node();
};

Node::Node()
{
    
    this->next = NULL;
}

Node::Node(String key, File item)
{
    this->key = key;
    this->item = item;
    this->next = NULL;
}

Node::~Node()
{

}
}
