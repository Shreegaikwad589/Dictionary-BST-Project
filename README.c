#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD 50
#define MAX_MEANING 200

// Structure for a dictionary node
struct Node {
    char word[MAX_WORD];
    char meaning[MAX_MEANING];
    struct Node *left;
    struct Node *right;
};

// Function to create a new dictionary node
struct Node* createNode(char *word, char *meaning) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->word, word);
    strcpy(newNode->meaning, meaning);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 1. INSERTION: Add a word or update its meaning if it already exists
struct Node* insert(struct Node* root, char *word, char *meaning) {
    if (root == NULL) {
        return createNode(word, meaning);
    }

    int cmp = strcmp(word, root->word);

    if (cmp < 0) {
        root->left = insert(root->left, word, meaning);
    } else if (cmp > 0) {
        root->right = insert(root->right, word, meaning);
    } else {
        // Word already exists; update the meaning
        strcpy(root->meaning, meaning);
        printf("Word already existed. Meaning updated!\n");
    }
    return root;
}

// 2. SEARCHING: Find a word and return its node
struct Node* search(struct Node* root, char *word) {
    if (root == NULL || strcmp(word, root->word) == 0) {
        return root;
    }

    if (strcmp(word, root->word) < 0) {
        return search(root->left, word);
    }
    return search(root->right, word);
}

// Helper function to find the smallest node (inorder successor)
struct Node* findMin(struct Node* node) {
    struct Node* current = node;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// 3. DELETION: Remove a word from the dictionary
struct Node* deleteNode(struct Node* root, char *word) {
    if (root == NULL) {
        printf("Word not found in dictionary.\n");
        return root;
    }

    int cmp = strcmp(word, root->word);

    if (cmp < 0) {
        root->left = deleteNode(root->left, word);
    } else if (cmp > 0) {
        root->right = deleteNode(root->right, word);
    } else {
        // Node found: Handle the 3 deletion cases
        // Case 1 & 2: Node has 0 or 1 child
        if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            printf("Word deleted successfully.\n");
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            printf("Word deleted successfully.\n");
            return temp;
        }

        // Case 3: Node has 2 children
        // Get the inorder successor (smallest in the right subtree)
        struct Node* temp = findMin(root->right);

        // Copy the inorder successor's data to this node
        strcpy(root->word, temp->word);
        strcpy(root->meaning, temp->meaning);

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->word);
    }
    return root;
}

// INORDER TRAVERSAL: Displays the dictionary in alphabetical order
void displayAlphabetical(struct Node* root) {
    if (root != NULL) {
        displayAlphabetical(root->left);
        printf("%-15s : %s\n", root->word, root->meaning);
        displayAlphabetical(root->right);
    }
}

// Helper to remove trailing newline from fgets
void trimNewline(char *str) {
    str[strcspn(str, "\n")] = 0;
}

int main() {
    struct Node* root = NULL;
    int choice;
    char word[MAX_WORD], meaning[MAX_MEANING];

    while (1) {
        printf("\n--- DICTIONARY BST MENU ---\n");
        printf("1. Insert Word\n");
        printf("2. Search Word\n");
        printf("3. Delete Word\n");
        printf("4. Display All (Alphabetical)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline left by scanf

        switch (choice) {
            case 1:
                printf("Enter word: ");
                fgets(word, MAX_WORD, stdin);
                trimNewline(word);

                printf("Enter meaning: ");
                fgets(meaning, MAX_MEANING, stdin);
                trimNewline(meaning);

                root = insert(root, word, meaning);
                break;

            case 2:
                printf("Enter word to search: ");
                fgets(word, MAX_WORD, stdin);
                trimNewline(word);

                struct Node* found = search(root, word);
                if (found != NULL) {
                    printf("Found -> %s: %s\n", found->word, found->meaning);
                } else {
                    printf("Word '%s' not found.\n", word);
                }
                break;

            case 3:
                printf("Enter word to delete: ");
                fgets(word, MAX_WORD, stdin);
                trimNewline(word);

                root = deleteNode(root, word);
                break;

            case 4:
                printf("\n--- Dictionary Contents ---\n");
                if (root == NULL) {
                    printf("Dictionary is empty.\n");
                } else {
                    displayAlphabetical(root);
                }
                break;

            case 5:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
