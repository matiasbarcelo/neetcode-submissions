class Node{
    public:
    int key;
    int value;
    Node* next;
    Node* prev;

    Node(int givenKey, int givenVal){
        key = givenKey;
        value = givenVal;
        next = nullptr;
        prev = nullptr;
    }
};

class LRUCache {
public:

    map<int, Node*> le_hash;
    int le_capacity;
    Node* dummy_LRU;
    Node* dummy_MRU;

    LRUCache(int capacity) {
        le_capacity = capacity;
        dummy_LRU = new Node(-1, -1);
        dummy_MRU = new Node(-1, -1);
        dummy_LRU -> next = dummy_MRU;
        dummy_MRU -> prev = dummy_LRU;
    }

    // memory management
    ~LRUCache(){
        Node* current_node = dummy_LRU;
        while (current_node != nullptr){
            Node* next_node = current_node -> next;
            delete current_node;
            current_node = next_node;
        }
    }
    
    // remove node
    void remove(Node* givenNode){
        Node* next_node = givenNode -> next;
        Node* prev_node = givenNode -> prev;
        prev_node -> next = next_node;
        next_node -> prev = prev_node;
    }
    
    // insert just to the left of MRU dummy
    void insert(Node* givenNode){
        Node* prev_node = dummy_MRU -> prev;
        prev_node -> next = givenNode;
        givenNode -> prev = prev_node;
        givenNode -> next = dummy_MRU;
        dummy_MRU -> prev = givenNode;
    }

    int get(int key) {
        // if it's in the hash
        if (le_hash.contains(key)){
            // remove from where it was before
            remove(le_hash[key]);
            // insert it as MRU
            insert(le_hash[key]);
            // return the val
            return le_hash[key] -> value;
        }
        // otherwise just return -1
        else{
            return -1;
        }
    }
    
    void put(int key, int value) {
        // if it's a key that's already in there
        if (le_hash.contains(key)){
            remove(le_hash[key]);
            delete le_hash[key];
        }
        else if (le_hash.size() + 1 > le_capacity){
            // remove the LRU next node's key from the hash
            le_hash.erase(dummy_LRU -> next -> key);
            Node* node_holder = dummy_LRU -> next;
            // remove the node
            remove(dummy_LRU -> next);
            delete node_holder;
        }

        // create a new node
        Node* new_node = new Node(key, value);
        // make sure the hash points to the new node
        le_hash[key] = new_node;
        // insert it as MRU
        insert(le_hash[key]);
    }
};
