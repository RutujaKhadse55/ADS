#include<iostream>
using namespace std;

struct Book
{
    string title, author;
    int price;
    Book *left, *right;
};

// Create node
Book* create(string t, string a, int p)
{
    Book* temp = new Book();
    temp->title = t;
    temp->author = a;
    temp->price = p;
    temp->left = temp->right = NULL;
    return temp;
}

// Insert
Book* insert(Book* root, string t, string a, int p)
{
    if(root == NULL)
        return create(t,a,p);

    if(t < root->title)
        root->left = insert(root->left, t, a, p);
    else
        root->right = insert(root->right, t, a, p);

    return root;
}

// Search by title
Book* search(Book* root, string t)
{
    if(root == NULL || root->title == t)
        return root;

    if(t < root->title)
        return search(root->left, t);
    else
        return search(root->right, t);
}

// Search by author (full traversal)
void searchAuthor(Book* root, string a)
{
    if(root != NULL)
    {
        searchAuthor(root->left, a);

        if(root->author == a)
            cout << "\n" << root->title << " " << root->author << " " << root->price;

        searchAuthor(root->right, a);
    }
}

// Delete (YOUR NOTES LOGIC SIMPLIFIED)
Book* deleteBook(Book* root, string key)
{
    if(root == NULL) return root;

    if(key < root->title)
        root->left = deleteBook(root->left, key);

    else if(key > root->title)
        root->right = deleteBook(root->right, key);

    else
    {
        // Case 1: No child
        if(root->left == NULL && root->right == NULL)
            return NULL;

        // Case 2: One child
        else if(root->left == NULL)
            return root->right;

        else if(root->right == NULL)
            return root->left;

        // Case 3: Two children
        else
        {
            Book* child = root->right;

            while(child->left != NULL)
                child = child->left;

            root->title = child->title;
            root->author = child->author;
            root->price = child->price;

            root->right = deleteBook(root->right, child->title);
        }
    }
    return root;
}

// Update
void update(Book* root, string t)
{
    Book* b = search(root, t);

    if(b == NULL)
    {
        cout << "Book not found\n";
        return;
    }

    cout << "Enter new author: ";
    cin >> b->author;

    cout << "Enter new price: ";
    cin >> b->price;

    cout << "Updated\n";
}

// Display
void display(Book* root)
{
    if(root != NULL)
    {
        display(root->left);
        cout << "\n" << root->title << " | " << root->author << " | " << root->price;
        display(root->right);
    }
}

// MAIN
int main()
{
    Book* root = NULL;
    int ch, price;
    string title, author;

    while(1)
    {
        cout << "\n1.Add\n2.Search Title\n3.Search Author\n4.Delete\n5.Update\n6.Display\n7.Exit\n";
        cin >> ch;

        switch(ch)
        {
            case 1:
                cout << "Enter title author price: ";
                cin >> title >> author >> price;
                root = insert(root, title, author, price);
                break;

            case 2:
                cout << "Enter title: ";
                cin >> title;
                if(search(root, title))
                    cout << "Found\n";
                else
                    cout << "Not Found\n";
                break;

            case 3:
                cout << "Enter author: ";
                cin >> author;
                searchAuthor(root, author);
                break;

            case 4:
                cout << "Enter title to delete: ";
                cin >> title;
                root = deleteBook(root, title);
                break;

            case 5:
                cout << "Enter title to update: ";
                cin >> title;
                update(root, title);
                break;

            case 6:
                cout << "\nBook List:\n";
                display(root);
                break;

            case 7:
                return 0;
        }
    }
}