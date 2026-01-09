/*
 * Week 2 Project 3: Custom String Utilities
 * Demonstrates: Implementing string functions manually, pointer operations
 */

#include <stdio.h>
#include <string.h>

// Custom string length function
int my_strlen(const char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// Custom string copy function
char *my_strcpy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

// Custom string concatenation
char *my_strcat(char *dest, const char *src) {
    int dest_len = my_strlen(dest);
    int i = 0;
    while (src[i] != '\0') {
        dest[dest_len + i] = src[i];
        i++;
    }
    dest[dest_len + i] = '\0';
    return dest;
}

// Custom string comparison
int my_strcmp(const char *str1, const char *str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] < str2[i]) {
            return -1;
        } else if (str1[i] > str2[i]) {
            return 1;
        }
        i++;
    }
    if (str1[i] == '\0' && str2[i] == '\0') {
        return 0;
    } else if (str1[i] == '\0') {
        return -1;
    } else {
        return 1;
    }
}

// Reverse a string
void reverse_string(char *str) {
    int len = my_strlen(str);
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

// Check if string is palindrome
int is_palindrome(const char *str) {
    int len = my_strlen(str);
    int start = 0;
    int end = len - 1;
    
    while (start < end) {
        if (str[start] != str[end]) {
            return 0;  // Not a palindrome
        }
        start++;
        end--;
    }
    return 1;  // Is a palindrome
}

// Convert string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 'a' + 'A';
        }
    }
}

// Convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] - 'A' + 'a';
        }
    }
}

int main() {
    char str1[100], str2[100], str3[100];
    int choice;
    
    printf("=== Custom String Utilities ===\n");
    
    do {
        printf("\n1. String Length\n");
        printf("2. String Copy\n");
        printf("3. String Concatenation\n");
        printf("4. String Comparison\n");
        printf("5. Reverse String\n");
        printf("6. Check Palindrome\n");
        printf("7. Convert Case\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        while (getchar() != '\n');  // Clear buffer
        
        switch (choice) {
            case 1:
                printf("Enter a string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';  // Remove newline
                printf("Length: %d\n", my_strlen(str1));
                break;
                
            case 2:
                printf("Enter source string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                my_strcpy(str2, str1);
                printf("Copied string: %s\n", str2);
                break;
                
            case 3:
                printf("Enter first string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                printf("Enter second string: ");
                fgets(str2, sizeof(str2), stdin);
                str2[strcspn(str2, "\n")] = '\0';
                my_strcpy(str3, str1);
                my_strcat(str3, str2);
                printf("Concatenated: %s\n", str3);
                break;
                
            case 4:
                printf("Enter first string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                printf("Enter second string: ");
                fgets(str2, sizeof(str2), stdin);
                str2[strcspn(str2, "\n")] = '\0';
                int result = my_strcmp(str1, str2);
                if (result < 0) {
                    printf("'%s' comes before '%s'\n", str1, str2);
                } else if (result > 0) {
                    printf("'%s' comes after '%s'\n", str1, str2);
                } else {
                    printf("Strings are equal\n");
                }
                break;
                
            case 5:
                printf("Enter a string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                reverse_string(str1);
                printf("Reversed: %s\n", str1);
                break;
                
            case 6:
                printf("Enter a string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                if (is_palindrome(str1)) {
                    printf("'%s' is a palindrome\n", str1);
                } else {
                    printf("'%s' is not a palindrome\n", str1);
                }
                break;
                
            case 7:
                printf("Enter a string: ");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                printf("1. Uppercase\n2. Lowercase\nChoice: ");
                int case_choice;
                scanf("%d", &case_choice);
                while (getchar() != '\n');
                if (case_choice == 1) {
                    to_uppercase(str1);
                    printf("Uppercase: %s\n", str1);
                } else {
                    to_lowercase(str1);
                    printf("Lowercase: %s\n", str1);
                }
                break;
                
            case 8:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 8);
    
    return 0;
}
