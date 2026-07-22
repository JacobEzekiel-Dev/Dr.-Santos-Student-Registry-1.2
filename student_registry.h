#ifndef STUDENT_REGISTRY_H
#define STUDENT_REGISTRY_H

#define MAX_STUDENTS 10
#define NAME_LEN     100
#define MAJOR_LEN    50
#define DATA_FILE    "students.dat"
//structure sa students ug list sa functions

typedef struct {
    int   id;
    char  name[NAME_LEN];
    char  major[MAJOR_LEN];
    float gpa;
    int   credits;
} Student;


extern Student students[MAX_STUDENTS];
extern int     studentCount;


void addStudent(void);
void displayAllStudents(void);
void searchByID(void);
void findByGPA(void);
void findByMajor(void);


void saveStudentsToFile(const char *filename);
void loadStudentsFromFile(const char *filename);


void clearInputBuffer(void);

#endif 
