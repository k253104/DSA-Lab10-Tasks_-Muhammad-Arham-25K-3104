
#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node
{
    int appNo;
    string name;
    Node* next;

    Node(int a, string n)
    {
        appNo = a;
        name = n;
        next = NULL;
    }
};

Node* table[SIZE] = {NULL};

// Insert at end of chain
void insert(int appNo, string name)
{
    int index = appNo % SIZE;

    Node* temp = table[index];

    // Check duplicate
    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            cout << "Duplicate application number!\n";
            return;
        }

        temp = temp->next;
    }

    Node* newNode = new Node(appNo, name);

    // Empty index
    if(table[index] == NULL)
    {
        table[index] = newNode;
    }
    else
    {
        temp = table[index];

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }
}

void search(int appNo)
{
    int index = appNo % SIZE;

    Node* temp = table[index];

    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            cout << "Found: "
                 << temp->appNo << " "
                 << temp->name << endl;
            return;
        }

        temp = temp->next;
    }

    cout << appNo << " not found\n";
}

void deleteNode(int appNo)
{
    int index = appNo % SIZE;

    Node* temp = table[index];
    Node* prev = NULL;

    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            // First node
            if(prev == NULL)
                table[index] = temp->next;
            else
                prev->next = temp->next;

            delete temp;

            cout << appNo << " deleted\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << appNo << " not found for deletion\n";
}

void display()
{
    for(int i=0; i<SIZE; i++)
    {
        cout << i << " : ";

        Node* temp = table[i];

        while(temp != NULL)
        {
            cout << "[" << temp->appNo
                 << "," << temp->name << "] -> ";

            temp = temp->next;
        }

        cout << "NULL\n";
    }
}

int main()
{
    insert(27, "Ali");
    insert(37, "Sara");
    insert(17, "Ahmed");
    insert(42, "Hina");
    insert(52, "Zain");
    insert(62, "Ayesha");
    insert(34, "Usman");
    insert(44, "Fatima");
    insert(54, "Hamza");
    insert(24, "Maryam");

    cout << "\nInitial Searches:\n";
    search(62);
    search(72);

    deleteNode(27);
    deleteNode(54);

    insert(47, "Daniyal");

    cout << "\nFinal Searches:\n";
    search(37);
    search(54);
    search(47);

    cout << "\nFinal Hash Table:\n";
    display();

    return 0;
}
