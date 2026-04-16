#include <iostream>
#include <cstdlib>

using namespace std;

#define FALSE 0
#define TRUE 1

struct AVLNode
{
    int data;
    int balfact;
    struct AVLNode *left;
    struct AVLNode *right;
};

struct AVLNode *buildtree(struct AVLNode *, int, int *);
void display(struct AVLNode *);
int search(struct AVLNode *, int);

int main()
{
    struct AVLNode *avl = NULL;
    int h, val, ch;

    while (1)
    {
        cout << "\n1:Insert\n2:Search\n3:Display\n4:Exit\n";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "\nEnter data: ";
            cin >> val;
            avl = buildtree(avl, val, &h);
            break;

        case 2:
            cout << "\nEnter value to search: ";
            cin >> val;
            if (search(avl, val))
                cout << "Element found\n";
            else
                cout << "Element NOT found\n";
            break;

        case 3:
            cout << "\nAVL Tree (Inorder): ";
            display(avl);
            break;

        case 4:
            exit(0);
        }
    }
}


struct AVLNode *buildtree(struct AVLNode *root, int data, int *h)
{
    struct AVLNode *node1, *node2;

    if (!root)
    {
        root = (struct AVLNode *)malloc(sizeof(struct AVLNode));
        root->data = data;
        root->left = NULL;
        root->right = NULL;
        root->balfact = 0;
        *h = TRUE;
        return root;
    }

    if (data < root->data)
    {
        root->left = buildtree(root->left, data, h);

        if (*h)
        {
            switch (root->balfact)
            {
            case 1:
                node1 = root->left;
                if (node1->balfact == 1)
                {
                    cout << "\nRight Rotation (LL) at " << root->data;
                    root->left = node1->right;
                    node1->right = root;
                    root->balfact = 0;
                    root = node1;
                }
                else
                {
                    cout << "\nLR Rotation at " << root->data;
                    node2 = node1->right;
                    node1->right = node2->left;
                    node2->left = node1;
                    root->left = node2->right;
                    node2->right = root;

                    if (node2->balfact == 1)
                        root->balfact = -1;
                    else
                        root->balfact = 0;

                    if (node2->balfact == -1)
                        node1->balfact = 1;
                    else
                        node1->balfact = 0;

                    root = node2;
                }
                root->balfact = 0;
                *h = FALSE;
                break;

            case 0:
                root->balfact = 1;
                break;

            case -1:
                root->balfact = 0;
                *h = FALSE;
            }
        }
    }

    if (data > root->data)
    {
        root->right = buildtree(root->right, data, h);

        if (*h)
        {
            switch (root->balfact)
            {
            case 1:
                root->balfact = 0;
                *h = FALSE;
                break;

            case 0:
                root->balfact = -1;
                break;

            case -1:
                node1 = root->right;
                if (node1->balfact == -1)
                {
                    cout << "\nLeft Rotation (RR) at " << root->data;
                    root->right = node1->left;
                    node1->left = root;
                    root->balfact = 0;
                    root = node1;
                }
                else
                {
                    cout << "\nRL Rotation at " << root->data;
                    node2 = node1->left;
                    node1->left = node2->right;
                    node2->right = node1;
                    root->right = node2->left;
                    node2->left = root;

                    if (node2->balfact == -1)
                        root->balfact = 1;
                    else
                        root->balfact = 0;

                    if (node2->balfact == 1)
                        node1->balfact = -1;
                    else
                        node1->balfact = 0;

                    root = node2;
                }
                root->balfact = 0;
                *h = FALSE;
            }
        }
    }
    return root;
}


int search(struct AVLNode *root, int key)
{
    if (root == NULL)
        return 0;

    if (key == root->data)
        return 1;
    else if (key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

void display(struct AVLNode *root)
{
    if (root != NULL)
    {
        display(root->left);
        cout << root->data << " ";
        display(root->right);
    }
}