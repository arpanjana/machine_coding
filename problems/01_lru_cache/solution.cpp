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
        
        // so here I need to check if the element exist in the map or not..
        if(cache.find(key)!=cache.end())
        {
            // key exists and we need to check it's previous and next element
            if(temp->next !=NULL){
                Node* temp = cache[key];
                temp->prev = temp->next;
                temp->next = head;
                head = temp;
                return;
            }
        }
        // otherwise this is a new node simply attach it to the head...
        else{
            if(head == NULL)
            {
                head = n;
                tail = n;
                return;
            }
            else{
                n->next = head;
                head = n;
            }
        }

    }
    remove()
    public:
    
    
    LRUCache(){
        head = nullptr;
        tail = nullptr;
    }

    bool get(K key,V value)
    {
        // if the element itself is not there return false....
        // if the element is there then we need to check the node of it and
        // and then share the node to the move_at_front
    }
    void put(K key,V value)
    {
        // if the element is there will we consider duplicate value 
        // what will happen if the key is already there then what we need to
        // do in that case will we need to modify the existing element or
        // we will create a new key , value pair irrespective of tha I am going 
        // with later option...
        Node* n = new Node(key,value);
        move_at_front(n);
    }
    
};