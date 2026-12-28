
#include <iostream>
using namespace std;

const int SIZE = 11;

int table[SIZE];
int status[SIZE] = {0};

// 0 = Never used
// 1 = Occupied
// 2 = Deleted

int hashFunction(int key, int i)
{
    return (key % SIZE + i*i) % SIZE;
}

void insert(int key)
{
    int firstDeleted = -1;

    for(int i=0; i<SIZE; i++)
    {
        int index = hashFunction(key, i);

        if(status[index] == 1)
        {
            if(table[index] == key)
            {
                cout << key << " already exists\n";
                return;
            }
        }
        else if(status[index] == 2)
        {
            if(firstDeleted == -1)
                firstDeleted = index;
        }
        else
        {
            // Never used position
            if(firstDeleted != -1)
                index = firstDeleted;

            table[index] = key;
            status[index] = 1;

            cout << key << " inserted\n";
            return;
        }
    }

    // No never-used position found
    if(firstDeleted != -1)
    {
        table[firstDeleted] = key;
        status[firstDeleted] = 1;

        cout << key << " inserted\n";
    }
    else
    {
        cout << "Hash table full\n";
    }
}

void search(int key)
{
    for(int i=0; i<SIZE; i++)
    {
        int index = hashFunction(key, i);

        if(status[index] == 0)
        {
            cout << key << " not found\n";
            return;
        }

        if(status[index] == 1 && table[index] == key)
        {
            cout << key << " found at index "
                 << index << endl;
            return;
        }

        // Deleted: continue searching
    }

    cout << key << " not found\n";
}

void deleteKey(int key)
{
    for(int i=0; i<SIZE; i++)
    {
        int index = hashFunction(key, i);

        if(status[index] == 0)
        {
            cout << key << " not found\n";
            return;
        }

        if(status[index] == 1 && table[index] == key)
        {
            status[index] = 2;

            cout << key << " deleted\n";
            return;
        }
    }

    cout << key << " not found\n";
}

void display()
{
    for(int i=0; i<SIZE; i++)
    {
        cout << i << " : ";

        if(status[i] == 0)
            cout << "Never Used";
        else if(status[i] == 2)
            cout << "Deleted";
        else
            cout << table[i];

        cout << endl;
    }
}

int main()
{
    insert(22);
    insert(33);
    insert(44);
    insert(55);
    insert(66);
    insert(77);

    cout << "\nInitial Searches:\n";
    search(55);
    search(77);

    deleteKey(33);

    search(66);

    insert(88);
    insert(55);

    deleteKey(44);

    insert(99);

    cout << "\nFinal Hash Table:\n";
    display();

    return 0;
}
