#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

struct Student {
    char name[MAX_NAME_LENGTH];
    int rollNo;
    float marks[3];
    float percentage;
    char grade[3];
};
struct Student students[MAX_STUDENTS];
int studentCount = 0;
void addStudent();
void calculatePercentageAndGrade(struct Student *s);
void displayAllStudents();
void findStudentsByGrade();
void calculateClassAverage();
void searchStudent();
void displayStudentRank();
int validateMarks(float marks);

int main() {
    int choice;
    
    printf("=== Student Record System ===\n");
    
    do {
        printf("\n1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Find Students by Grade\n");
        printf("4. Calculate Class Average\n");
        printf("5. Search Student\n");
        printf("6. Display Student Rank\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: findStudentsByGrade(); break;
            case 4: calculateClassAverage(); break;
            case 5: searchStudent(); break;
            case 6: displayStudentRank(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 7);
    
    return 0;
}

int validateMarks(float marks){
    return (marks >= 0 && marks <= 100);
}

void calculatePercentageAndGrade(struct Student *s) {
    s->percentage = (s->marks[0] + s->marks[1] + s->marks[2]) / 3.0;
    
    if(s->percentage >= 90) strcpy(s->grade, "A+");
    else if(s->percentage >= 80) strcpy(s->grade, "A");
    else if(s->percentage >= 70) strcpy(s->grade, "B+");
    else if(s->percentage >= 60) strcpy(s->grade, "B");
    else if(s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void addStudent() {
    if(studentCount >= MAX_STUDENTS) {
        printf("Maximum student limit reached!\n");
        return;
    }
    
    struct Student newStudent;
    
    printf("\nEnter student name: ");
    scanf(" %[^\n]", newStudent.name);
    
    printf("Enter roll number: ");
    scanf("%d", &newStudent.rollNo);
    int i;
    for( i = 0; i < 3; i++) {
        do {
            printf("Enter marks for subject %d: ", i+1);
            scanf("%f", &newStudent.marks[i]);
            if(!validateMarks(newStudent.marks[i])) {
                printf("Invalid marks! Please enter between 0-100.\n");
            }
        } while(!validateMarks(newStudent.marks[i]));
    }
    
    calculatePercentageAndGrade(&newStudent);
    students[studentCount++] = newStudent;
    
    printf("Student added successfully!\n");
}

void displayAllStudents() {
    if(studentCount == 0) {
        printf("No students found!\n");
        return;
    }
    
    printf("\n%-20s %-10s %-8s %-8s %-8s %-12s %-6s\n", 
           "Name", "Roll No", "Sub1", "Sub2", "Sub3", "Percentage", "Grade");
    printf("--------------------------------------------------------------------------------\n");
    int i;
    for( i = 0; i < studentCount; i++) {
        printf("%-20s %-10d %-8.2f %-8.2f %-8.2f %-12.2f %-6s\n",
               students[i].name, students[i].rollNo,
               students[i].marks[0], students[i].marks[1], students[i].marks[2],
               students[i].percentage, students[i].grade);
    }
}

void findStudentsByGrade() {
    char searchGrade[3];
    int found = 0;
    
    printf("Enter grade to search (A+, A, B+, B, C, F): ");
    scanf("%s", searchGrade);
    
    printf("\nStudents with grade %s:\n", searchGrade);
    printf("%-20s %-10s %-12s\n", "Name", "Roll No", "Percentage");
    printf("----------------------------------------\n");
    int i;
    for( i = 0; i < studentCount; i++) {
        if(strcmp(students[i].grade, searchGrade) == 0) {
            printf("%-20s %-10d %-12.2f\n", 
                   students[i].name, students[i].rollNo, students[i].percentage);
            found = 1;
        }
    }
    
    if(!found) {
        printf("No students found with grade %s\n", searchGrade);
    }
}

void calculateClassAverage() {
    if(studentCount == 0) {
        printf("No students found!\n");
        return;
    }
    int i;
    float total = 0;
    for( i = 0; i < studentCount; i++) {
        total += students[i].percentage;
    }
    float classAverage = total / studentCount;
    
    printf("\nClass Average: %.2f\n", classAverage);
    
    printf("\nStudents above average:\n");
    printf("%-20s %-10s %-12s\n", "Name", "Roll No", "Percentage");
    printf("----------------------------------------\n");
    for(i = 0; i < studentCount; i++) {
        if(students[i].percentage > classAverage) {
            printf("%-20s %-10d %-12.2f\n", 
                   students[i].name, students[i].rollNo, students[i].percentage);
        }
    }
    
    printf("\nStudents below average:\n");
    printf("%-20s %-10s %-12s\n", "Name", "Roll No", "Percentage");
    printf("----------------------------------------\n");
    for( i = 0; i < studentCount; i++) {
        if(students[i].percentage < classAverage) {
            printf("%-20s %-10d %-12.2f\n", 
                   students[i].name, students[i].rollNo, students[i].percentage);
        }
    }
}

void searchStudent() {
    int choice, found = 0;
    char searchName[MAX_NAME_LENGTH];
    int searchRollNo;
    int i;
    printf("\nSearch by:\n");
    printf("1. Roll Number\n");
    printf("2. Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    
    if(choice == 1) {
        printf("Enter roll number: ");
        scanf("%d", &searchRollNo);
        int i;
        for( i = 0; i < studentCount; i++) {
            if(students[i].rollNo == searchRollNo) {
                printf("\nStudent Found:\n");
                printf("Name: %s\n", students[i].name);
                printf("Roll No: %d\n", students[i].rollNo);
                printf("Marks: %.2f, %.2f, %.2f\n", 
                       students[i].marks[0], students[i].marks[1], students[i].marks[2]);
                printf("Percentage: %.2f\n", students[i].percentage);
                printf("Grade: %s\n", students[i].grade);
                found = 1;
                break;
            }
        }
    } else if(choice == 2) {
        printf("Enter name: ");
        scanf(" %[^\n]", searchName);
        
        for( i = 0; i < studentCount; i++) {
            if(strcmp(students[i].name, searchName) == 0) {
                printf("\nStudent Found:\n");
                printf("Name: %s\n", students[i].name);
                printf("Roll No: %d\n", students[i].rollNo);
                printf("Marks: %.2f, %.2f, %.2f\n", 
                       students[i].marks[0], students[i].marks[1], students[i].marks[2]);
                printf("Percentage: %.2f\n", students[i].percentage);
                printf("Grade: %s\n", students[i].grade);
                found = 1;
                break;
            }
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }
    
    if(!found) {
        printf("Student not found!\n");
    }
}

void displayStudentRank() {
    if(studentCount == 0) {
        printf("No students found!\n");
        return;
    }
    int i,j;
    struct Student tempStudents[MAX_STUDENTS];
    for( i = 0; i < studentCount; i++) {
        tempStudents[i] = students[i];
    }
    for( i = 0; i < studentCount - 1; i++) {
        for( j = 0; j < studentCount - i - 1; j++) {
            if(tempStudents[j].percentage < tempStudents[j+1].percentage) {
                struct Student temp = tempStudents[j];
                tempStudents[j] = tempStudents[j+1];
                tempStudents[j+1] = temp;
            }
        }
    }
    printf("\nStudent Rank List:\n");
    printf("%-6s %-20s %-10s %-12s %-6s\n", 
           "Rank", "Name", "Roll No", "Percentage", "Grade");
    printf("_________________________________________________\n");
    for( i = 0; i < studentCount; i++) {
        printf("%-6d %-20s %-10d %-12.2f %-6s\n", 
               i+1, tempStudents[i].name, tempStudents[i].rollNo, 
               tempStudents[i].percentage, tempStudents[i].grade);
    }
}
