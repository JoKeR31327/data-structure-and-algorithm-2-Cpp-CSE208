#include<bits/stdc++.h>
using namespace std;

template <typename K, typename D>
class fibnode {
public:
    K key;
    D data;
    int degree;
    fibnode<K, D>* parent;
    fibnode<K, D>* child;
    fibnode<K, D>* left;
    fibnode<K, D>* right;
    bool mark;
    fibnode(K key, D data){
        this->key = key;
        this->data = data;
        this->degree = 0;
        this->parent = nullptr;
        this->child = nullptr;
        this->left = this;
        this->right = this;
        this->mark = false;
    }
};

template <typename K, typename D>
class fibheap {
public:
    int totalnodes;
    fibnode<K, D>* maxnode;
    fibnode<K, D>* head;
    vector<fibnode<K, D>*> nodes;

    fibheap(){
        totalnodes = 0;
        maxnode = nullptr;
        head = nullptr;
        nodes.resize(1000000, nullptr);
    }

    fibheap<K, D>& make_heap() {
        return *this;
    }

    bool empty()  {
        return totalnodes == 0;
    }

    fibnode<K, D>* insert(K key, D value) {
        fibnode<K, D>* node = new fibnode<K, D>(key, value);
        node->left = node->right = node;
        nodes[key] = node;
        add_to_root(node);

        if (maxnode == nullptr || node->key > maxnode->key) {
            maxnode = node;
        }

        totalnodes++;
        return node;
    }

    fibnode<K, D>* extract_max() {
        fibnode<K, D>* max = maxnode;
        if (max != nullptr) {
            if (max->child != nullptr) {
                fibnode<K, D>* child = max->child;
                do {
                    fibnode<K, D>* nextChild = child->right;
                    add_to_root(child);
                    child->parent = nullptr;
                    child = nextChild;
                } while (child != max->child);
            }
            remove_from_root(max);
            if (max == max->right) {
                maxnode = nullptr;
                head = nullptr;
            } else {
                maxnode = max->right;
                consolidate();
            }
            totalnodes--;
        }
        return max;
    }

    void increase_key(K oldkey, K newkey) {
        fibnode<K, D>* node = nodes[oldkey];
        if (newkey < node->key) {
            return;
        }
        node->key = newkey;
        fibnode<K, D>* parent = node->parent;
        if (parent != nullptr && node->key > parent->key) {
            cut(node, parent);
            cascading_cut(parent);
        }
        if (node->key > maxnode->key) {
            maxnode = node;
        }
    }

    void cut(fibnode<K, D>* node, fibnode<K, D>* parent) {
        un_adopt(parent, node);
        parent->degree--;
        add_to_root(node);
        node->parent = nullptr;
        node->mark = false;
    }

    void cascading_cut(fibnode<K, D>* parent) {
        fibnode<K, D>* grandparent = parent->parent;
        if (grandparent != nullptr) {
            if (!parent->mark) {
                parent->mark = true;
            } else {
                cut(parent, grandparent);
                cascading_cut(grandparent);
            }
        }
    }

    void un_adopt(fibnode<K, D>* parent, fibnode<K, D>* node) {
        if (parent->child == parent->child->right) {
            parent->child = nullptr;
        } else if (parent->child == node) {
            parent->child = node->right;
            node->right->parent = parent;
        }
        node->left->right = node->right;
        node->right->left = node->left;
    }

    void consolidate() {
        int size = static_cast<int>(log(totalnodes) * 2) + 1;
        fibnode<K, D>** array = new fibnode<K, D>*[size];
        for (int i = 0; i < size; ++i) {
            array[i] = nullptr;
        }

        fibnode<K, D>* current = head;
        do {
            fibnode<K, D>* x = current;
            int d = x->degree;
            current = current->right;

            while (array[d] != nullptr) {
                fibnode<K, D>* y = array[d];
                if (x->key < y->key) {
                    swap(x, y);
                }
                link(y, x);
                array[d] = nullptr;
                d++;
            }
            array[d] = x;

        } while (current != head);

        for (int i = 0; i < size; ++i) {
            if (array[i] != nullptr) {
                if (array[i]->key > maxnode->key) {
                    maxnode = array[i];
                }
            }
        }

        delete[] array;
    }

    void link(fibnode<K, D>* y, fibnode<K, D>* x) {
        remove_from_root(y);
        y->left = y->right = y;
        adopt(x, y);
        x->degree++;
        y->parent = x;
        y->mark = false;
    }

    void remove_from_root(fibnode<K, D>* node) {
        if (node == head) {
            head = node->right;
        }
        node->left->right = node->right;
        node->right->left = node->left;
    }

    void add_to_root(fibnode<K, D>* node) {
        if (head == nullptr) {
            head = node;
        } else {
            node->right = head;
            node->left = head->left;
            head->left->right = node;
            head->left = node;
        }
    }

    void adopt(fibnode<K, D>* parent, fibnode<K, D>* node) {
        if (parent->child == nullptr) {
            parent->child = node;
        } else {
            node->right = parent->child->right;
            node->left = parent->child;
            parent->child->right->left = node;
            parent->child->right = node;
        }
    }

    void print(fibnode<K, D>* temp) {
        if (temp != nullptr) {
            cout << "(" << temp->key << "," << temp->data << ")"
                 << "=>";

            fibnode<K, D>* tempChild = temp->child;

            while (tempChild != nullptr) {
                if (tempChild->right != nullptr && tempChild->right != temp->child) {
                    cout << "(" << tempChild->key << "," << tempChild->data << ")"
                         << "=>";
                } else {
                    cout << "(" << tempChild->key << "," << tempChild->data << ")" << endl;
                }

                if (tempChild->child != nullptr) {
                    print(tempChild);
                }

                tempChild = tempChild->right;

                if (tempChild == temp->child) {
                    break; 
                }
            }
        }
        cout << endl;
    }

    void print() {
        int treeCount = 1;
        fibnode<K, D>* temp = maxnode;

        do {
            cout << "tree " << treeCount << ": ";
            print(temp);
            treeCount++;
            temp = temp->right;
        } while (temp != maxnode && temp != nullptr);
    }

    void delete_node(K key) {
        //fibnode<K, D>* x = nodes[key];
        // increase_key(key, INT_MAX);
        // extract_max();
            fibnode<K, D>* node = nodes[key];
        if (node != nullptr) {
        remove_from_root(node);
        if (node == node->right) {
            maxnode = nullptr;
        } else {
            node->right->left = node->left;
            node->left->right = node->right;
            if (node == maxnode) {
                maxnode = node->right;
                consolidate();
            }
        }
        delete node;
        totalnodes--;
    }
    }

    // fibheap<K, D>& meldy(fibheap<K, D>& heap1, fibheap<K, D>& heap2) {
    //     if (heap1.empty()) {
    //         return heap2;
    //     } else if (heap2.empty()) {
    //         return heap1;
    //     }

    //     heap1.add_to_root(heap2.head);

    //     if (heap2.maxnode->key > heap1.maxnode->key) {
    //         heap1.maxnode = heap2.maxnode;
    //     }

    //     heap1.totalnodes += heap2.totalnodes;

    //     heap2.head = nullptr;
    //     heap2.maxnode = nullptr;

    //     return heap1;
    // }

    fibheap<K, D>& meld(fibheap<K, D>& heap1, fibheap<K, D>& heap2) {
        if (heap1.empty()) {
            return heap2;
        } else if (heap2.empty()) {
            return heap1;
        }

        fibnode<K, D>* temp = heap2.head;
        do {
            fibnode<K, D>* next = temp->right;
            heap1.add_to_root(temp);
            temp = next;
        } while (temp != heap2.head);

        if (heap2.maxnode->key > heap1.maxnode->key) {
            heap1.maxnode = heap2.maxnode;
        }

        heap1.totalnodes += heap2.totalnodes;

        heap2.head = nullptr;
        heap2.maxnode = nullptr;

        return heap1;
    }


    fibnode<K, D>* find_max()  {
        return maxnode;
    }
};

template<typename K, typename D>
class priorityqueue {

public:
    fibheap<K, D> heap;
    priorityqueue() {
        heap.make_heap();
    }

    bool is_empty() {
        return heap.empty();
    }

    void insert(K key, D data) {
        heap.insert(key, data);
    }

    fibnode<K, D>* extract_max() {
        return heap.extract_max();
    }

    void increase_key(K oldkey, K newkey) {
        heap.increase_key(oldkey, newkey);
    }

    void delete_key(K key) {
        heap.delete_node(key);
    }

    void meld(priorityqueue<K, D>& other) {
        heap.meld(heap, other.heap);
    }

    fibnode<K, D>* find_max() {
        return heap.find_max();
    }

    void print() {
        heap.print();
    }

    
    bool test(){
    insert(5, 50);
    insert(3, 30);
    insert(8, 80);
    insert(2, 20);
    insert(12, 120);
    insert(7, 70);
    insert(6, 60);
    insert(4, 40);
    
    print();

    fibnode<K, D>* maxNode = extract_max();
    if (maxNode->key != 12) {
        return false;
    }
    cout << "After extracting max element" << endl;
    print();
    
    increase_key(3, 35);
    maxNode = find_max();
    if (maxNode->key != 35) {
        return false;
    }
    cout << "After increasing key of element 3 to 35" << endl;
    print();

    delete_key(5);
    maxNode = find_max();
    if (maxNode->key != 35) {
        return false;
    }
    cout << "After deleting element 5" << endl;
    print();
    
    priorityqueue<K, D> otherHeap;
    otherHeap.insert(10, 100);
    meld(otherHeap);
    maxNode = find_max();
    if (maxNode->key != 35) {
        return false;
    }
    cout << "After melding with another heap" << endl;
    print();
    return true;
    }
};



int main() {
    priorityqueue<int, int> pq;
  if(pq.test())cout<<"passed"<<endl;
  else cout<<"not passed"<<endl;
  
    return 0;
}
