#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contact {
    char name[50];         // Key: contact name
    long phone;            // Phone number
    struct Contact* left;
    struct Contact* right;
} Contact;

// Create a new contact node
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

// Find minimum node (for delete)
Contact* findMin(Contact* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

// Delete contact by name
Contact* deleteContact(Contact* root, char name[]) {
    if (root == NULL) return root;

    if (strcmp(name, root->name) < 0)
        root->left = deleteContact(root->left, name);
    else if (strcmp(name, root->name) > 0)
        root->right = deleteContact(root->right, name);
    else {
        if (root->left == NULL) {
            Contact* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Contact* temp = root->left;
            free(root);
            return temp;
        }
        Contact* temp = findMin(root->right);
        strcpy(root->name, temp->name);
        root->phone = temp->phone;
        root->right = deleteContact(root->right, temp->name);
    }
    return root;
}

// Search contact by exact name
Contact* searchExact(Contact* root, char name[]) {
    if (root == NULL) return NULL;

    if (strcmp(name, root->name) == 0)
        return root;
    else if (strcmp(name, root->name) < 0)
        return searchExact(root->left, name);
    else
        return searchExact(root->right, name);
}

// Preorder traversal to search by prefix
void searchPrefix(Contact* root, char prefix[]) {
    if (root == NULL) return;

    if (strncmp(root->name, prefix, strlen(prefix)) == 0)
        printf("%s - %ld\n", root->name, root->phone);

    searchPrefix(root->left, prefix);
    searchPrefix(root->right, prefix);
}

// Inorder Traversal (Alphabetical)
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

// Export BST to JSON (recursive)
void exportJSON(Contact* root, FILE* f) {
    if (root == NULL) {
        fprintf(f, "null");
        return;
    }
    fprintf(f, "{ \"name\": \"%s\", \"phone\": %ld, \"left\": ", root->name, root->phone);
    exportJSON(root->left, f);
    fprintf(f, ", \"right\": ");
    exportJSON(root->right, f);
    fprintf(f, " }");
}

int main() {
    Contact* root = NULL;
    int choice;
    char name[50], prefix[50];
    long phone;


    do {
        printf("\n--- Phone Contacts BST ---\n");
        printf("1. Insert Contact\n2. Delete Contact\n3. Search Contact (Exact)\n");
        printf("4. Search Contact (Prefix)\n5. Display Contacts (All Traversals)\n");
        printf("6. Export BST to JSON\n7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Name: ");
                scanf("%s", name);
                printf("Enter Phone Number: ");
                scanf("%ld", &phone);
                root = insertContact(root, name, phone);
                break;
            case 2:
                printf("Enter Name to Delete: ");
                scanf("%s", name);
                root = deleteContact(root, name);
                break;
            case 3:
                printf("Enter Name to Search: ");
                scanf("%s", name);
                Contact* res = searchExact(root, name);
                if (res)
                    printf("Found: %s - %ld\n", res->name, res->phone);
                else
                    printf("Contact not found.\n");
                break;
            case 4:
                printf("Enter Prefix to Search: ");
                scanf("%s", prefix);
                printf("Matching Contacts:\n");
                searchPrefix(root, prefix);
                break;
            case 5:
                printf("\nInorder (Alphabetical - Preferred for Phonebooks):\n");
                displayInorder(root);
                printf("\nPreorder:\n");
                displayPreorder(root);
                printf("\nPostorder:\n");
                displayPostorder(root);
                break;
            case 6: {
                FILE* f = fopen("contacts.json", "w");
                if (f) {
                    exportJSON(root, f);
                    fclose(f);
                    printf("BST exported to contacts.json\n");
                } else {
                    printf("Error opening file!\n");
                }
                break;
            }
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
