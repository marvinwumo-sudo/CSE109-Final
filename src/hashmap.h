#include "linkedlist.h"
#include <functional>


class HashMap {
  private:
    // The backbone of the hash set. This is an array of Linked List pointers.
    linkedlist::LinkedList** array;

    // The number of buckets in the array
    size_t size; 

    // Generate a prehash for an item with a given size
    unsigned long prehash(String key);

  public:
    
    // Initialize an empty hash set, where size is the number of buckets in the array
    HashMap(size_t size);
    HashMap();
    // Free all memory allocated by the hash set
    ~HashMap();

    // Hash an unsigned long into an index that fits into a hash set
    unsigned long hash(String key);

    // Insert item in the set. Return true if the item was inserted, false if it wasn't (i.e. it was already in the set)
    // Recalculate the load factor after each successful insert (round to nearest whole number).
    // If the load factor exceeds 70 after insert, resize the table to hold twice the number of buckets.
   // bool insert(String key);

    // Remove an item from the set. Return true if it was removed, false if it wasn't (i.e. it wasn't in the set to begin with)
    bool remove(Key key);

    // Return true if the item exists in the set, false otherwise
    bool contains(Key key);

    // Resize the underlying table to the given size. Recalculate the load factor after resize
    //void resize(size_t new_size);

    // Returns the number of items in the hash set
    size_t len();

    // Returns the number of items the hash set can hold before reallocating
    size_t capacity();

    // Print Table. You can do this in a way that helps you implement your hash set.
    void print();

    bool insert(String key, File value);


    File get(String key);

};



unsigned long HashSet::prehash(String key) 
{
    int s = sizeof(item);
    int k = 0;
    unsigned long h = 5381;
    char* myptr = (char*)&item;
    while (k<s) 
    {
      char* c = (char*)(myptr+k); 
	    h = ((h << 5) + h) + *c;
      k++;
    }
    return h;
}


HashSet::HashSet(size_t size)
{
  this->array = new linkedlist::LinkedList*[size];
  for(int i =0;i<size;i++)
  {
    this->array[i] = new linkedlist::LinkedList();
  }
  this->size=size;
}


HashSet::HashSet()
{
  this->array = new linkedlist::LinkedList*[10];
  for(int i =0;i<10;i++)
  {
    this->array[i] = new linkedlist::LinkedList();
  }
  this->size=10;
}


HashSet::~HashSet()
{
  for(int i = 0;i<this->size;i++)
  {
    array[i]->~LinkedList();
  }
}


unsigned long HashSet::hash(String key)
{
  unsigned long pre = this->prehash(key);
  unsigned long s = (unsigned long)(pre%this->size);
  return s;
}


/*bool HashSet::insert(String key)
{
  if(this->contains(item)==true)
  {
    return false;
  }
  unsigned long hashed = hash(item);
  this->array[hashed]->insertAtTail(item);
  int buckets = 0;
  for(int i =0;i<this->size;i++)
  {
    if(this->array[i]->length>0)
    {
      buckets++;
    }
  }
  double loadfactor = (double)(buckets)/(double)(this->size);
  if(loadfactor>=0.70)
  {
    this->resize(this->size*2);
  }
  return true;
}*/


bool HashSet::remove(String key)
{
  if(this->contains(key)==false)
  {
    return false;
  }
  unsigned long hashed = hash(key);
  File s = this->array[hashed]->remove(key);
  if(s==null)
  {
    return false;
  }
  return true;
}


bool HashSet::contains(String key)
{
  unsigned long hashed = hash(key);
  bool res = this->array[hashed]->containsItem(key);
  return res;
}


/*void HashSet::resize(size_t new_size)
{
  linkedlist::LinkedList** old = this->array;
  T element[this->len()];
  size_t limit = this->size;
  size_t currentindex = 0;
  for(size_t i =0;i<limit;i++)
  {
    if(this->array[i]->length>0)
    {
      for(int j = 0;j<this->array[i]->length;j++)
      {
        element[currentindex++] = this->array[i]->itemAtIndex(j);
      }
    }
  }
  this->size = new_size;
  this->array = new linkedlist::LinkedList<T>*[new_size];
  for(int i =0;i<new_size;i++)
  {
    this->array[i] = new linkedlist::LinkedList<T>();
  }
  for(int i =0;i<currentindex;i++)
  {
    this->insert(element[i]);
  }
  for(int i = 0;i<limit;i++)
  {
    old[i]->~LinkedList();
  }
}*/


size_t HashSet::len()
{
  size_t len = 0;
  for(int i =0;i<this->size;i++)
  {
    len += this->array[i]->length;
  }
  return len;
}



size_t HashSet::capacity()
{
  return (size_t)(0.7*(double)this->size) - 1;
}


void HashSet::print()
{
  for(int i =0;i<this->size;i++)
  {
    printf("List %d: ",i+1);
    this->array[i]->printList();
    printf("\n");
  }
}

bool HashSet::insert(String key, File value){
   unsigned long hashed = hash(key);
  if(this->contains(key)==true)
  {
  this->array[hashed]->remove(key);
  this->array[hashed]->insertAtTail(key,value);

  
    return true;
  }
  
  this->array[hashed]->insertAtTail(item);
  int buckets = 0;
  for(int i =0;i<this->size;i++)
  {
    if(this->array[i]->length>0)
    {
      buckets++;
    }
  }
  double loadfactor = (double)(buckets)/(double)(this->size);
 
  return false;
}



File HashSet::get(String key){
  unsigned long hashed = hash(key);
  if (this->contains(key)==true){
    return this->array[hashed]->itemAtKey(key);

  }
  throw std::out_of_range("Key not found");
}
