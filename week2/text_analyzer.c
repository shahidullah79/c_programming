/*
 * Week 2 Project 1: Text Analyzer
 * Demonstrates: Arrays, strings, character processing, statistics
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TEXT_SIZE 10000

void analyze_text(const char *text) {
    int chars = 0;
    int letters = 0;
    int digits = 0;
    int spaces = 0;
    int punctuation = 0;
    int uppercase = 0;
    int lowercase = 0;
    int words = 0;
    int lines = 1;  // Start at 1 (even empty text has 1 line)
    int in_word = 0;
    
    for (int i = 0; text[i] != '\0'; i++) {
        chars++;
        
        if (isalpha(text[i])) {
            letters++;
            if (isupper(text[i])) {
                uppercase++;
            } else {
                lowercase++;
            }
            
            if (!in_word) {
                in_word = 1;
                words++;
            }
        } else if (isdigit(text[i])) {
            digits++;
            if (in_word) {
                in_word = 0;
            }
        } else if (isspace(text[i])) {
            spaces++;
            if (text[i] == '\n') {
                lines++;
            }
            if (in_word) {
                in_word = 0;
            }
        } else if (ispunct(text[i])) {
            punctuation++;
            if (in_word) {
                in_word = 0;
            }
        }
    }
    
    printf("\n=== Text Analysis Results ===\n");
    printf("Total characters: %d\n", chars);
    printf("Letters: %d\n", letters);
    printf("  - Uppercase: %d\n", uppercase);
    printf("  - Lowercase: %d\n", lowercase);
    printf("Digits: %d\n", digits);
    printf("Spaces: %d\n", spaces);
    printf("Punctuation: %d\n", punctuation);
    printf("Words: %d\n", words);
    printf("Lines: %d\n", lines);
    
    if (words > 0) {
        printf("Average word length: %.2f characters\n", 
               (double)letters / words);
    }
}

int main() {
    char text[MAX_TEXT_SIZE];
    
    printf("=== Text Analyzer ===\n");
    printf("Enter text (max %d characters):\n", MAX_TEXT_SIZE - 1);
    printf("(Press Ctrl+D or Ctrl+Z to finish on a new line)\n");
    
    // Read text until EOF
    if (fgets(text, MAX_TEXT_SIZE, stdin) != NULL) {
        // Remove newline if present
        size_t len = strlen(text);
        if (len > 0 && text[len - 1] == '\n') {
            text[len - 1] = '\0';
        }
        
        analyze_text(text);
    } else {
        printf("Error reading input.\n");
        return 1;
    }
    
    return 0;
}
