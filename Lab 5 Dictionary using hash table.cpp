



#include <iostream>
#include <string>
using namespace std;

struct Node {
    string key;
    string val;
    Node* next;

    Node(string k, string v) {
        key = k;
        val = v;
        next = nullptr;
    }
};

class HashDict {
private:
    Node** table;
    int sz;

    int hashKey(string k) {
        long long res = 0;
        for (char c : k) {
            res = res * 31 + c;
        }
        return (int)(res % sz);
    }

public:
    HashDict(int s) {
        sz = s;
        table = new Node*[sz];
        for (int i = 0; i < sz; i++) {
            table[i] = nullptr;
        }
    }

    void insert(string k, string v) {
        int idx = hashKey(k);
        Node* temp = table[idx];

        while (temp != nullptr) {
            if (temp->key == k) {
                temp->val = v;
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(k, v);
        newNode->next = table[idx];
        table[idx] = newNode;
    }

    string search(string k) {
        int idx = hashKey(k);
        Node* temp = table[idx];

        while (temp != nullptr) {
            if (temp->key == k) {
                return temp->val;
            }
            temp = temp->next;
        }
        return "Not found";
    }

    void display() {
        for (int i = 0; i < sz; i++) {
            cout << i << ": ";
            Node* temp = table[i];
            while (temp != nullptr) {
                cout << "(" << temp->key << ": " << temp->val << ") ";
                temp = temp->next;
            }
            cout << endl;
        }
    }

    ~HashDict() {
        for (int i = 0; i < sz; i++) {
            Node* temp = table[i];
            while (temp != nullptr) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
        delete[] table;
    }
};

int main() {
    HashDict d(10);

    d.insert("name", "Mina");
    d.insert("age", "30");
    d.insert("abc", "Muhammad");
    d.insert("bac", "zyad");

    cout << d.search("name") << endl;
    cout << d.search("abc") << endl;

    d.insert("abc", "Mina");
    d.insert("age", "60");

    d.display();

    return 0;
}

