#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Contact structure (BST Node)
typedef struct Contact {
    char name[50];
    long phone;
    struct Contact* left;
    struct Contact* right;
} Contact;

// Function to create a new contact node
Contact* createContact(char name[], long phone) {
    Contact* newContact = (Contact*)malloc(sizeof(Contact));
    strcpy(newContact->name, name);
    newContact->phone = phone;
    newContact->left = newContact->right = NULL;
    return newContact;
}

// Insert a contact into BST
Contact* insertContact(Contact* root, char name[], long phone) {
    if (root == NULL) return createContact(name, phone);

    if (strcmp(name, root->name) < 0)
        root->left = insertContact(root->left, name, phone);
    else if (strcmp(name, root->name) > 0)
        root->right = insertContact(root->right, name, phone);
    else
        printf("Contact with this name already exists!\n");

    return root;
}

// Find the minimum node (for delete operation)
Contact* findMin(Contact* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

// Delete a contact by name
Contact* deleteContact(Contact* root, char name[]) {
    if (root == NULL) return root;

    if (strcmp(name, root->name) < 0)
        root->left = deleteContact(root->left, name);
    else if (strcmp(name, root->name) > 0)
        root->right = deleteContact(root->right, name);
    else {
        // Node found
        if (root->left == NULL) {
            Contact* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Contact* temp = root->left;
            free(root);
            return temp;
        }
        // Node with two children
        Contact* temp = findMin(root->right);
        strcpy(root->name, temp->name);
        root->phone = temp->phone;
        root->right = deleteContact(root->right, temp->name);
    }
    return root;
}

// Search for a contact by exact name
Contact* searchExact(Contact* root, char name[]) {
    if (root == NULL) return NULL;

    if (strcmp(name, root->name) == 0)
        return root;
    else if (strcmp(name, root->name) < 0)
        return searchExact(root->left, name);
    else
        return searchExact(root->right, name);
}

// Search contacts by prefix
void searchPrefix(Contact* root, char prefix[]) {
    if (root == NULL) return;

    if (strncmp(root->name, prefix, strlen(prefix)) == 0)
        printf("%s - %ld\n", root->name, root->phone);

    searchPrefix(root->left, prefix);
    searchPrefix(root->right, prefix);
}

// Inorder Traversal (Alphabetical order)
void displayInorder(Contact* root) {
    if (!root) return;
    displayInorder(root->left);
    printf("%s - %ld\n", root->name, root->phone);
    displayInorder(root->right);
}

// Preorder Traversal
void displayPreorder(Contact* root) {
    if (!root) return;
    printf("%s - %ld\n", root->name, root->phone);
    displayPreorder(root->left);
    displayPreorder(root->right);
}

// Postorder Traversal
void displayPostorder(Contact* root) {
    if (!root) return;
    displayPostorder(root->left);
    displayPostorder(root->right);
    printf("%s - %ld\n", root->name, root->phone);
}

// Display BST as a sideways tree (for visualization)
void printTree(Contact* root, int space) {
    if (root == NULL)
        return;

    space += 10;

    // Print right child first
    printTree(root->right, space);

    // Print current node with indentation
    printf("\n");
    for (int i = 10; i < space; i++)
        printf(" ");
    printf("%s (%ld)\n", root->name, root->phone);

    // Print left child
    printTree(root->left, space);
}

// Main function
int main() {
    Contact* root = NULL;
    int choice;
    char name[50], prefix[50];
    long phone;

    do {
        printf("\n====== PHONE CONTACT MANAGEMENT USING BST ======\n");
        printf("1. Insert Contacts\n");
        printf("2. Delete Contact\n");
        printf("3. Search Contact (Exact Name)\n");
        printf("4. Search Contact (Prefix)\n");
        printf("5. Display Contacts (Inorder, Preorder, Postorder)\n");
        printf("6. Display Visual Tree Structure\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                int n;
                printf("How many contacts do you want to add? ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("\nEnter Name %d: ", i + 1);
                    scanf("%s", name);
                    printf("Enter Phone Number: ");
                    scanf("%ld", &phone);
                    root = insertContact(root, name, phone);
                }
                break;
            }

            case 2:
                printf("Enter Name to Delete: ");
                scanf("%s", name);
                root = deleteContact(root, name);
                break;

            case 3: {
                printf("Enter Name to Search: ");
                scanf("%s", name);
                Contact* res = searchExact(root, name);
                if (res)
                    printf("Found: %s - %ld\n", res->name, res->phone);
                else
                    printf("Contact not found.\n");
                break;
            }

            case 4:
                printf("Enter Prefix to Search: ");
                scanf("%s", prefix);
                printf("Matching Contacts:\n");
                searchPrefix(root, prefix);
                break;

            case 5:
                printf("\nInorder (Alphabetical - Preferred for Phonebooks):\n");
                displayInorder(root);
                printf("\nPreorder Traversal:\n");
                displayPreorder(root);
                printf("\nPostorder Traversal:\n");
                displayPostorder(root);
                break;

            case 6:
                printf("\n📊 Visual Tree Structure:\n");
                printTree(root, 0);
                printf("\n");
                break;

            case 7:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}
