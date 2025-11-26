#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "records.txt"
#define NAME_LEN 50

// Student structure
typedef struct {
    int roll;
    char name[NAME_LEN];
    int marks;
} Student;

// Function declarations
void addStudent();
void viewStudents();
void searchStudent();

// Add a new student
void addStudent() {
    Student s;
    FILE *fp = fopen(FILE_NAME, "a");

    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll No: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter Marks: ");
    scanf("%d", &s.marks);

    fprintf(fp, "%d %s %d\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("\nStudent added successfully!\n\n");
}

// View all students
void viewStudents() {
    Student s;
    FILE *fp = fopen(FILE_NAME, "r");

    if (!fp) {
        printf("\nNo records found!\n\n");
        return;
    }

    printf("\n--- All Student Records ---\n");

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        printf("Roll: %d | Name: %s | Marks: %d\n", s.roll, s.name, s.marks);
    }

    printf("\n");
    fclose(fp);
}

// Search a student by roll
void searchStudent() {
    int roll, found = 0;
    Student s;

    FILE *fp = fopen(FILE_NAME, "r");

    if (!fp) {
        printf("\nNo records found!\n\n");
        return;
    }

    printf("\nEnter Roll No to Search: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == roll) {
            printf("\nRecord Found!\n");
            printf("Roll: %d | Name: %s | Marks: %d\n\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nNo student found with roll %d\n\n", roll);
    }

    fclose(fp);
}

// Main menu
int main() {
    int choice;

    while (1) {
        printf("=========== Student Record System ===========\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: exit(0);
            default: printf("\nInvalid choice! Try again.\n\n");
        }
    }

    return 0;
}
