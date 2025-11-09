#include "rbt.hpp"
using namespace std;

template <typename k, typename d>
class MAP{
public:
    redblacktree<k, d> tndr;

    void insert(k key, d value) {
        tndr.insert(key, value);
        print();
    }

    void remove(k key) {
        tndr.remove(key);
        print();
    }

    bool clear() {
        if (tndr.empty()) {
            return false;
        } else {

            tndr.clear();
            return true;
        }
        return false;
    }

    bool find(k key) {
        node<k, d>* result = tndr.searching(key);
        return result != NULL;
    }

    bool empty() {
        return tndr.empty();
    }

    int size() {
        return tndr.size();
    }

    void iteration() {
        tndr.level();
    }

    void print() {
        //cout << tndr.size() << endl;
        tndr.print();
    }
};

int main() {
       MAP<int, string> rft;

    while (true) {
        string operation;
        cin >> operation;

        if (operation == "I") {
            int key;
            string value;
            cin >> key >> value;
            rft.insert(key, value);
        } else if (operation == "E") {
            int key;
            cin >> key;
            rft.remove(key);
        } else if (operation == "Clr") {
            if(!rft.clear())cout<<"unsuccessful"<<endl;
            else cout<<"succeed"<<endl;
        } else if (operation == "F") {
            int key;
            cin >> key;
            if(rft.find(key))cout<<key<<" "<<"found"<<endl;
            else cout<<key<<" "<<"not found"<<endl;
        } else if (operation == "Em") {
           if(rft.empty())cout<<"yes"<<endl;
           else cout<<"no"<<endl;
        } else if (operation == "S") {
           cout<< rft.size()<<endl;
        } else if (operation == "Itr") {
            rft.iteration();
        } else if (operation == "exit") {
            break;
        } else {
            cout << "Invalid operation. Try again." << endl;
        }
    }
    return 0;
}