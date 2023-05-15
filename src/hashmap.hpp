#include "linkedlist.hpp"
#include <functional>
#include <vector>
#include <string>
#include "pack109.hpp"


class HashMap {
  private:
    // The backbone of the hash set. This is an array of Linked List pointers.
    linkedlist::LinkedList** array;

    // The number of buckets in the array
    size_t size; 

    // Generate a prehash for an item with a given size
    unsigned long prehash(string key);

  public:
    
    // Initialize an empty hash set, where size is the number of buckets in the array
    HashMap(size_t size);
    HashMap();
    // Free all memory allocated by the hash set
    ~HashMap();

    // Hash an unsigned long into an index that fits into a hash set
    unsigned long hash(string key);

    // Remove an item from the set. Return true if it was removed, false if it wasn't (i.e. it wasn't in the set to begin with)
    bool remove(string key);

    // Return true if the item exists in the set, false otherwise
    bool contains(string key);

    // Resize the underlying table to the given size. Recalculate the load factor after resize
    //void resize(size_t new_size);

    // Returns the number of items in the hash set
    size_t len();

    // Returns the number of items the hash set can hold before reallocating
    size_t capacity();

    // Print Table. You can do this in a way that helps you implement your hash set.
    void print();

    bool insert(string key, File value);


    File get(string key);

};



unsigned long HashMap::prehash(string key) 
{
    int s = sizeof(key);
    int k = 0;
    unsigned long h = 5381;
    char* myptr = (char*)&key;
    while (k<s) 
    {
      char* c = (char*)(myptr+k); 
	    h = ((h << 5) + h) + *c;
      k++;
    }
    return h;
}


HashMap::HashMap(size_t size)
{
  this->array = new linkedlist::LinkedList*[size];
  for(int i =0;i<size;i++)
  {
    this->array[i] = new linkedlist::LinkedList();
  }
  this->size=size;
}


HashMap::HashMap()
{
  this->array = new linkedlist::LinkedList*[10];
  for(int i =0;i<10;i++)
  {
    this->array[i] = new linkedlist::LinkedList();
  }
  this->size=10;
}


HashMap::~HashMap()
{
  for(int i = 0;i<this->size;i++)
  {
    array[i]->~LinkedList();
  }
}


unsigned long HashMap::hash(string key)
{
  unsigned long pre = this->prehash(key);
  unsigned long s = (unsigned long)(pre%this->size);
  return s;
}





bool HashMap::remove(string key)
{
  if(this->contains(key)==false)
  {
    return false;
  }
  unsigned long hashed = hash(key);
  File s = this->array[hashed]->remove(key);
  if(s.name =="")
  {
    return false;
  }
  return true;
}


bool HashMap::contains(string key)
{
  unsigned long hashed = hash(key);
  bool res = this->array[hashed]->containsItem(key);
  return res;
}




size_t HashMap::len()
{
  size_t len = 0;
  for(int i =0;i<this->size;i++)
  {
    len += this->array[i]->length;
  }
  return len;
}



size_t HashMap::capacity()
{
  return (size_t)(0.7*(double)this->size) - 1;
}


void HashMap::print()
{
  for(int i =0;i<this->size;i++)
  {
    printf("List %d: ",i+1);
    this->array[i]->printList();
    printf("\n");
  }
}

bool HashMap::insert(string key, File value){
   unsigned long hashed = hash(key);
  if(this->contains(key)==true)
  {
  this->array[hashed]->remove(key);
  this->array[hashed]->insertAtTail(key,value);

  printf("File stored\n");
    return true;
  }
  
  this->array[hashed]->insertAtTail(key,value);
  int buckets = 0;
  for(int i =0;i<this->size;i++)
  {
    if(this->array[i]->length>0)
    {
      buckets++;
    }
  }
  double loadfactor = (double)(buckets)/(double)(this->size);
  printf("File stored\n");
 
  return false;
}



File HashMap::get(string key){
  unsigned long hashed = hash(key);
  if (this->contains(key)==true){
    return this->array[hashed]->itemAtKey(key);

  }
  throw std::out_of_range("Key not found");
}
