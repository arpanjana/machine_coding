#include <iostream>
#include <mutex>
#include <thread>
#include <condition_variable>



template <typename K,typename V>
class LRUCache{
    // write the helper function for putting the element at the first and for removing the
    // least recently used element....
    class Node{
        public:
        K key;
        V value;
        Node* next;
        Node* prev;
        Node(K k,V v)
        {
            key  = k;
            value = v;
            next = NULL;
            prev = NULL;
        }
    };
    Node* head;
    Node* tail;
    unordered_map<K, Node*> cache;
    void move_at_front(Node* n){
        if(head == NULL)
        {
            
        }
    }
    public:
    
    
    LRUCache(){
        head = nullptr;
        tail = nullptr;
    }
    
};