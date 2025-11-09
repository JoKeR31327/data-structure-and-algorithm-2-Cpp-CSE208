#include <bits/stdc++.h>
#include "color.hpp"
using namespace std;

template <typename k, typename d>
class node {
public:
    k key;
    d data;
    bool native=false;
    node* parent, *left, *right;

    node(k ke, d val, bool red, node* p = NULL, node* l = NULL, node* r = NULL) {
        key = ke;
        data = val;
        native = red;
        parent = p;
        left = l;
        right = r;
    }
};

template <typename k, typename d>
class redblacktree {
public:
    node<k, d>* root;

    redblacktree() {
        root = NULL;
    }

    void lefting(node<k, d>* troot) {
        node<k, d>* temp = troot->right;
        troot->right = temp->left;

        if (temp->left != NULL)
            temp->left->parent = troot;

        temp->parent = troot->parent;

        if (troot->parent == NULL)
            root = temp;
        else if (troot == troot->parent->left)
            troot->parent->left = temp;
        else
            troot->parent->right = temp;

        temp->left = troot;
        troot->parent = temp;
    }

    void righting(node<k, d>* troot) {
        node<k, d>* temp = troot->left;
        troot->left = temp->right;

        if (temp->right != NULL)
            temp->right->parent = troot;

        temp->parent = troot->parent;

        if (troot->parent == NULL)
            root = temp;
        else if (troot == troot->parent->left)
            troot->parent->left = temp;
        else
            troot->parent->right = temp;

        temp->right = troot;
        troot->parent = temp;
    }

    void insert(k key, d data) {
        node<k, d>* add = new node<k, d>(key, data, true);
        node<k, d>* troot = root;
        node<k, d>* temp = NULL;
           node<k, d>* exists = searching(key);
    if (exists != NULL) {
        exists->data = data;
        return;
    }
        while (troot != NULL) {
            temp = troot;
            if (add->key < troot->key)
                troot = troot->left;
            else
                troot = troot->right;
        }
        add->parent = temp;
        if (add->parent == NULL)
            root = add;
        else if (add->key < temp->key)
            temp->left = add;
        else
            temp->right = add;

        inserting(add);
    }

    void inserting(node<k, d>* troot) {
        while (troot->parent != NULL && troot->parent->native) {
            if (troot->parent->parent->left == troot->parent) {
                node<k, d>* temp = troot->parent->parent->right;
                if (temp != NULL && temp->native) {
                    troot->parent->native = false;
                    temp->native = false;
                    troot->parent->parent->native = true;
                    troot = troot->parent->parent;
                } else {
                    if (troot == troot->parent->right) {
                        troot = troot->parent;
                        lefting(troot);
                    }
                    troot->parent->native = false;
                    troot->parent->parent->native = true;
                    righting(troot->parent->parent);
                }
            } else {
                node<k, d>* temp = troot->parent->parent->left;
                if (temp != NULL && temp->native) {
                    troot->parent->native = false;
                    temp->native = false;
                    troot->parent->parent->native = true;
                    troot = troot->parent->parent;
                } else {
                    if (troot == troot->parent->left) {
                        troot = troot->parent;
                        righting(troot);
                    }
                    troot->parent->native = false;
                    troot->parent->parent->native = true;
                    lefting(troot->parent->parent);
                }
            }
        }
        root->native = false;
    }

    void replacing(node<k, d>* a, node<k, d>* b) {
        if (a->parent == NULL)
            root = b;
        else if (a == a->parent->right)
            a->parent->right = b;
        else
            a->parent->left = b;

        if (b != NULL)
            b->parent = a->parent;
    }

    node<k, d>* searching(k key) {
        node<k, d>* temp = root;
        while (temp != NULL) {
            if (key == temp->key)
                return temp;
            else if (key > temp->key)
                temp = temp->right;
            else
                temp = temp->left;
        }
        return NULL;
    }

    node<k, d>* findmin(node<k, d>* troot) {
        while (troot->left != NULL) {
            troot = troot->left;
        }
        return troot;
    }

    

   
    void deleting(node<k, d>* troot) {
        while (troot != root && !troot->native) {
            node<k, d>* temp;
            node<k, d>* proot= troot->parent;
            if (troot == proot->left) {
                temp = proot->right;
                if (temp->native) {
                    temp->native = false;
                    proot->native = true;
                    lefting(proot);
                    temp = proot->right;
                }
                if (!temp->right->native && !temp->left->native) {
                    temp->native = true;
                    troot = proot;
                } else {
                    node<k,d>* proot=proot;
                    if (!temp->left->native) {
                        temp->right->native = false;
                        temp->native = true;
                        righting(temp);
                        temp = proot->right;
                        temp=proot->right;
                    }
                    temp->native = proot->native;
                    proot->native = false;
                    temp->left->native = false;
                    lefting(proot);
                    troot = root;
                }
            } else {
                temp = proot->left;
                if (temp->native) {
                    temp->native = false;
                    proot->native = true;
                    righting(proot);
                    temp = proot->left;
                }
                if (!temp->left->native && !temp->right->native) {
                    temp->native = true;
                    troot = proot;
                } else {
                    if (!temp->right->native) {
                        temp->left->native = false;
                        temp->native = true;
                        lefting(temp);
                        temp = proot->left;
                    }
                    temp->native = proot->native;
                    proot->native = false;
                    temp->right->native = false;
                    righting(proot);
                    troot = root;
                }
            }
        }
        troot->native = false;
    }


node<k, d>* findmax(node<k, d>* troot) {
    while (troot->right != NULL) {
        troot = troot->right;
    }
    return troot;
}

void remove(k key) {
    node<k, d>* troot = searching(key);
    if (troot == NULL){
    cout << "Not found" << endl;
        return;
    }
    node<k, d>* temp = troot;
    node<k, d>* proot = NULL;
    bool native = temp->native;

    if (troot->left == NULL) {
        proot = troot->right;
        replacing(troot, troot->right);
    } else if (troot->right == NULL) {
        proot = troot->left;
        replacing(troot, troot->left);
    } else {
        temp = findmax(troot->left);
        native = temp->native;
        proot = temp->left; 
        if (temp->parent != troot) {
            replacing(temp, temp->left); 
            temp->left = troot->left;
            temp->left->parent = temp;
        }
        replacing(troot, temp);
        temp->right = troot->right;
        temp->right->parent = temp;
        temp->native = troot->native;
    }
    delete troot;

    if (!native && proot != NULL)
        deleting(proot);
}



    void clear() {
        while (root != NULL)
            remove(root->key);
    }

    bool empty() {
        return root == NULL;
    }

    int totalnodes(node<k, d>* node) const {
        if (node == NULL)
            return 0;
        return 1 + totalnodes(node->left) + totalnodes(node->right);
    }

    int size() {
        return totalnodes(root);
    }

    void printing(node<k, d>* root) {
        if (root != NULL) {
            if (root->native)
                cout << hue::red << root->key << "_" << root->data << hue::reset;
            else
                cout << hue::black << root->key << "_" << root->data << hue::reset;
            if (root->left != NULL || root->right != NULL) {
                cout << "(";
                printing(root->left);
                cout << ",";
                printing(root->right);
                cout << ")";
            }
        }
    }

    void print() {
        printing(root);
        cout << endl;
    }

    void level() {
        if (size() == 0) {
            return;
        }

        queue<node<k, d>*> q;
        q.push(root);

        while (!q.empty()) {
            node<k, d>* current = q.front();
            q.pop();

            if (current->native)
                cout << hue::red;
            else
                cout << hue::black;

            cout << current->key << " => " << current->data << hue::reset << " " << endl;

            if (current->left != nullptr)
                q.push(current->left);

            if (current->right != nullptr)
                q.push(current->right);
        }

        cout << endl;
    }
};
