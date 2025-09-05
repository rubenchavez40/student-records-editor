// student.h
#ifndef STUDENT_H
#define STUDENT_H

#define MAX_RECORDS 20
#define MAX_STRING 50

// Define the Student structure
typedef struct {
    int number;
    char first[MAX_STRING];
    char last[MAX_STRING];
    int age;
    float gpa;
} Student;

#endif // STUDENT_H
