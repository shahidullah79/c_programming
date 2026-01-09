/*
 * Week 2 Project 5: Advanced Palindrome Checker
 * Demonstrates: String manipulation, array operations, case-insensitive comparison
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Remove non-alphanumeric characters and convert to lowercase
void normalize_string(char *str, char *normalized) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum(str[i])) {
            normalized[j++] = tolower(str[i]);
        }
    }
    normalized[j] = '\0';
}

// Check if string is palindrome (case-insensitive, ignoring punctuation)
int is_palindrome_advanced(const char *str) {
    char normalized[MAX_LENGTH];
    normalize_string(str, normalized);
    
    int len = strlen(normalized);
    int start = 0;
    int end = len - 1;
    
    while (start < end) {
        if (normalized[start] != normalized[end]) {
            return 0;  // Not a palindrome
        }
        start++;
        end--;
    }
    return 1;  // Is a palindrome
}

// Reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    int start = 0;
    int end = len - 1;
    
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Check if two strings are anagrams
int are_anagrams(const char *str1, const char *str2) {
    char norm1[MAX_LENGTH], norm2[MAX_LENGTH];
    normalize_string(str1, norm1);
    normalize_string(str2, norm2);
    
    if (strlen(norm1) != strlen(norm2)) {
        return 0;
    }
    
    // Count character frequencies
    int count1[26] = {0};
    int count2[26] = {0};
    
    for (int i = 0; norm1[i] != '\0'; i++) {
        if (isalpha(norm1[i])) {
            count1[norm1[i] - 'a']++;
        }
    }
    
    for (int i = 0; norm2[i] != '\0'; i++) {
        if (isalpha(norm2[i])) {
            count2[norm2[i] - 'a']++;
        }
    }
    
    // Compare counts
    for (int i = 0; i < 26; i++) {
        if (count1[i] != count2[i]) {
            return 0;
        }
    }
    
    return 1;
}

int main() {
    char text[MAX_LENGTH];
    char text2[MAX_LENGTH];
    int choice;
    
    printf("=== Advanced Palindrome Checker ===\n");
    
    do {
        printf("\n1. Check Palindrome (simple)\n");
        printf("2. Check Palindrome (advanced - ignore case & punctuation)\n");
        printf("3. Reverse String\n");
        printf("4. Check Anagrams\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        while (getchar() != '\n');  // Clear buffer
        
        switch (choice) {
            case 1: {
                printf("Enter a string: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                
                // Simple palindrome check
                int len = strlen(text);
                int is_pal = 1;
                for (int i = 0; i < len / 2; i++) {
                    if (text[i] != text[len - 1 - i]) {
                        is_pal = 0;
                        break;
                    }
                }
                
                if (is_pal) {
                    printf("'%s' is a palindrome\n", text);
                } else {
                    printf("'%s' is not a palindrome\n", text);
                }
                break;
            }
            
            case 2: {
                printf("Enter a string: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                
                if (is_palindrome_advanced(text)) {
                    printf("'%s' is a palindrome (ignoring case and punctuation)\n", text);
                } else {
                    printf("'%s' is not a palindrome\n", text);
                }
                break;
            }
            
            case 3: {
                printf("Enter a string: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                
                reverse_string(text);
                printf("Reversed: %s\n", text);
                break;
            }
            
            case 4: {
                printf("Enter first string: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                
                printf("Enter second string: ");
                fgets(text2, sizeof(text2), stdin);
                text2[strcspn(text2, "\n")] = '\0';
                
                if (are_anagrams(text, text2)) {
                    printf("'%s' and '%s' are anagrams\n", text, text2);
                } else {
                    printf("'%s' and '%s' are not anagrams\n", text, text2);
                }
                break;
            }
            
            case 5:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);
    
    return 0;
}
