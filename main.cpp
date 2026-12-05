#include <iostream>
#include <string>
using namespace std;


//Hash table (chaining)
class Node {
public:
    string key, value;
    Node* next;
    Node(string k, string v) : key(k), value(v), next(NULL) {}
};

class HashTable {
private:
    int size;
    Node** table;
public:
    HashTable(int size)
    {
        this->size = size;
        table = new Node*[size];
        for (int i = 0; i < size; i++)
        {
           table[i] = NULL;
        }

    }
    // Key(data)====>HashFunction ====> index
    int hashFunction(string key) {
        unsigned long int h = 0;
        for (char c : key)
        {
             h = h * 31 + c;
        }

        return h % size;
    }
    void insert(string key,string value ){
        //1- Calculate Index
            int index= hashFunction(key);
        // check if already exists key to update value(override)
            Node * current = table[index];
            while(current != NULL)
            {
                if (current->key == key)
                {
                    current->value = value;
                    return;
                }
                current =current ->next;
            }
        // 2- Create New Node
            Node *newNode=new Node(key, value);
        // 3- next of Me --> Point of Prev
            newNode->next = table[index];
        // 4- Pointer[index] (Head) point of me
            table[index]= newNode;
    }

    string search(string key ){
        //1- Calculate Index
            int index= hashFunction(key);
        Node * current = table[index];
        while(current!=NULL){
            if (current->key == key){
                return current->value;
            }
            current=current->next;
        }
        return "key Not Found";
    }

    void display()
    {
        for (int i = 0; i < size; i++)
        {
            Node* current = table[i];
            cout << "index " << i << " : ";
            while (current != NULL)
            {
                cout << current->key << "(" << current->value << ") --> ";
                current = current->next;
            }
            cout << endl;
        }
    }

    ~ HashTable(){
        //Wait :)
         for(int i=0; i<size; i++){
            Node * current = table[i];
            while(current!=NULL){
                Node * temp = current;
                current=current->next;
                delete temp;
            }
            cout <<endl;
          }
        delete [] table;
    }

};
int main()
{
    HashTable a(10);
    cout << a.hashFunction("ABCD") <<endl;
    cout << a.hashFunction("DCBA") <<endl;
    cout << a.hashFunction("BADC") <<endl;
    cout << a.hashFunction("AAAA") <<endl;
    a.insert("name", "Habiba");
    a.insert("ABCD", "Sabry");
    a.insert("DCBA", "Mabrouk");
    a.insert("age", "25");
    cout << a.search("name")<<endl;
    cout << a.search("ABCD")<<endl;
    cout << a.search("DCBA")<<endl;
    cout << a.search("age")<<endl;
    a.insert("ABCD", "Mohamed");
    a.insert("age", "35");
    cout << a.search("name")<<endl;
    cout << a.search("ABCD")<<endl;
    cout << a.search("DCBA")<<endl;
    cout << a.search("age")<<endl;

    cout << "Hello world!" << endl;
    a.display();
    return 0;
}
