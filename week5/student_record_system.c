/*
 * Week 5 Project: Student Record Management System
 * Demonstrates: Structures, file I/O, CRUD operations
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define FILENAME "students.dat"

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
    char course[50];
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentDatabase;

// Initialize database
void init_database(StudentDatabase *db) {
    db->count = 0;
}

// Add student
int add_student(StudentDatabase *db, Student *student) {
    if (db->count >= MAX_STUDENTS) {
        printf("Error: Database is full!\n");
        return 0;
    }
    
    // Check if ID already exists
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].id == student->id) {
            printf("Error: Student ID %d already exists!\n", student->id);
            return 0;
        }
    }
    
    db->students[db->count] = *student;
    db->count++;
    return 1;
}

// Find student by ID
Student* find_student(StudentDatabase *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].id == id) {
            return &db->students[i];
        }
    }
    return NULL;
}

// Update student
int update_student(StudentDatabase *db, int id, Student *updated) {
    Student *student = find_student(db, id);
    if (student == NULL) {
        printf("Error: Student with ID %d not found!\n", id);
        return 0;
    }
    
    *student = *updated;
    return 1;
}

// Delete student
int delete_student(StudentDatabase *db, int id) {
    int index = -1;
    
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].id == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Error: Student with ID %d not found!\n", id);
        return 0;
    }
    
    // Shift elements
    for (int i = index; i < db->count - 1; i++) {
        db->students[i] = db->students[i + 1];
    }
    
    db->count--;
    return 1;
}

// Display all students
void display_all(StudentDatabase *db) {
    if (db->count == 0) {
        printf("No students in database.\n");
        return;
    }
    
    printf("\n=== Student Records ===\n");
    printf("%-5s %-20s %-5s %-6s %-20s\n", "ID", "Name", "Age", "GPA", "Course");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < db->count; i++) {
        printf("%-5d %-20s %-5d %-6.2f %-20s\n",
               db->students[i].id,
               db->students[i].name,
               db->students[i].age,
               db->students[i].gpa,
               db->students[i].course);
    }
    printf("\n");
}

// Save to file
int save_to_file(StudentDatabase *db) {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error: Cannot open file for writing!\n");
        return 0;
    }
    
    fwrite(&db->count, sizeof(int), 1, file);
    fwrite(db->students, sizeof(Student), db->count, file);
    
    fclose(file);
    printf("Database saved to %s\n", FILENAME);
    return 1;
}

// Load from file
int load_from_file(StudentDatabase *db) {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        return 0;  // File doesn't exist yet
    }
    
    fread(&db->count, sizeof(int), 1, file);
    fread(db->students, sizeof(Student), db->count, file);
    
    fclose(file);
    printf("Database loaded from %s\n", FILENAME);
    return 1;
}

int main() {
    StudentDatabase db;
    init_database(&db);
    
    // Try to load existing data
    load_from_file(&db);
    
    int choice;
    
    printf("=== Student Record Management System ===\n");
    
    do {
        printf("\n1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Find Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Save to File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        while (getchar() != '\n');  // Clear buffer
        
        switch (choice) {
            case 1: {
                Student student;
                printf("Enter ID: ");
                scanf("%d", &student.id);
                while (getchar() != '\n');
                
                printf("Enter Name: ");
                fgets(student.name, MAX_NAME_LENGTH, stdin);
                student.name[strcspn(student.name, "\n")] = '\0';
                
                printf("Enter Age: ");
                scanf("%d", &student.age);
                while (getchar() != '\n');
                
                printf("Enter GPA: ");
                scanf("%f", &student.gpa);
                while (getchar() != '\n');
                
                printf("Enter Course: ");
                fgets(student.course, sizeof(student.course), stdin);
                student.course[strcspn(student.course, "\n")] = '\0';
                
                if (add_student(&db, &student)) {
                    printf("Student added successfully!\n");
                }
                break;
            }
            
            case 2:
                display_all(&db);
                break;
            
            case 3: {
                int id;
                printf("Enter Student ID: ");
                scanf("%d", &id);
                
                Student *student = find_student(&db, id);
                if (student != NULL) {
                    printf("\nStudent Found:\n");
                    printf("ID: %d\n", student->id);
                    printf("Name: %s\n", student->name);
                    printf("Age: %d\n", student->age);
                    printf("GPA: %.2f\n", student->gpa);
                    printf("Course: %s\n", student->course);
                } else {
                    printf("Student not found!\n");
                }
                break;
            }
            
            case 4: {
                int id;
                printf("Enter Student ID to update: ");
                scanf("%d", &id);
                
                Student updated;
                updated.id = id;
                
                while (getchar() != '\n');
                printf("Enter new Name: ");
                fgets(updated.name, MAX_NAME_LENGTH, stdin);
                updated.name[strcspn(updated.name, "\n")] = '\0';
                
                printf("Enter new Age: ");
                scanf("%d", &updated.age);
                while (getchar() != '\n');
                
                printf("Enter new GPA: ");
                scanf("%f", &updated.gpa);
                while (getchar() != '\n');
                
                printf("Enter new Course: ");
                fgets(updated.course, sizeof(updated.course), stdin);
                updated.course[strcspn(updated.course, "\n")] = '\0';
                
                if (update_student(&db, id, &updated)) {
                    printf("Student updated successfully!\n");
                }
                break;
            }
            
            case 5: {
                int id;
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                
                if (delete_student(&db, id)) {
                    printf("Student deleted successfully!\n");
                }
                break;
            }
            
            case 6:
                save_to_file(&db);
                break;
            
            case 7:
                printf("Saving before exit...\n");
                save_to_file(&db);
                printf("Exiting...\n");
                break;
            
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 7);
    
    return 0;
}
