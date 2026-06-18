#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    int age;
    float marks;
};

void addStudent() {
    FILE *fp = fopen("students.txt", "a"); // append mode
    if (fp == NULL) {
        printf("Cannot open file\n");
        return;
    }

    struct Student s;
    printf("Enter Roll: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name); // reads full name with spaces
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    // Save to file: roll name age marks
    fprintf(fp, "%d %s %d %.2f\n", s.roll, s.name, s.age, s.marks);
    fclose(fp);
    printf("Student added\n");
}

void displayAll() {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("No records yet\n");
        return;
    }

    struct Student s;
    printf("\nRoll Name Age Marks\n");
    printf("----------------------------------------\n");

    // Read until end of file
    while (fscanf(fp, "%d %[^\n] %d %f", &s.roll, s.name, &s.age, &s.marks) == 4) {
        printf("%-5d %-20s %-4d %.2f\n", s.roll, s.name, s.age, s.marks);
    }
    fclose(fp);
}

void searchStudent() {
    int roll, found = 0;
    printf("Enter Roll to search: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("No records yet\n");
        return;
    }

    struct Student s;
    while (fscanf(fp, "%d %[^\n] %d %f", &s.roll, s.name, &s.age, &s.marks) == 4) {
        if (s.roll == roll) {
            printf("\nFound: Roll=%d, Name=%s, Age=%d, Marks=%.2f\n", s.roll, s.name, s.age, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) printf("Not found\n");
    fclose(fp);
}

void updateStudent() {
    int roll, found = 0;
    printf("Enter Roll to update: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("File error\n");
        return;
    }

    struct Student s;
    while (fscanf(fp, "%d %[^\n] %d %f", &s.roll, s.name, &s.age, &s.marks) == 4) {
        if (s.roll == roll) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);
            found = 1;
        }
        fprintf(temp, "%d %s %d %.2f\n", s.roll, s.name, s.age, s.marks);
    }

    fclose(fp);
    fclose(temp);
    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) printf("Updated\n");
    else printf("Roll not found\n");
}

void deleteStudent() {
    int roll, found = 0;
    printf("Enter Roll to delete: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("File error\n");
        return;
    }

    struct Student s;
    while (fscanf(fp, "%d %[^\n] %d %f", &s.roll, s.name, &s.age, &s.marks) == 4) {
        if (s.roll == roll) {
            found = 1; // skip writing this one
        } else {
            fprintf(temp, "%d %s %d %.2f\n", s.roll, s.name, s.age, s.marks);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) printf("Deleted\n");
    else printf("Roll not found\n");
}

int main() {
    int choice;
    while (1) {
        printf("\n1.Add 2.Display 3.Search 4.Update 5.Delete 6.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) addStudent();
        else if (choice == 2) displayAll();
        else if (choice == 3) searchStudent();
        else if (choice == 4) updateStudent();
        else if (choice == 5) deleteStudent();
        else if (choice == 6) break;
        else printf("Wrong choice\n");
    }
    return 0;
}
