/*
 * Week 1 Project 5: Simple Text Processor
 * Demonstrates: Character I/O, loops, control flow, basic string operations
 * Note: This is a preview of Week 2 string concepts
 */

#include <stdio.h>
#include <ctype.h>

// Function declarations
void count_characters(void);
void convert_case(void);
void count_words(void);
void print_menu(void);

int main() {
    int choice;
    
    printf("=== Simple Text Processor ===\n");
    
    do {
        print_menu();
        printf("\nEnter your choice (1-4): ");
        scanf("%d", &choice);
        
        // Clear input buffer
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                count_characters();
                break;
            case 2:
                convert_case();
                break;
            case 3:
                count_words();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        if (choice != 4) {
            printf("\nPress Enter to continue...");
            getchar();
        }
        
    } while (choice != 4);
    
    return 0;
}

void print_menu(void) {
    printf("\n=== Menu ===\n");
    printf("1. Count characters in text\n");
    printf("2. Convert text case\n");
    printf("3. Count words in text\n");
    printf("4. Exit\n");
}

void count_characters(void) {
    char ch;
    int count = 0;
    
    printf("\nEnter text (press Enter twice to finish):\n");
    
    while ((ch = getchar()) != '\n' || count == 0) {
        if (ch == '\n' && count > 0) {
            break;
        }
        if (ch != '\n') {
            count++;
        }
    }
    
    printf("Total characters: %d\n", count);
}

void convert_case(void) {
    char ch;
    int choice;
    
    printf("\nChoose conversion:\n");
    printf("1. Uppercase\n");
    printf("2. Lowercase\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    
    while (getchar() != '\n'); // Clear buffer
    
    printf("Enter text: ");
    
    while ((ch = getchar()) != '\n') {
        if (choice == 1) {
            putchar(toupper(ch));
        } else if (choice == 2) {
            putchar(tolower(ch));
        } else {
            putchar(ch);
        }
    }
    printf("\n");
}

void count_words(void) {
    char ch;
    int word_count = 0;
    int in_word = 0; // Flag to track if we're inside a word
    
    printf("\nEnter text: ");
    
    while ((ch = getchar()) != '\n') {
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                word_count++;
            }
        }
    }
    
    printf("Total words: %d\n", word_count);
}
