#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#define MAX_STUDENTS 200

struct studentInfo {
    char firstName[20];
    char lastName[20];
    int rollNumber;
    int age;
    float GPA;
    int courseId;
} std[MAX_STUDENTS];

void logo();
void adminLogin();
void addStudent();
void searchByRollNumber();
void deleteStudent();
void updateStudent();
void viewStudent();
void exitFromFile();
int isRollNumberUnique(int roll);
void displayCourseMenu();
const char* getCourseName(int id);

int main() {
    logo();
    adminLogin();
    int task;
    while (1) {
        printf("\n\n\n\t\t\t==============================================");
        printf("\n\t\t\t|               MENU GIVEN                   |");
        printf("\n\t\t\t==============================================\n\n\n");
        printf("\t\t\t1. Add Student's Record\n");
        printf("\t\t\t2. Update Student's Record\n");
        printf("\t\t\t3. Search Student's Record\n");
        printf("\t\t\t4. View Student's Record\n");
        printf("\t\t\t5. Delete Student's Record\n");
        printf("\t\t\t6. Exit Student's Record\n");
        printf("\n\t\t\tEnter the choice: ");
        scanf("%d", &task);

        switch (task) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: searchByRollNumber(); break;
            case 4: viewStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exitFromFile(); break;
            default: printf("\n\t\tInvalid choice. Please choose between 1 and 6.\n");
        }
    }
}

int isRollNumberUnique(int roll) {
    FILE *file = fopen("student.txt", "r");
    if (!file) return 1;
    int r, age, cid;
    float gpa;
    char fname[20], lname[20];
    while (fscanf(file, "%s %s %d %d %f %d", fname, lname, &r, &age, &gpa, &cid) != EOF) {
        if (r == roll) {
            fclose(file);
            return 0;
        }
    }
    fclose(file);
    return 1;
}

void displayCourseMenu() {
    printf("\t\t\tSelect Course:\n");
    printf("\t\t\t1. BIT\n");
    printf("\t\t\t2. BHM\n");
    printf("\t\t\t3. BBA\n");
    printf("\t\t\t4. BE Computer\n");
}

const char* getCourseName(int id) {
    switch(id) {
        case 1: return "BIT";
        case 2: return "BHM";
        case 3: return "BBA";
        case 4: return "BE Computer";
        default: return "Unknown";
    }
}

void addStudent() {
    system("cls");
    printf("\n\n\t\t\t======== ADD STUDENT ========\n");
    int n, i;
    FILE *fa = fopen("student.txt", "a+");
    printf("\n\t\t\tEnter number of students to add: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\n\t\t\t--- Student %d ---\n", i + 1);
        printf("\t\t\tFirst Name: ");
        scanf("%s", std[i].firstName);
        printf("\t\t\tLast Name: ");
        scanf("%s", std[i].lastName);

        do {
            printf("\t\t\tRoll Number (unique & positive): ");
            scanf("%d", &std[i].rollNumber);
            if (std[i].rollNumber <= 0)
                printf("\t\t\tInvalid: must be positive.\n");
            else if (!isRollNumberUnique(std[i].rollNumber))
                printf("\t\t\tInvalid: already exists.\n");
        } while (std[i].rollNumber <= 0 || !isRollNumberUnique(std[i].rollNumber));

        printf("\t\t\tAge: ");
        scanf("%d", &std[i].age);

        int attempts = 0;
        const int maxAttempts = 5;
        while (1) {
            printf("\t\t\tGPA (0.0 - 4.0): ");
            scanf("%f", &std[i].GPA);
            if (std[i].GPA >= 0.0 && std[i].GPA <= 4.0)
                break;
            printf("\t\t\tInvalid GPA. Must be between 0.0 and 4.0.\n");
            attempts++;
            if (attempts >= maxAttempts) {
                printf("\t\t\tToo many invalid attempts. Aborting student entry.\n");
                return;
            }
        }

        displayCourseMenu();
        do {
            printf("\t\t\tEnter Course ID (1-4): ");
            scanf("%d", &std[i].courseId);
            if (std[i].courseId < 1 || std[i].courseId > 4)
                printf("\t\t\tInvalid Course ID.\n");
        } while (std[i].courseId < 1 || std[i].courseId > 4);

        fprintf(fa, "%s %s %d %d %.2f %d\n", std[i].firstName, std[i].lastName, std[i].rollNumber, std[i].age, std[i].GPA, std[i].courseId);
    }
    fclose(fa);
    printf("\n\t\t\tStudent(s) added successfully. Press any key...");
    getch();
}

void viewStudent() {
    system("cls");
    FILE *fv = fopen("student.txt", "r");
    if (!fv) {
        printf("\n\t\tNo data to display.\n");
        return;
    }
    int i = 0;
    printf("\n\t%-15s %-15s %-10s %-5s %-5s %-15s\n", "First Name", "Last Name", "Roll No", "Age", "GPA", "Course");
    printf("\t----------------------------------------------------------------------------\n");
    while (fscanf(fv, "%s %s %d %d %f %d", std[i].firstName, std[i].lastName, &std[i].rollNumber, &std[i].age, &std[i].GPA, &std[i].courseId) != EOF) {
        printf("\t%-15s %-15s %-10d %-5d %-5.2f %-15s\n", std[i].firstName, std[i].lastName, std[i].rollNumber, std[i].age, std[i].GPA, getCourseName(std[i].courseId));
        i++;
    }
    fclose(fv);
    printf("\n\t\tPress any key to continue...");
    getch();
}

void deleteStudent() {
    FILE *fd = fopen("student.txt", "r");
    FILE *fd1 = fopen("temp.txt", "w");
    if (!fd || !fd1) {
        printf("\n\t\tError opening file.\n");
        return;
    }
    int roll, found = 0;
    printf("\n\t\tEnter roll number to delete: ");
    scanf("%d", &roll);
    while (fscanf(fd, "%s %s %d %d %f %d", std[0].firstName, std[0].lastName, &std[0].rollNumber, &std[0].age, &std[0].GPA, &std[0].courseId) != EOF) {
        if (roll != std[0].rollNumber) {
            fprintf(fd1, "%s %s %d %d %.2f %d\n", std[0].firstName, std[0].lastName, std[0].rollNumber, std[0].age, std[0].GPA, std[0].courseId);
        } else {
            found = 1;
        }
    }
    fclose(fd);
    fclose(fd1);
    remove("student.txt");
    rename("temp.txt", "student.txt");
    if (found)
        printf("\n\t\tRecord deleted successfully.\n");
    else
        printf("\n\t\tStudent not found.\n");
    printf("\t\tPress any key to continue...");
    getch();
}

void searchByRollNumber() {
    FILE *fs = fopen("student.txt", "r");
    if (!fs) {
        printf("\n\t\tFile not found.\n");
        return;
    }
    int roll, found = 0;
    printf("\n\t\tEnter roll number to search: ");
    scanf("%d", &roll);
    while (fscanf(fs, "%s %s %d %d %f %d", std[0].firstName, std[0].lastName, &std[0].rollNumber, &std[0].age, &std[0].GPA, &std[0].courseId) != EOF) {
        if (roll == std[0].rollNumber) {
            printf("\n\t\t--- Student Found ---\n");
            printf("\t\tFirst Name: %s\n", std[0].firstName);
            printf("\t\tLast Name: %s\n", std[0].lastName);
            printf("\t\tRoll Number: %d\n", std[0].rollNumber);
            printf("\t\tAge: %d\n", std[0].age);
            printf("\t\tGPA: %.2f\n", std[0].GPA);
            printf("\t\tCourse: %s\n", getCourseName(std[0].courseId));
            found = 1;
            break;
        }
    }
    fclose(fs);
    if (!found)
        printf("\n\t\tStudent not found.\n");
    printf("\n\t\tPress any key to continue...");
    getch();
}

void updateStudent() {
    FILE *fp = fopen("student.txt", "r");
    if (!fp) {
        printf("\n\t\tFile not found.\n");
        return;
    }
    int count = 0, i, roll, found = 0;
    while (fscanf(fp, "%s %s %d %d %f %d", std[count].firstName, std[count].lastName, &std[count].rollNumber, &std[count].age, &std[count].GPA, &std[count].courseId) != EOF) {
        count++;
    }
    fclose(fp);
    printf("\n\t\tEnter roll number to update: ");
    scanf("%d", &roll);
    for (i = 0; i < count; i++) {
        if (std[i].rollNumber == roll) {
            found = 1;
            printf("\n\t\t--- What to update? ---\n");
            printf("\t\t1. First Name\n\t\t2. Last Name\n\t\t3. Age\n\t\t4. GPA\n\t\t5. Course ID\n");
            int ch;
            scanf("%d", &ch);
            switch (ch) {
                case 1:
                    printf("\t\tNew First Name: ");
                    scanf("%s", std[i].firstName);
                    break;
                case 2:
                    printf("\t\tNew Last Name: ");
                    scanf("%s", std[i].lastName);
                    break;
                case 3:
                    printf("\t\tNew Age: ");
                    scanf("%d", &std[i].age);
                    break;
                case 4:
                    do {
                        printf("\t\tNew GPA (0.0 - 4.0): ");
                        scanf("%f", &std[i].GPA);
                    } while (std[i].GPA < 0.0 || std[i].GPA > 4.0);
                    break;
                case 5:
                    displayCourseMenu();
                    do {
                        printf("\t\tNew Course ID (1-4): ");
                        scanf("%d", &std[i].courseId);
                    } while (std[i].courseId < 1 || std[i].courseId > 4);
                    break;
                default:
                    printf("\t\tInvalid choice.\n");
                    return;
            }
            break;
        }
    }
    if (!found) {
        printf("\n\t\tStudent not found.\n");
        return;
    }
    FILE *fw = fopen("student.txt", "w");
    for (i = 0; i < count; i++) {
        fprintf(fw, "%s %s %d %d %.2f %d\n", std[i].firstName, std[i].lastName, std[i].rollNumber, std[i].age, std[i].GPA, std[i].courseId);
    }
    fclose(fw);
    printf("\n\t\tRecord updated successfully.\n");
    printf("\t\tPress any key to continue...");
    getch();
}

void exitFromFile() {
    printf("\n\t\tExiting the program...\n");
    exit(0);
}

void logo() {
    printf("\n\n\t\t***********************************************\n");
    printf("\t\t*     Welcome to Student Management System    *\n");
    printf("\t\t***********************************************\n");
    printf("\n\t\tPress any key to continue...");
    getch();
}

void adminLogin() {
    char username[20], password[20], ch;
    int i = 0;
    system("cls");
    printf("\n\n\t\t\t========= ADMIN LOGIN =========\n");
    printf("\t\t\tUsername: ");
    fflush(stdin);
    gets(username);
    printf("\t\t\tPassword: ");
    while ((ch = getch()) != 13) {
        if (ch == 8 && i > 0) {
            i--;
            printf("\b \b");
        } else {
            password[i++] = ch;
            printf("*");
        }
    }
    password[i] = '\0';
    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("\n\n\t\tLogin successful!");
        Sleep(1000);
        system("cls");
    } else {
        printf("\n\n\t\tInvalid credentials. Try again.");
        getch();
        adminLogin();
    }
}
 