/*
 * Student Record Management System
 * ---------------------------------
 * Features: Add, View, Search, Update, Delete
 * Storage : Plain file (students.dat) so data persists between runs
 *
 * Author  : Mayank
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define FILENAME "students.dat"
#define NAME_LEN 50
 
typedef struct {
    int roll;
    char name[NAME_LEN];
    float marks;
} Student;
 
/* ---------- Function Prototypes ---------- */
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
int getMenuChoice();
 
int main() {
    int choice;
 
    do {
        choice = getMenuChoice();
 
        switch (choice) {
            case 1: addStudent();    break;
            case 2: viewStudents();  break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("\nExiting... Goodbye!\n"); break;
            default: printf("\nInvalid choice. Try again.\n");
        }
 
    } while (choice != 6);
 
    return 0;
}
 
int getMenuChoice() {
    int choice;
    printf("\n------ STUDENT RECORD MANAGEMENT SYSTEM -------\n");
    printf("1. Add Student\n");
    printf("2. View All Students\n");
    printf("3. Search Student by Roll No\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}
 
void addStudent() {
    FILE *fp = fopen(FILENAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
 
    Student s;
    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);
 
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
 
    printf("\nStudent record added successfully!\n");
}
 
void viewStudents() {
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found. Add a student first.\n");
        return;
    }
 
    Student s;
    int found = 0;
    printf("\n%-10s %-25s %-10s\n", "Roll No", "Name", "Marks");
    printf("--------------------------------------------------\n");
 
    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-10d %-25s %-10.2f\n", s.roll, s.name, s.marks);
        found = 1;
    }
 
    if (!found) printf("No records to display.\n");
 
    fclose(fp);
}
 
void searchStudent() {
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }
 
    int roll, found = 0;
    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);
 
    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.roll == roll) {
            printf("\nRecord Found:\n");
            printf("Roll No: %d\nName: %s\nMarks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
 
    if (!found) printf("\nNo student found with Roll No %d.\n", roll);
 
    fclose(fp);
}
 
void updateStudent() {
    FILE *fp = fopen(FILENAME, "rb+");
    if (fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }
 
    int roll, found = 0;
    printf("\nEnter Roll Number to update: ");
    scanf("%d", &roll);
 
    Student s;
    long pos;
 
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.roll == roll) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);
 
            pos = ftell(fp) - sizeof(Student);
            fseek(fp, pos, SEEK_SET);
            fwrite(&s, sizeof(Student), 1, fp);
 
            found = 1;
            printf("\nRecord updated successfully!\n");
            break;
        }
    }
 
    if (!found) printf("\nNo student found with Roll No %d.\n", roll);
 
    fclose(fp);
}
 
void deleteStudent() {
    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
 
    if (fp == NULL || temp == NULL) {
        printf("\nNo records found.\n");
        return;
    }
 
    int roll, found = 0;
    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &roll);
 
    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.roll != roll) {
            fwrite(&s, sizeof(Student), 1, temp);
        } else {
            found = 1;
        }
    }
 
    fclose(fp);
    fclose(temp);
 
    remove(FILENAME);
    rename("temp.dat", FILENAME);
 
    if (found) printf("\nRecord deleted successfully!\n");
    else printf("\nNo student found with Roll No %d.\n", roll);
}