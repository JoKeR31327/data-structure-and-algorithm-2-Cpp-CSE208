#include <bits/stdc++.h>

using namespace std;

const long long mod = 1e9 + 7;

int findclosestprime(int n)
{
    for (int i = n; i < 2 * n; ++i)
    {
        bool isprime = true;
        for (int j = 2; j * j <= i; ++j)
        {
            if (i % j == 0)
            {
                isprime = false;
                break;
            }
        }
        if (isprime)
        {
            return i;
        }
    }
    return -1;
}

long long hashone(const string &s, long long mod)
{
    unsigned long long hash = 0;
    for (auto &c : s)
    {
        hash = (hash * 31 + c) % mod;
    }
    return hash;
}
unsigned long long hashtwo(const string &s, long long mod)
{
    unsigned long long hash = 5381;
    for (auto &c : s)
    {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % mod;
}
long long hashthree(const string &s, long long mod)
{
    const long long p = 31;
    unsigned long long hash = 0;
    for (auto &c : s)
    {
        hash = (hash * p + (c - 'a' + 1)) % mod;
    }
    return hash;
}
class keyval
{
public:
    string key;
    string val;
    string nid;
    keyval() : key(""), val(""), nid("") {}
    keyval(string key, string val, string n) : key(key), val(val), nid(n) {}
};

class hashtable
{
public:
    int tsize;
    vector<keyval> boxes;

    int elements;
    int collisions;
    int probes;

    hashtable(int size) : tsize(size), elements(0), collisions(0), probes(0), boxes(size) {}

    int freeslot(string s)
    {
        int h = hash(s);
        int h2 = auxhash(s);
        int i = 0;
        while (i < tsize)
        {
            if (boxes[h].key.empty())
            {
                return h;
            }
            else
            {
                collisions++;
                h = (h + h2) % tsize;
                i++;
            }
        }
        return -1;
    }

    int hash(string s)
    {
        int h = hashtwo(s, mod) % tsize;
        return h;
    }

    int auxhash(string s)
    {
        int h = 1 + hashthree(s, mod) % (tsize-1);
        return h;
    }

    int searchslot(string s)
    {
        int h = hash(s);
        int h2 = auxhash(s);
        int i = 0;
        while (i < tsize)
        {
            probes++;
            if (boxes[h].key.empty())
            {
                return -1;
            }
            if (boxes[h].key == s)
            {
                return h;
            }
            else
            {
                h = (h + h2) % tsize;
                i++;
            }
        }
        return -1;
    }

    pair<string,string> search(string s)
    {
        int h = searchslot(s);
        if (h == -1)
        {
            string n="no";
            return make_pair(n,n);
        }
        string a=boxes[h].val;
        string b=boxes[h].nid;
        return make_pair(a,b);
    }

    void insert(const string &s, string& val,string& nid)
    {
        int h = freeslot(s);
        if(h == -1){
            return;
        }
        if (boxes[h].key.empty())
        {
            boxes[h] = keyval(s, val,nid);
            elements++;
        }
        else
        {
            boxes[h].val = val;
        }
    }

    bool erase(string s)
    {
        int h = searchslot(s);
        if (h == -1)
        {
            return false;
        }
        boxes[h].key.clear();
        elements--;
        return true;
    }

    void show()
    {
        for (int i = 0; i < tsize; ++i)
        {
            if (!boxes[i].key.empty())
            {
                cout << i << " -> "
                     << "(" << boxes[i].key << "," << boxes[i].val << ")" << endl;
            }
        }
    }

    ~hashtable() {}
};

string rando()
{
    string sm;
    for (int i = 0; i < 7; ++i)
    {
        sm.push_back('a' + rand() % 26);
    }
    return sm;
}

void useit(hashtable& ht){
    while(true){
        cout << "1. Enter Data" << endl;
        cout << "2. Search Index" << endl;
        // cout << "3. Erase" << endl;
        // cout << "4. Show" << endl;
         cout << "5. Exit" << endl;
        int choice;
        cin >> choice;
        if(choice == 1){
            cout<<"Enter name:";
            string s;
            cin>>s;
            cout<<"Enter Nid";
            string val;
            cin>>val;
            cout<<"Enter Phone";
            string nid;
            cin >>nid;
            ht.insert(s, val,nid);
        }
        else if(choice == 2){
            string s;
            cin >> s;
            pair<string,string>a=ht.search(s);
            string n="no";
            if(a.first==n){
                cout<<"No match found"<<endl;
            }
            else{
            cout <<"key:"<<s<<" nid:"<<a.first<<"phone:"<<a.second  << endl;
        }
        }
        else if(choice == 3){
            string s;
            cin >> s;
            if(ht.erase(s))
                cout << "Erased" << endl;
            else
                cout << "Not found" << endl;
        }
        else if(choice == 4){
            ht.show();
        }
        else if(choice == 5){
            break;
        }
    }
}

// void report(int N, int m)
// {
//     hashtable ht(N), ht1(N);
//     vector<string> words;
//     int roll = 1;
//     while (roll <= m)
//     {
//         string s = rando();
//         if (ht1.search(s) == -1)
//         {
//             ht.insert(s, roll);
//             ht1.insert(s, roll);
//             words.push_back(s);
//             roll++;
//         }
//     }

//     for (int i = 0; i < m * 0.1; i++)
//     {
//         ht.search(words[i]);
//     }

//     cout << "Size = " << N << endl;
//     cout << "Position = " << ht.elements << endl;
//     cout << "Collisions = " << ht.collisions << endl;
//     cout << "Probes = " << ht.probes << endl;
//     cout << "Avg Probes = " << ((double)ht.probes /( m * 0.1)) << endl;
//     cout << endl;
// }

int main()
{
    // vector<int> v = {5000, 10000, 20000};
    // for (int N : v)
    // {
    //     int size = findclosestprime(N);
    //     report(size, 10000);
    // }
    hashtable ht(100);
    useit(ht);
    return 0;
}
