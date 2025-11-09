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

long long hashTwo(const string &s, long long mod)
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
    int val;
    keyval() : key(""), val(0) {}
    keyval(string k, int v) : key(k), val(v) {}
};

class hashtable
{
public:
    int tsize;
    vector<keyval> boxes;
    int elements;
    int collisions;
    int probes;
    const int custom1 = 7;
    const int custom2 = 31;

    hashtable(int size)
    {
        tsize = size;
        elements = 0;
        collisions = 0;
        probes = 0;
        boxes.resize(tsize);
    }

    int freeslot(string s)
    {
        int h2 = auxhash(s);
        int i = 0;
        while (i < tsize)
        {
            int h = hash(s, i);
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

    int hash(string s, int i)
    {
        int h = hashTwo(s, mod) % tsize;
        h = (h + custom1 * i * auxhash(s)) % tsize;
        h = (h + custom2 * i * i) % tsize;
        return h;
    }

    int auxhash(string s)
    {
        int h = 1 + hashthree(s, mod) % (tsize - 1);
        return h;
    }

    int findkeyslot(string s)
    {
        int h2 = auxhash(s);
        int i = 0;
        while (i < tsize)
        {
            int h = hash(s, i);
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

    int search(string s)
    {
        int h = findkeyslot(s);
        if (h == -1)
        {
            return -1;
        }
        return boxes[h].val;
    }

    void insert(const string &s, int val)
    {
        int h = freeslot(s);
        if(h == -1){
            return;
        }
        if (boxes[h].key.empty())
        {
            boxes[h] = keyval(s, val);
            elements++;
        }
        else
        {
            boxes[h].val = val;
        }
    }

    bool erase(string s)
    {
        int h = findkeyslot(s);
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

    ~hashtable()
    {
    }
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
void useit(hashtable &ht)
{
    while (true)
    {
        cout << "1. Insert" << endl;
        cout << "2. Search" << endl;
        cout << "3. Erase" << endl;
        cout << "4. Show" << endl;
        cout << "5. Exit" << endl;
        int choice;
        cin >> choice;
        if (choice == 1)
        {
            string s;
            int val;
            cin >> s >> val;
            ht.insert(s, val);
        }
        else if (choice == 2)
        {
            string s;
            cin >> s;
            cout << "key:" << s << " value:" << ht.search(s) << endl;
        }
        else if (choice == 3)
        {
            string s;
            cin >> s;
            if (ht.erase(s))
                cout << "Erased" << endl;
            else
                cout << "Not found" << endl;
        }
        else if (choice == 4)
        {
            ht.show();
        }
        else if (choice == 5)
        {
            break;
        }
    }
}

void report(int N, int m)
{
    hashtable ht(N), ht1(N);
    vector<string> words;
    int roll = 1;
    while (roll <= m)
    {
        string s = rando();
        if (ht1.search(s) == -1)
        {
            ht.insert(s, roll);
            ht1.insert(s, roll);
            words.push_back(s);
            roll++;
        }
    }

    for (int i = 0; i < m * 0.1; i++)
    {
        ht.search(words[i]);
    }

    cout << "Size = " << N << endl;
    cout << "Position = " << ht.elements << endl;
    cout << "Collisions = " << ht.collisions << endl;
    cout << "Probes = " << ht.probes << endl;
    cout << "Avg Probes = " << ((double)ht.probes / (m * 0.1)) << endl;
    cout << endl;
    // useit(ht);
}

int main()
{
    vector<int> v = {5000, 10000, 20000};
    for (int N : v)
    {
        int size = findclosestprime(N);
        report(size, 10000);
    }
    hashtable ht(100);
    // useit(ht);
    return 0;
}
