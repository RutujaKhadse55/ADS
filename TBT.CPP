#include<iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
    bool lthread;
    bool rthread;
};

// Insert
void insert(Node *&root, int data)
{
    Node *newnode = new Node;
    newnode->data = data;
    newnode->left = newnode->right = NULL;
    newnode->lthread = newnode->rthread = true;

    if(root == NULL)
    {
        root = newnode;
        return;
    }

    Node *temp = root;
    Node *parent = NULL;

    while(temp != NULL)
    {
        parent = temp;

        if(data < temp->data)
        {
            if(temp->lthread == false)
                temp = temp->left;
            else
                break;
        }
        else if(data > temp->data)
        {
            if(temp->rthread == false)
                temp = temp->right;
            else
                break;
        }
        else
        {
            cout << "Duplicate not allowed\n";
            return;
        }
    }

    if(data < parent->data)
    {
        newnode->left = parent->left;
        newnode->right = parent;
        parent->lthread = false;
        parent->left = newnode;
    }
    else
    {
        newnode->right = parent->right;
        newnode->left = parent;
        parent->rthread = false;
        parent->right = newnode;
    }
}

// Inorder Traversal (No recursion)
void inorder(Node *root)
{
    if(root == NULL)
        return;

    Node *temp = root;

    while(temp->lthread == false)
        temp = temp->left;

    while(temp != NULL)
    {
        cout << temp->data << " ";

        if(temp->rthread == true)
            temp = temp->right;
        else
        {
            temp = temp->right;
            while(temp != NULL && temp->lthread == false)
                temp = temp->left;
        }
    }
}

// Search
void searchNode(Node *root, int data)
{
    Node *temp = root;

    while(temp != NULL)
    {
        if(data == temp->data)
        {
            cout << "Data found\n";
            return;
        }

        if(data < temp->data)
        {
            if(temp->lthread == false)
                temp = temp->left;
            else
                break;
        }
        else
        {
            if(temp->rthread == false)
                temp = temp->right;
            else
                break;
        }
    }

    cout << "Data not found\n";
}

// MAIN
int main()
{
    Node *root = NULL;
    int ch, data;

    do {
        cout << "\n1.Insert\n2.Inorder Traversal\n3.Search\n0.Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                cout << "Enter data to insert: ";
                cin >> data;
                insert(root, data);
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << endl;
                break;

            case 3:
                cout << "Enter data to search: ";
                cin >> data;
                searchNode(root, data);
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while(ch != 0);

    return 0;
}