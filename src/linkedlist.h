#include <stdio.h>
#include <stdbool.h>
#include "llnode.h"
#include <stdlib.h>

namespace linkedlist{


class LinkedList {
  private:
    linkedlist::Node* head;
    linkedlist::Node* tail;
  public:
    size_t length;
    LinkedList();
    ~LinkedList();
    size_t insertAtTail(String key,File item);
    size_t insertAtHead(String key,File item);
    size_t insertAtIndex(size_t index, String key,File item);
    File removeTail();
    void printList();
    File removeHead();
    File removeAtIndex(size_t index);
    bool containsItem(String key);
    File itemAtKey(String key);
    File remove(String key);
    void insert(String key, FIle item);
};

    
    LinkedList::LinkedList()
    {
        head = new Node();
        tail = new Node();
        this->head=NULL;
        this->tail=NULL;
        this->length=0;
    }

    
    LinkedList::~LinkedList()
    {
        Node* temp = this->head;
        while(temp!=NULL)
        {
            Node* t = temp;
            temp = temp->next;
            free(t);
        }
    }



   
    size_t LinkedList::insertAtTail(String key,File item)
    {
        Node* node = new Node(key,item);
        if (node == NULL) {
            return 1;
        }
        //if list is empty.
        if(this->head == NULL) {
            this->head = node;
            this->tail = node;
        } else {
            this->tail->next  = node;
            this->tail 	= this->tail->next;
        }
        this->length++;	
        return 0;
    }

   
    bool LinkedList::containsItem(String key)
    {
        Node* current = this->head;
        for(int i=0;i<this->length;i++)
        {
            if(current->key==key)
            {
                return true;
            }
            current = current->next;
        }
        return false;
    }

   
    size_t LinkedList::insertAtHead(String key,File item)
    {
        Node* node = new Node(key,item);
        if (node == NULL) {
            return 1;
        }
        //if list is empty.
        if(this->head == NULL) {
            this->head = node;
            this->tail = node;
        } else {
            node->next 	= this->head;
            this->head 	= node;
        }
        this->length++;	
        return 0;
    }

    size_t LinkedList::insertAtIndex(size_t index, String key,File item)
    {
        if(index==0)
        {
            return insertAtHead(key,item);
        }
        Node* current = this->head;
        Node* items = new Node(key,item);
        if(items==NULL)
        {
            return 1;
        }
        for(int i =0;i<index-1;i++)
        {
            current = current->next;
        }
        items->next = current->next;
        current->next = items;
        return 0;
    }

    
    File LinkedList::removeTail()
    {
        Node* temp;
        int i = 0;
        File item;
        if(this->tail == NULL) 
        {	
            // List is Empty	
            return 0;
        }
        else 
        {
            temp = this->head;

            // Iterate to the end of the list
            while(temp->next != this->tail) { 
                temp = temp->next;
            }

            item = this->tail->item;

            Node* old_tail = this->tail;
            this->tail = temp;
            this->tail->next = NULL;	
            free(old_tail);	
        }
        this->length--;	
        return item;
    }

    
    File LinkedList::removeHead()
    {
        File item;
        if(this->head == NULL) 
        {	
            // List is Empty	
            return 0;
        } 
        else 
        {
            item = this->head->item;
            Node* old_head = this->head;
            this->head = this->head->next;	
            free(old_head);	
        }
        this->length--;	
        return item;
    }

    
    File LinkedList::remove(String key)
    {
        int index = -1;
        
        File  temp = nullptr;
        Node* current = this->head;
        for(int i=0;i<this->length;i++)
        {
            index++;
            if(current->key==key)
            {
                temp = this->removeAtIndex(index);
                return temp;
            }
            current = current->next;
            if(current==NULL)
            {
                break;
            }
        }
        return temp;
    }

   
    File LinkedList::removeAtIndex(size_t index)
    {
        if (index < 0 || index >= this->length)
        {
            return 0;
        }
        if (index == 0)
        {
            return removeHead();
        }
        if (index == length - 1)
        {
            return removeTail();
        }
        Node* cN = this->head;
        size_t limit = this->length;
        for (size_t i = 0; i < limit; i++)
        {
            if (i + 1 == index)
            {
                File returnVal = cN->next->item;
                free(cN->next);
                cN->next = cN->next->next;
                this->length--;
                return returnVal;
            }
        }
        return 0;
    }


    
    File LinkedList::itemAtKey(String key)
    {


        
        
        Node* current = this->head;
        for(int i=0;i<this->length;i++)
        {
            
            if(current->key==key)
            {
                
                return current->item;
            }
            current = current->next;
            if(current==NULL)
            {
                break;
            }
        }
        return nullptr;
    }


    
    void LinkedList::printList()
    {
        size_t limit = this->length;
        if (!this->length)
        {
            printf("Empty");
        }
        Node* cP = this->head;
        for (size_t i = 0; i < limit; i++)
        {
            printf("%d -> ", cP->item);
            cP = cP->next;
        }
    }

  
    
}
