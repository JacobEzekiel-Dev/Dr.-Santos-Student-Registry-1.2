#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "student_registry.h"

//functions sa program

Student students[MAX_STUDENTS];
int     studentCount = 0;


static void printStudent(int index) {
    printf("ID: %-6d Name: %-20s Major: %-20s GPA: %.2f  Credits: %d\n",
           students[index].id, students[index].name, students[index].major,
           students[index].gpa, students[index].credits);
}


void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
}


void addStudent(void) {
    int idx;

    if (studentCount == MAX_STUDENTS) {
        printf("Registry is full! Cannot add more than %d students.\n", MAX_STUDENTS);
        return;
    }

    idx = studentCount;

    printf("Enter Student ID: ");
    if (scanf("%d", &students[idx].id) != 1) {
        printf("Invalid ID input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Student Name: ");
    fgets(students[idx].name, NAME_LEN, stdin);
    students[idx].name[strcspn(students[idx].name, "\n")] = '\0';

    printf("Enter Major: ");
    fgets(students[idx].major, MAJOR_LEN, stdin);
    students[idx].major[strcspn(students[idx].major, "\n")] = '\0';

    printf("Enter GPA (0.0 - 4.0): ");
    if (scanf("%f", &students[idx].gpa) != 1) {
        printf("Invalid GPA input.\n");
        clearInputBuffer();
        return;
    }

    printf("Enter Credits Taken: ");
    if (scanf("%d", &students[idx].credits) != 1) {
        printf("Invalid credits input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    studentCount++;
    printf("Student added successfully! (%d/%d students in registry)\n",
           studentCount, MAX_STUDENTS);
}


void displayAllStudents(void) {
    int i;

    if (studentCount == 0) {
        printf("No students in the registry yet.\n");
        return;
    }

    printf("\n%-8s %-20s %-20s %-6s %-8s\n",
           "ID", "Name", "Major", "GPA", "Credits");
    printf("-------------------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        printf("%-8d %-20s %-20s %-6.2f %-8d\n",
               students[i].id, students[i].name, students[i].major,
               students[i].gpa, students[i].credits);
    }

    printf("-------------------------------------------------------------------\n");
    printf("Total students: %d\n", studentCount);
}


void searchByID(void) {
    int targetID;
    int found = 0;
    int i;

    if (studentCount == 0) {
        printf("No students in the registry yet.\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &targetID);
    clearInputBuffer();

    for (i = 0; i < studentCount; i++) {
        if (students[i].id == targetID) {
            printf("\nStudent Found:\n");
            printStudent(i);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No student found with ID %d.\n", targetID);
    }
}


void findByGPA(void) {
    float threshold;
    int found = 0;
    int i;

    if (studentCount == 0) {
        printf("No students in the registry yet.\n");
        return;
    }

    printf("Enter minimum GPA threshold: ");
    scanf("%f", &threshold);
    clearInputBuffer();

    printf("\nStudents with GPA >= %.2f:\n", threshold);
    printf("-------------------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        if (students[i].gpa >= threshold) {
            printStudent(i);
            found = 1;
        }
    }

    if (!found) {
        printf("No students found with GPA >= %.2f.\n", threshold);
    }
}


void findByMajor(void) {
    char targetMajor[MAJOR_LEN];
    int count = 0;
    int i;

    if (studentCount == 0) {
        printf("No students in the registry yet.\n");
        return;
    }

    printf("Enter major to search: ");
    fgets(targetMajor, MAJOR_LEN, stdin);
    targetMajor[strcspn(targetMajor, "\n")] = '\0';

    printf("\nStudents majoring in \"%s\":\n", targetMajor);
    printf("-------------------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].major, targetMajor) == 0) {
            printStudent(i);
            count++;
        }
    }

    if (count == 0) {
        printf("No students found in major \"%s\".\n", targetMajor);
    } else {
        printf("-------------------------------------------------------------------\n");
        printf("Total students in \"%s\": %d\n", targetMajor, count);
    }
}


void saveStudentsToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    int i;

    if (file == NULL) {
        printf("Error: Cannot open file \"%s\" for writing.\n", filename);
        return;
    }

    for (i = 0; i < studentCount; i++) {
        fprintf(file, "%d|%s|%s|%.2f|%d\n",
                students[i].id, students[i].name, students[i].major,
                students[i].gpa, students[i].credits);
    }

    fclose(file);
    printf("Saved %d student record(s) to \"%s\".\n", studentCount, filename);
}


void loadStudentsFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    char  buffer[300];

    studentCount = 0;

    if (file == NULL) {
        printf("No existing data file found. Starting fresh.\n");
        return;
    }

    while (studentCount < MAX_STUDENTS && fgets(buffer, sizeof(buffer), file) != NULL) {
        Student s;
        char *token;

        token = strtok(buffer, "|");
        if (token == NULL) continue;
        s.id = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strncpy(s.name, token, NAME_LEN - 1);
        s.name[NAME_LEN - 1] = '\0';

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strncpy(s.major, token, MAJOR_LEN - 1);
        s.major[MAJOR_LEN - 1] = '\0';

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        s.gpa = (float)atof(token);

        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        s.credits = atoi(token);

        students[studentCount] = s;
        studentCount++;
    }

    fclose(file);
    printf("Loaded %d student record(s) from \"%s\".\n", studentCount, filename);
}
