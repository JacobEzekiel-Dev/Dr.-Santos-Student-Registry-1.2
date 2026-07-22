#include <stdio.h>
#include "student_registry.h"

static void printMenu(void);

int main(void) {
    int choice;

    printf("=========================================\n");
    printf("   Dr. Santos' Student Registry System\n");
    printf("=========================================\n");

    loadStudentsFromFile(DATA_FILE);

    do {
        printMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent();         break;
            case 2: displayAllStudents(); break;
            case 3: searchByID();         break;
            case 4: findByGPA();          break;
            case 5: findByMajor();        break;
            case 6:
                saveStudentsToFile(DATA_FILE);
                printf("Goodbye, Dr. Santos!\n");
                break;
            default: printf("Invalid choice. Try again.\n");
        }
        printf("\n");

    } while (choice != 6);

    return 0;
}


static void printMenu(void) {
    printf("-----------------------------------------\n");
    printf("1. Add new student\n");
    printf("2. Display all students\n");
    printf("3. Search student by ID\n");
    printf("4. Find students with GPA >= threshold\n");
    printf("5. Find students by major (with count)\n");
    printf("6. Save & Exit\n");
    printf("-----------------------------------------\n");
}
