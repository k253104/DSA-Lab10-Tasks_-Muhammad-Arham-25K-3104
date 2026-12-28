
#include <iostream>
using namespace std;

const int SIZE = 13;

int table[SIZE];
int status[SIZE] = {0};

int h1(int key)
{
    return key % SIZE;
}

int h2(int key)
{
    return 7 - (key % 7);
}

int hashFunction(int key, int i)
{
    return (h1(key) + i*h2(key)) % SIZE;
}

int collisions = 0;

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

            collisions++;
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

    // Reuse deleted position if available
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

    cout << "Total collisions: " << collisions << endl;
}

int main()
{
    insert(18);
    insert(31);
    insert(44);
    insert(57);
    insert(70);
    insert(83);
    insert(96);
    insert(109);

    cout << "\nInitial Searches:\n";
    search(83);
    search(120);

    deleteKey(44);

    insert(135);

    search(135);
    search(44);

    insert(148);

    insert(83);

    deleteKey(57);

    cout << "\nFinal Hash Table:\n";
    display();

    return 0;
}
