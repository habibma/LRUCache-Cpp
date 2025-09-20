#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <set>
#include <cassert>
using namespace std;

/*
    To make a doubly linked list which it can save data od each member,
    we need to make a struct for each member. We name it Node and this is
    the blueprint.
    In every intance of this struct, we save:
        - pointers to previous and next member
        - key and value we get from the user
    and we define the constructor to take those data;
    But why we need doubly linked list?
        Because doubly linked list is the best for fast reordering (move-to-front, remove tail).
*/
struct Node
{
   Node* next;
   Node* prev;
   int value;
   int key;
   Node( Node* p, Node* n, int k, int val ) : prev(p), next(n), key(k), value(val) {};
   Node( int k, int val ) : prev(NULL), next(NULL), key(k), value(val){};
};

/* 
    Cache is the base class; the class we only use it for those common structure each derived class would have.
        - map the key to the node in the linked list
        - cp the capacity
        - tail to point to the last member of linked list
        - head to point to the first member of linked list
    Since this class is only for subclasses and It has not a instance, we make it abstract base class with set and get pure virtual.
    And, We will have two function, so that, the interface (function signature) is shared, but the implementation is not:
    - get
    - set
*/
class Cache
{
    protected: // they are only accesseble by derived classes 
        map<int,Node*>  mp; //map stores the key-node pairs, and wise to know, searching in a map structure is lighter than traversing over the nodes.
        int             cp;  // Cache can not store more then specific number of data
        Node*           tail; // doubly linked list tail pointer using for modifying linked list
        Node*           head; // doubly linked list head pointer using for modifying linked list

        virtual void    set(int, int) = 0; //set function
        virtual int     get(int) = 0; //get function
};


/* 
    LRU Cache is a variant of caching that preserve data ordered by their amount of use.
*/
class LRUCache : public Cache
{
    public:
        LRUCache(int capacity) {
            cp = capacity;
            head = tail = NULL;
        }
        // To set/insert the value of the key. note that we are overriding the behavior of set
        void set(int key, int value) override
        {
            // if present
            if (mp.find(key) != mp.end())
            {
                Node* node = mp[key];
                node->value = value;
                moveToHead(node);   
            }
            //otherwise add the key as the most recently used key
            else {
                Node* newNode = new Node(key, value);
                // If the cache has reached its capacity, it should replace the least recently used key with a new key.
                if ((int)mp.size() == cp)
                {
                    mp.erase(tail->key);
                    removeNode(tail);
                }
                pushNodeToList(newNode);
                mp[key] = newNode;
            }
        }
        // To get the value of the key. note that we are overriding the behavior of get
        int get(int key) override
        {
            // if the key doesn't exist in the cache
            if (mp.find(key) == mp.end())
                return -1;
            // default behavior
            Node* node = mp[key];
            moveToHead(node);
            return node->value;
        }

    private: // helper functions come in privete section
        // To remove a node we should bypass the node
        // Before: prev <-> node <-> next
        // After : prev <-> next
        void    removeNode(Node* node)
        {
            if (!node)
                return ;
            
            if (node->prev)
                node->prev->next = node->next;
            else // node is head, so...
                head = node->next;

            if (node->next)
                node->next->prev = node->prev;
            else // node is tail, so...
                tail = node->prev;
           
            if (!head)  // if list becomes empty
                tail = NULL;
        }
        // To insert the node at the first place we should do:
        void    pushNodeToList(Node* node)
        {
            // to insert
            node->prev = NULL;
            node->next = head;

            if (head) // if head exists
                head->prev = node;

            head = node; // head from now on is the node;

            if (!tail) // if the list is empty
                tail = node; // had and tail points the same node;

        }
        // If the node exists in the list and we want to move it the first we use this function
        void    moveToHead(Node* node)
        {
            removeNode(node);
            pushNodeToList(node);
        }
};

/*
    Our progaram take inputs:
        - n: the number of lines containing get or set commands
        - capacity: the capacity  of the cache.
*/
int main()
{
   int n, capacity, i;

   cin >> n >> capacity;
   LRUCache l(capacity);
   for (i = 0; i < n; i++)
   {
      string command;

      cin >> command;
      if (command == "get")
      {
         int key;
         cin >> key;
         cout << l.get(key) << endl;
      } 
      else if (command == "set")
      {
         int key, value;
         cin >> key >> value;
         l.set(key,value);
      }
   }
   return 0;
}
