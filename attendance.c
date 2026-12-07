#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    int id;
    char name[50];
    int present;
    int total;
};

struct Student students[MAX];
int count = 0;

void addStudent() {
    if (count >= MAX) {
        printf("Student limit reached!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &students[count].id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", students[count].name);

    students[count].present = 0;
    students[count].total = 0;

    count++;

    printf("Student added successfully!\n");
}

void markAttendance() {
    char choice;

    if (count == 0) {
        printf("No students available!\n");
        return;
    }

    printf("\nMark Attendance:\n");

    for (int i = 0; i < count; i++) {
        printf("%s (ID: %d) - Present (P) / Absent (A): ",
               students[i].name, students[i].id);

        scanf(" %c", &choice);

        if (choice == 'P' || choice == 'p') {
            students[i].present++;
            students[i].total++;
        }
        else if (choice == 'A' || choice == 'a') {
            students[i].total++;
        }
        else {
            printf("Invalid choice! Enter P or A.\n");
            i--;
        }
    }

    printf("\nAttendance marked successfully!\n");
}

void displayAttendance() {
    if (count == 0) {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- Attendance Details ---\n");
    printf("ID\tName\t\tPresent\tTotal\n");

    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t\t%d\t%d\n",
               students[i].id,
               students[i].name,
               students[i].present,
               students[i].total);
    }
}

void calculatePercentage() {
    if (count == 0) {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- Attendance Percentage ---\n");

    for (int i = 0; i < count; i++) {
        float percentage = 0;

        if (students[i].total > 0) {
            percentage = (float)students[i].present /
                         students[i].total * 100;
        }

        printf("%s: %.2f%%\n",
               students[i].name, percentage);
    }
}
void lowAttendance() {
    printf("\n--- Students Below 75%% Attendance ---\n");
    for (int i = 0; i < count; i++) {
        float percentage = 0;
        if (students[i].total > 0) {
            percentage = (float)students[i].present / students[i].total * 100;
        }
        if (percentage < 75) {
            printf("%s: %.2f%%\n", students[i].name, percentage);
        }
    }
}


int main() {
    int choice;

    do {
        printf("\n===== STUDENT ATTENDANCE MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student Details\n");
        printf("2. Mark Attendance\n");
        printf("3. Display Attendance Details\n");
        printf("4. Calculate Attendance Percentage\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                markAttendance();
                break;

            case 3:
                displayAttendance();
                break;

            case 4:
                calculatePercentage();
                break;

            case 5:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}