/*
 * Month 3 Capstone Project: Complete Application
 * Contact Manager with File I/O, Data Structures, and Full CRUD
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_EMAIL 100
#define MAX_PHONE 20
#define FILENAME "contacts.dat"

typedef struct Contact {
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
    int id;
} Contact;

typedef struct ContactNode {
    Contact contact;
    struct ContactNode *next;
} ContactNode;

typedef struct {
    ContactNode *head;
    int count;
    int next_id;
} ContactManager;

// Initialize manager
ContactManager* cm_create(void) {
    ContactManager *cm = (ContactManager*)malloc(sizeof(ContactManager));
    cm->head = NULL;
    cm->count = 0;
    cm->next_id = 1;
    return cm;
}

// Create contact node
ContactNode* create_contact_node(Contact *contact) {
    ContactNode *node = (ContactNode*)malloc(sizeof(ContactNode));
    node->contact = *contact;
    node->next = NULL;
    return node;
}

// Add contact
int cm_add(ContactManager *cm, Contact *contact) {
    ContactNode *node = create_contact_node(contact);
    node->contact.id = cm->next_id++;
    node->next = cm->head;
    cm->head = node;
    cm->count++;
    return node->contact.id;
}

// Find contact by ID
Contact* cm_find_by_id(ContactManager *cm, int id) {
    ContactNode *current = cm->head;
    while (current != NULL) {
        if (current->contact.id == id) {
            return &current->contact;
        }
        current = current->next;
    }
    return NULL;
}

// Delete contact
int cm_delete(ContactManager *cm, int id) {
    if (cm->head == NULL) return 0;
    
    if (cm->head->contact.id == id) {
        ContactNode *temp = cm->head;
        cm->head = cm->head->next;
        free(temp);
        cm->count--;
        return 1;
    }
    
    ContactNode *current = cm->head;
    while (current->next != NULL) {
        if (current->next->contact.id == id) {
            ContactNode *temp = current->next;
            current->next = temp->next;
            free(temp);
            cm->count--;
            return 1;
        }
        current = current->next;
    }
    return 0;
}

// Update contact
int cm_update(ContactManager *cm, int id, Contact *updated) {
    Contact *contact = cm_find_by_id(cm, id);
    if (contact == NULL) return 0;
    
    *contact = *updated;
    contact->id = id;  // Preserve ID
    return 1;
}

// Display all contacts
void cm_display_all(ContactManager *cm) {
    if (cm->count == 0) {
        printf("No contacts found.\n");
        return;
    }
    
    printf("\n=== Contacts (%d) ===\n", cm->count);
    printf("%-5s %-20s %-30s %-15s\n", "ID", "Name", "Email", "Phone");
    printf("------------------------------------------------------------\n");
    
    ContactNode *current = cm->head;
    while (current != NULL) {
        printf("%-5d %-20s %-30s %-15s\n",
               current->contact.id,
               current->contact.name,
               current->contact.email,
               current->contact.phone);
        current = current->next;
    }
}

// Save to file
int cm_save(ContactManager *cm) {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) return 0;
    
    fwrite(&cm->count, sizeof(int), 1, file);
    fwrite(&cm->next_id, sizeof(int), 1, file);
    
    ContactNode *current = cm->head;
    while (current != NULL) {
        fwrite(&current->contact, sizeof(Contact), 1, file);
        current = current->next;
    }
    
    fclose(file);
    return 1;
}

// Load from file
int cm_load(ContactManager *cm) {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) return 0;
    
    int count;
    fread(&count, sizeof(int), 1, file);
    fread(&cm->next_id, sizeof(int), 1, file);
    
    for (int i = 0; i < count; i++) {
        Contact contact;
        fread(&contact, sizeof(Contact), 1, file);
        
        ContactNode *node = create_contact_node(&contact);
        node->next = cm->head;
        cm->head = node;
    }
    
    cm->count = count;
    fclose(file);
    return 1;
}

// Destroy manager
void cm_destroy(ContactManager *cm) {
    ContactNode *current = cm->head;
    while (current != NULL) {
        ContactNode *temp = current;
        current = current->next;
        free(temp);
    }
    free(cm);
}

int main() {
    ContactManager *cm = cm_create();
    
    // Try to load existing data
    if (cm_load(cm)) {
        printf("Loaded contacts from file.\n");
    }
    
    int choice;
    
    printf("=== Contact Manager ===\n");
    
    do {
        printf("\n1. Add Contact\n");
        printf("2. Display All\n");
        printf("3. Find Contact\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Save to File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        while (getchar() != '\n');
        
        switch (choice) {
            case 1: {
                Contact contact;
                printf("Name: ");
                fgets(contact.name, MAX_NAME, stdin);
                contact.name[strcspn(contact.name, "\n")] = '\0';
                
                printf("Email: ");
                fgets(contact.email, MAX_EMAIL, stdin);
                contact.email[strcspn(contact.email, "\n")] = '\0';
                
                printf("Phone: ");
                fgets(contact.phone, MAX_PHONE, stdin);
                contact.phone[strcspn(contact.phone, "\n")] = '\0';
                
                int id = cm_add(cm, &contact);
                printf("Contact added with ID: %d\n", id);
                break;
            }
            
            case 2:
                cm_display_all(cm);
                break;
            
            case 3: {
                int id;
                printf("Enter ID: ");
                scanf("%d", &id);
                while (getchar() != '\n');
                
                Contact *contact = cm_find_by_id(cm, id);
                if (contact) {
                    printf("\nContact Found:\n");
                    printf("ID: %d\n", contact->id);
                    printf("Name: %s\n", contact->name);
                    printf("Email: %s\n", contact->email);
                    printf("Phone: %s\n", contact->phone);
                } else {
                    printf("Contact not found!\n");
                }
                break;
            }
            
            case 4: {
                int id;
                printf("Enter ID to update: ");
                scanf("%d", &id);
                while (getchar() != '\n');
                
                Contact updated;
                printf("New Name: ");
                fgets(updated.name, MAX_NAME, stdin);
                updated.name[strcspn(updated.name, "\n")] = '\0';
                
                printf("New Email: ");
                fgets(updated.email, MAX_EMAIL, stdin);
                updated.email[strcspn(updated.email, "\n")] = '\0';
                
                printf("New Phone: ");
                fgets(updated.phone, MAX_PHONE, stdin);
                updated.phone[strcspn(updated.phone, "\n")] = '\0';
                
                if (cm_update(cm, id, &updated)) {
                    printf("Contact updated!\n");
                } else {
                    printf("Contact not found!\n");
                }
                break;
            }
            
            case 5: {
                int id;
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                while (getchar() != '\n');
                
                if (cm_delete(cm, id)) {
                    printf("Contact deleted!\n");
                } else {
                    printf("Contact not found!\n");
                }
                break;
            }
            
            case 6:
                if (cm_save(cm)) {
                    printf("Contacts saved to file!\n");
                } else {
                    printf("Error saving to file!\n");
                }
                break;
            
            case 7:
                printf("Saving before exit...\n");
                cm_save(cm);
                cm_destroy(cm);
                printf("Exiting...\n");
                break;
            
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 7);
    
    return 0;
}
