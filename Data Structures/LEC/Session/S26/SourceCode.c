#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ALPHABET_SIZE 26

struct TrieNode {
    struct TrieNode* childNode[ALPHABET_SIZE];
    bool wordEnd;
};

struct TrieNode* createTrieNode() {
    struct TrieNode* newNode = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    newNode->wordEnd = false;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        newNode->childNode[i] = NULL;
    }
    return newNode;
}

void insert_key(struct TrieNode* root, const char* key) {
    struct TrieNode* curr = root;
    while (*key) {
        int index = *key - 'a';
        if (curr->childNode[index] == NULL)
            curr->childNode[index] = createTrieNode();
        curr = curr->childNode[index];
        key++;
    }
    curr->wordEnd = true;
}

bool search_key(struct TrieNode* root, const char* key) {
    struct TrieNode* curr = root;
    while (*key) {
        int index = *key - 'a';
        if (curr->childNode[index] == NULL)
            return false;
        curr = curr->childNode[index];
        key++;
    }
    return curr->wordEnd;
}

int main() {
    struct TrieNode* root = createTrieNode();

    const char* inputStrings[] = { "and", "ant", "do", "geek", "dad", "ball" };
    int n = sizeof(inputStrings) / sizeof(inputStrings[0]);

    for (int i = 0; i < n; i++) {
        insert_key(root, inputStrings[i]);
    }

    const char* searchQueryStrings[] = { "do", "geek", "bat" };
    int searchQueries = sizeof(searchQueryStrings) / sizeof(searchQueryStrings[0]);

    for (int i = 0; i < searchQueries; i++) {
        printf("Query String: %s\n", searchQueryStrings[i]);
        if (search_key(root, searchQueryStrings[i])) {
            printf("The query string is present in the Trie\n");
        } else {
            printf("The query string is not present in the Trie\n");
        }
    }

    return 0;
}
