#include <iostream>
#include <unordered_map>
using namespace std;

class LRUCache {
    struct Node {
        int key, val;
        Node *prev, *next;
        Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<int, Node*> mp;
    Node *head, *tail;

    void remove(Node* node) {
        mp.erase(node->key);
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertFront(Node* node) {
        mp[node->key] = node;
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (!mp.count(key)) return -1;
        Node* node = mp[key];
        remove(node);
        insertFront(node);
        return node->val;
    }

    void put(int key, int value) {
        if (mp.count(key))
            remove(mp[key]);

        if (mp.size() == capacity)
            remove(tail->prev);

        insertFront(new Node(key, value));
    }
};


int main() {
    cout << "LRU Cache Test\n";

    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);

    cout << "get(1) -> " << cache.get(1) << endl; 

    cache.put(3, 30);

    cout << "get(2) -> " << cache.get(2) << endl;

    cache.put(4, 40);

    cout << "get(1) -> " << cache.get(1) << endl;
    cout << "get(3) -> " << cache.get(3) << endl;
    cout << "get(4) -> " << cache.get(4) << endl;

    return 0;
}
