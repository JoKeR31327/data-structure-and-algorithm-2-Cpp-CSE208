#include <bits/stdc++.h>
using namespace std;

const long long HASH_MOD = 1e9 + 7;
vector<string> words;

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
 long long hashtwo(const string &s, long long mod)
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
    keyval(const string &key, int value) : key(key), val(value) {}
};

class hashtable
{
public:
    int tsize;
    vector<list<keyval>> boxes;
    int elements;
    int collisions;
    int probes;
    double chain;
    double maxchain;
    const int custom1 = 2;
    const int custom2 = 1;
    int rehash_count;
    int deletion_count;

    hashtable(int size, double c)
    {
        tsize = size;
        elements = 0;
        maxchain = c;
        collisions = 0;
        probes = 0;
        rehash_count = 0;
        deletion_count = 0;
        boxes.resize(tsize);
    }

    bool insert(const string &key, int val)
    {
        if (searchkey(key) != nullptr)
        {
            return false;
        }
        int i = hash(key);
        if (!boxes[i].empty())
        {
            ++collisions;
        }
        keyval newkeyval(key, val);
        boxes[i].push_back(newkeyval);
        elements++;

        if (elements % 100 == 0)
        {
            check();
            if (chain > maxchain)
            {
                rehash();
            }
        }
        return true;
    }

    void rehash()
    {

        int preprobe = 0;
        int postprobe = 0;
        int numsearch = elements * 0.1;
        double preload=elements/(double)tsize;

        // for (int k = 0; k < numsearch; ++k) {
        //     string probekey= words[k];
        //     for(auto& item : boxes[hash(probekey)]) {
        //         if (item.key != probekey) {
        //             preprobe++;
        //         }
        //     }

        // }

        for (int k = 0; k < numsearch; ++k)
        {
            string probekey = words[k];
            list<keyval>::iterator it = boxes[hash(probekey)].begin();
            while (it != boxes[hash(probekey)].end())
            {
                if (it->key == probekey)
                {
                    break;
                }
                if (it->key != probekey)
                {
                    preprobe++;
                }
                it++;
            }
        }

        int oldsize = tsize;
        tsize = findclosestprime(2 * tsize);
        vector<list<keyval>> oldboxes = boxes;
        boxes.resize(tsize);
        rehash_count++;

        for (int i = 0; i < oldsize; ++i)
        {
            if (oldboxes[i].empty())
            {
                continue;
            }
            for (auto &item : oldboxes[i])
            {   
                int index = hash(item.key);
                boxes[index].push_back(item);
            }
        }

        for (int k = 0; k < numsearch; ++k)
        {
            string probekey = words[k];
            list<keyval>::iterator it = boxes[hash(probekey)].begin();
            while (it != boxes[hash(probekey)].end())
            {
                if (it->key == probekey)
                {
                    break;
                }
                if (it->key != probekey)
                {
                    postprobe++;
                }
                it++;
            }
        }
         double postload=elements/(double)tsize;

        
        double avgpreprobe = preprobe / (double)numsearch;
        double avgpostprobe = postprobe / (double)numsearch;
        cout << "Average Probe Count Before Rehash: " << avgpreprobe << endl;
        cout << "Average Probe Count After Rehash: " << avgpostprobe << endl;
        cout << "Load Factor Before Rehash: " << preload << endl;
        cout << "Load Factor After Rehash: " << postload << endl;
        
    }

    void check()
    {
        for (const auto &box : boxes)
        {
            double maxsize = box.size();
            chain = max(chain, maxsize);
        }
    }

    keyval *searchkey(const string &key)
    {
        // int i = hash(key);
        list<keyval>::iterator it = boxes[hash(key)].begin();
        while (it != boxes[hash(key)].end())
        {
            if (it->key == key)
            {
                return &(*it);
                break;
            }
            if (it->key != key)
            {
                probes++;
            }
            it++;
        }
        return nullptr;
    }

    keyval *deletekey(const string &key)
    {
        int i = hash(key);
        auto it = boxes[i].begin();
        while (it != boxes[i].end())
        {
            if (it->key == key)
            {
                keyval *deleted = &(*it);
                it = boxes[i].erase(it);
                elements--;
                return deleted;
            }
            else
            {
                ++it;
            }
        }
        return nullptr;
    }

    bool remove(const string &key)
    {
        keyval *deleted = deletekey(key);
        // cout<<"kori"<<endl;
        if (deleted != nullptr)
        {
            deletion_count++;
            if (deletion_count % 100 == 0)
            {
                if (chain < 0.8 * maxchain && tsize / 2 >= elements)
                {
                    // cout<<"kori del"<<endl;
                    rehash();
                    check();
                }
            }
            return true;
        }

        return false;
    }

    int hash(const string &key)
    {
        return hashtwo(key, HASH_MOD) % tsize;
    }

    int search(const string &key)
    {
        // int index = hash(key);
        // string probekey= words[k];
        list<keyval>::iterator it = boxes[hash(key)].begin();
        while (it != boxes[hash(key)].end())
        {
            if (it->key == key)
            {
                return it->val;
                break;
            }
            if (it->key != key)
            {
                probes++;
            }
            it++;
        }
        return -1;
    }

    void show()
    {
        for (int i = 0; i < tsize; ++i)
        {
            cout << i << ": ";
            for (auto &item : boxes[i])
            {
                cout << "(" << item.key << "," << item.val << ") ";
            }
            cout << endl;
        }
    }

    ~hashtable()
    {
        for (int i = 0; i < tsize; ++i)
        {
            boxes[i].clear();
        }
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

void report(int N, int m, double c)
{
    hashtable ht(N, c), ht1(N, c);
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
    cout << "Entry = " << ht.elements << endl;
    cout << "Collisions = " << ht.collisions << endl;
    cout << "Avg Probes = " << static_cast<double>(ht.probes) / (m * 0.1) << endl;
    cout << endl;
    if (0)
    {
        for (int i = 0; i < m * 0.9; i++)
        {
            ht.remove(words[i]);
        }
    }
}
void useit(hashtable &ht)
{   
        cout << "1. Insert" << endl;
        cout << "2. Search" << endl;
        cout << "3. Erase" << endl;
        cout << "4. Show" << endl;
        cout << "5. Exit" << endl;
    int choice;
    while (1)
    {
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
            if (ht.remove(s))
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

int main()
{
    cout<<"Enter the value of c"<<endl;
    double c;
    cin >> c;
    vector<int> v = {5000, 10000, 20000};
    for (int N : v)
    {
        int size = findclosestprime(N);
        report(size, 10000, c);
    }
    hashtable ht(100, c);
   // useit(ht);
    return 0;
}
