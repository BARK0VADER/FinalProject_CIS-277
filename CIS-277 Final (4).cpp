//Alexandra Gutierrez
//CIS-277 Final Part 1
//Professor Aljamal
//2 May 2025


#include <iostream>
#include <string>

using namespace std;

struct Node
{
    string studName;
    int studID;
    double studGPA;
    Node *next;
};

Node *start = NULL;
bool emptyList = true;

void createList()
{
    if (start == NULL)
    {
        start = new Node;
        start->next = NULL;
        emptyList = true;
        cout << "List has been created." << endl;
    }
    else
    {
        cout << "List has already been created." << endl;
    }
}

void addNode()
{
    if ((start == NULL) && (emptyList == true))
    {
        cout << "List was not created. Please create the list first." << endl;
    }
    else
    {
        Node *temp = new Node;

        cout << "Enter student name: ";
        cin >> temp->studName;
        cout << "Enter the student's ID: ";
        cin >> temp->studID;
        
        ///checks if a duplicate ID is found
        Node *temp2 = start;
        while (temp2 != NULL)
        {
            if (temp2->studID == temp->studID)
            {
                cout << "Duplicate record exists. Please choose a different ID or modify an existing ID." << endl;
                return;
            }
            temp2 = temp2->next;
        }
        cout << "Enter the student's GPA: ";
        cin >> temp->studGPA;

        temp->next = NULL;

        if (emptyList == true)
        {
            start = temp;
            cout << "First node added." << endl;
            emptyList = false;
        }
        else
        {
            Node *temp2 = start;
            Node *prevNode = NULL;
            //iterates through list until the inputted ID is > current node
            while (temp2 != NULL && temp2->studID < temp->studID)
            {
                prevNode = temp2;
                temp2 = temp2->next;
            }
            //inserts before the first node
            if (prevNode == NULL)
            {
                temp->next = start;
                start = temp;
            }
            else
            {
                prevNode->next = temp;
                temp->next = temp2;
            }
            cout << "/nNOTICE: New node successfully added." << endl;
        }
    }
}

void deleteNode()
{
    if (start == NULL || emptyList == true)
    {
        cout << "There are no nodes to delete." << endl;
    }
    else
    {
        int inputID = 0;
        
        cout << "Enter the student ID of the record to delete: ";
        cin >> inputID;

        //goes through list until ID matches
        Node *temp = start;
        //deletes node that isnt in the list
        Node *prevNode = NULL;
        bool match = false;
        int currentID = 0;
        while (temp != NULL && temp->studID != inputID)
        {
            currentID = temp->studID;
            prevNode = temp;
            temp = temp->next;
            if (currentID == inputID)
            {
                match = true;
                break;
            }
            else
            {
                match = false;
                cout << "Record was not found." << endl;
                return;
            }
        }
        
        //deletes first node
        if (prevNode == NULL)
        {
            prevNode = temp->next;
            start = prevNode;
            delete temp;
        }
        else if (temp->next == NULL)
        {
            prevNode->next = NULL;
            delete temp;
        }
        else
        {
            prevNode->next = temp->next;
            delete temp;
        }
    }
}

void searchNode()
{
    if (start == NULL || emptyList == true)
    {
        cout << "There are no nodes to search." << endl;
    }
    else
    {
        int inputID = 0;

        cout << "Enter the student ID of the record to display: ";
        cin >> inputID;

        Node *temp = start;
        bool match = false;
        while (temp != NULL)
        {
            if (temp->studID == inputID)
            {
                cout << "Name: " << temp->studName << " || " << "ID: " << temp->studID << " || " << "GPA: " << temp->studGPA << " " << endl;
                match = true;
                break;
            }
            temp = temp->next;
        }
        if (match == false)
        {
            cout << "Record was not found." << endl;
        }
    }
}

void modifyNode()
{
    if (start == NULL || emptyList == true)
    {
        cout << "There are no nodes to modify." << endl;
    }
    else
    {
        int inputID = 0;

        cout << "Enter the student ID of the record to modify: ";
        cin >> inputID;

        Node *temp = start;
        bool match = false;
        while (temp != NULL)
        {
            if (temp->studID == inputID)
            {
                string ogName = temp->studName;
                double ogGPA = temp->studGPA;

                cout << "Enter the new name: ";
                cin >> temp->studName;
                cout << "Enter the new GPA: ";
                cin >> temp->studGPA;

                cout << "Original Information: ";
                cout << "Name: " << ogName << " || " << "ID: " << temp->studID << " || " << "GPA: " << ogGPA << " || " << endl;

                cout << "New Information to be added: ";
                cout << "Name: " << temp->studName << " || " << "ID: " << temp->studID << " || " << "GPA: " << temp->studGPA << " || " << endl;

                match = true;
                break;
            }
            temp = temp->next;
        }
        if (match == false)
        {
            cout << "Record was not found." << endl;
        }
    }
}

void displayList()
{
    Node *temp = start;

    do
    {
        if (temp == NULL)
        { 
            cout << "List is empty." << endl;
        }
        else
        {
            cout << "Name: " << temp->studName << " || " << "ID: " << temp->studID << " || " << "GPA: " << temp->studGPA << endl;
            temp = temp->next;
        }
    } while (temp != NULL);
}

void purgeList()
{
    Node *temp = start;
    Node *prevNode = NULL;

    if (start == NULL || emptyList == true)
    { 
        cout << "There are no nodes to delete." << endl;
        return;
    }

    while (temp != NULL)
    {
        prevNode = temp;
        temp = temp->next;
        delete prevNode;
    }

    start = NULL;
    cout << "List is empty. All nodes have been purged!" << endl;
}

int main()
{
    int userChoice = 0;

    do 
    {
        cout <<"Menu:"
        << '\n' << "1. Create list"
        << '\n' << "2. Add a node"
        << '\n' << "3. Delete a node"
        << '\n' << "4. Search for a node"
        << '\n' << "5. Modify a node"
        << '\n' << "6. Display list"
        << '\n' << "7. Purge the list"
        << '\n' << "8. Exit"
        << '\n' << " "
        << '\n' << "Enter your choice: ";
        cin >> userChoice;

        switch (userChoice) 
        {
            case 1:
                createList();
                break;
            case 2:
                addNode();
                break;
            case 3:
                deleteNode();
                break;
            case 4:
                searchNode();
                break;
            case 5:
                modifyNode();
                break;
            case 6:
                displayList();
                break;
            case 7:
                purgeList();
                break;
            case 8:
                exit(0);
                break;
            default:
                cout << "Please select one of the options available. " << endl;
                break;
        }
    } while (userChoice != 0);
    return 0;
}