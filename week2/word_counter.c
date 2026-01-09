/*
 * Week 2 Project 2: Word Counter with Frequency Analysis
 * Demonstrates: String tokenization, arrays, word frequency
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

// Convert word to lowercase for comparison
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Find word in word list, return index or -1
int find_word(WordEntry words[], int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

// Simple comparison for qsort
int compare_words(const void *a, const void *b) {
    WordEntry *wa = (WordEntry *)a;
    WordEntry *wb = (WordEntry *)b;
    return wb->count - wa->count;  // Sort by count (descending)
}

int main() {
    char text[10000];
    WordEntry words[MAX_WORDS];
    int word_count = 0;
    char *token;
    const char delimiters[] = " \t\n\r.,;:!?\"'()[]{}-";
    
    printf("=== Word Counter with Frequency Analysis ===\n");
    printf("Enter text:\n");
    
    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }
    
    // Tokenize the text
    token = strtok(text, delimiters);
    
    while (token != NULL && word_count < MAX_WORDS) {
        // Convert to lowercase
        to_lowercase(token);
        
        // Remove leading/trailing punctuation
        while (strlen(token) > 0 && !isalnum(token[0])) {
            memmove(token, token + 1, strlen(token));
        }
        while (strlen(token) > 0 && !isalnum(token[strlen(token) - 1])) {
            token[strlen(token) - 1] = '\0';
        }
        
        // Skip empty tokens
        if (strlen(token) == 0) {
            token = strtok(NULL, delimiters);
            continue;
        }
        
        // Find or add word
        int index = find_word(words, word_count, token);
        if (index >= 0) {
            words[index].count++;
        } else {
            strncpy(words[word_count].word, token, MAX_WORD_LENGTH - 1);
            words[word_count].word[MAX_WORD_LENGTH - 1] = '\0';
            words[word_count].count = 1;
            word_count++;
        }
        
        token = strtok(NULL, delimiters);
    }
    
    // Sort by frequency
    qsort(words, word_count, sizeof(WordEntry), compare_words);
    
    // Display results
    printf("\n=== Word Frequency Analysis ===\n");
    printf("Total unique words: %d\n\n", word_count);
    printf("Word\t\tFrequency\n");
    printf("----\t\t---------\n");
    
    for (int i = 0; i < word_count && i < 20; i++) {
        printf("%-15s\t%d\n", words[i].word, words[i].count);
    }
    
    if (word_count > 20) {
        printf("\n... (showing top 20 words)\n");
    }
    
    return 0;
}
