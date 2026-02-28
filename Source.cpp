#include <iostream>
#include <cassert>

using namespace std;

template <class Type>
struct nodeType
{
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class circularLinkedList
{
public:
    const circularLinkedList<Type>& operator=(const circularLinkedList<Type>& otherList)
    {
        if (this != &otherList)
        {
            copyList(otherList);
        }
        return *this;
    }

    void initializeList()
    {
        destroyList();
    }

    bool isEmptyList()
    {
        return (first == NULL);
    }

    void print() const
    {
        if (first == NULL)
        {
            cout << "List is empty.";
            return;
        }

        nodeType<Type>* current = first->link;
        while (current != first)
        {
            cout << current->info << " ";
            current = current->link;
        }
        cout << first->info << " ";
    }

    int length()
    {
        return count;
    }

    void destroyList()
    {
        nodeType<Type>* temp;
        nodeType<Type>* current = NULL;

        if (first != NULL)
        {
            current = first->link;
            first->link = NULL;
        }

        while (current != NULL)
        {
            temp = current;
            current = current->link;
            delete temp;
        }

        first = NULL;
        count = 0;
    }

    Type front()
    {
        assert(first != NULL);
        return first->link->info;
    }

    Type back()
    {
        assert(first != NULL);
        return first->info;
    }

    bool search(const Type& searchItem)
    {
        nodeType<Type>* current;
        bool found = false;

        if (first != NULL)
        {
            current = first->link;

            while (current != first && !found)
            {
                if (current->info == searchItem)
                    found = true;
                current = current->link;
            }
            if (first->info == searchItem)
                found = true;
        }
        return found;
    }

    void insertNode(const Type& newitem)
    {
        nodeType<Type>* newNode = new nodeType<Type>;
        newNode->info = newitem;
        newNode->link = NULL;

        if (first == NULL)
        {
            first = newNode;
            first->link = first;
            count++;
            return;
        }

        nodeType<Type>* current = first->link;
        nodeType<Type>* trailCurrent = first;

        while (current != first && current->info < newitem)
        {
            trailCurrent = current;
            current = current->link;
        }

        if (current == first->link && newitem <= current->info)
        {
            newNode->link = first->link;
            first->link = newNode;
        }
        else if (current == first && newitem > first->info)
        {
            newNode->link = first->link;
            first->link = newNode;
            first = newNode;
        }
        else
        {
            trailCurrent->link = newNode;
            newNode->link = current;
        }
        count++;
    }

    void deleteNode(const Type& deleteItem)
    {
        if (first == NULL)
        {
            cout << "Cannot delete from an empty list." << endl;
            return;
        }

        nodeType<Type>* current = first->link;
        nodeType<Type>* trailCurrent = first;
        bool found = false;

        while (current != first && !found)
        {
            if (current->info == deleteItem)
                found = true;
            else
            {
                trailCurrent = current;
                current = current->link;
            }
        }

        if (current->info == deleteItem)
            found = true;

        if (!found)
        {
            cout << "Item not found in list." << endl;
            return;
        }

        if (first->link == first && first->info == deleteItem)
        {
            delete first;
            first = NULL;
        }
        else
        {
            trailCurrent->link = current->link;
            if (current == first)
                first = trailCurrent;
            delete current;
        }
        count--;
    }

    void divideAt(circularLinkedList<Type>& secondList, const Type& item)
    {
        if (first == NULL)
        {
            cout << "Cannot divide an empty list." << endl;
            return;
        }

        if (!search(item))
        {
            cout << "Item " << item << " not found in list." << endl;
            return;
        }

        secondList.initializeList();

        nodeType<Type>* current = first->link;
        nodeType<Type>* trailCurrent = first;

        while (current->info != item)
        {
            trailCurrent = current;
            current = current->link;
        }

        if (current == first->link)
        {
            secondList.first = first;
            secondList.count = count;
            first = NULL;
            count = 0;
            return;
        }

        secondList.first = first;
        trailCurrent->link = first->link;
        secondList.first->link = current;
        first = trailCurrent;

        int count1 = 0;
        nodeType<Type>* temp = first->link;
        while (temp != first)
        {
            count1++;
            temp = temp->link;
        }
        count1++;

        secondList.count = count - count1;
        count = count1;
    }

    circularLinkedList()
    {
        first = NULL;
        count = 0;
    }

    circularLinkedList(const circularLinkedList<Type>& otherList)
    {
        first = NULL;
        copyList(otherList);
    }

    ~circularLinkedList()
    {
        destroyList();
    }

protected:
    int count;
    nodeType<Type>* first;

private:
    void copyList(const circularLinkedList<Type>& otherList)
    {
        if (otherList.first == NULL)
        {
            first = NULL;
            count = 0;
            return;
        }

        nodeType<Type>* newNode;
        nodeType<Type>* currentOther = otherList.first->link;

        first = new nodeType<Type>;
        first->info = otherList.first->info;
        first->link = first;
        count = otherList.count;

        nodeType<Type>* currentThis = first;

        while (currentOther != otherList.first)
        {
            newNode = new nodeType<Type>;
            newNode->info = currentOther->info;
            newNode->link = first;

            currentThis->link = newNode;
            currentThis = newNode;

            currentOther = currentOther->link;
        }
    }
};

int main()
{
    circularLinkedList<int> myList, otherList;

    // Insert elements in the specified order
    myList.insertNode(34);
    myList.insertNode(65);
    myList.insertNode(18);
    myList.insertNode(39);
    myList.insertNode(27);
    myList.insertNode(89);
    myList.insertNode(12);

    cout << "Original list: ";
    myList.print();
    cout << endl << "Length: " << myList.length() << endl;

    cout << "\nDividing at 18..." << endl;
    myList.divideAt(otherList, 18);

    cout << "First sublist (myList): ";
    myList.print();
    cout << endl << "Length: " << myList.length() << endl;

    cout << "Second sublist (otherList): ";
    otherList.print();
    cout << endl << "Length: " << otherList.length() << endl;

    // Additional test cases
    cout << "\nTesting search operation..." << endl;
    cout << "Is 39 in myList? " << (myList.search(39) ? "Yes" : "No") << endl;
    cout << "Is 18 in otherList? " << (otherList.search(18) ? "Yes" : "No") << endl;

    cout << "\nTesting delete operation..." << endl;
    cout << "Deleting 65 from myList" << endl;
    myList.deleteNode(65);
    cout << "myList after deletion: ";
    myList.print();
    cout << endl << "Length: " << myList.length() << endl;

    return 0;
}