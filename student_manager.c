#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"
#define NAME_LEN 50

typedef struct {
    int roll;
    char name[NAME_LEN];
    float marks;
} Student;

static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void add_student(void) {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        perror("Error opening file");
        return;
    }

    Student s;
    printf("Enter Roll Number: ");
    if (scanf("%d", &s.roll) != 1) {
        printf("Invalid roll number.\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    printf("Enter Name: ");
    if (!fgets(s.name, NAME_LEN, stdin)) {
        printf("Invalid name.\n");
        fclose(fp);
        return;
    }
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter Marks (0-100): ");
    if (scanf("%f", &s.marks) != 1 || s.marks < 0.0f || s.marks > 100.0f) {
        printf("Invalid marks.\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
        printf("Student record saved.\n");
    } else {
        printf("Failed to write record.\n");
    }

    fclose(fp);
}

static void view_all_students(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No records found yet.\n");
        return;
    }

    Student s;
    int count = 0;
    float total = 0.0f;

    printf("\n%-10s %-25s %-10s\n", "Roll", "Name", "Marks");
    printf("----------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-25s %-10.2f\n", s.roll, s.name, s.marks);
        total += s.marks;
        count++;
    }

    printf("----------------------------------------------\n");
    if (count > 0) {
        printf("Total Students: %d | Average Marks: %.2f\n", count, total / (float)count);
    } else {
        printf("File is empty.\n");
    }

    fclose(fp);
}

static void search_student(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No records found yet.\n");
        return;
    }

    int target_roll;
    printf("Enter Roll Number to search: ");
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid input.\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    Student s;
    int found = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == target_roll) {
            printf("Found -> Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with roll %d not found.\n", target_roll);
    }

    fclose(fp);
}

int main(void) {
    int choice;

    while (1) {
        printf("\n=== Student Record Manager ===\n");
        printf("1. Add Student\n");
        printf("2. View All & Average\n");
        printf("3. Search by Roll Number\n");
        printf("4. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number (1-4).\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                view_all_students();
                break;
            case 3:
                search_student();
                break;
            case 4:
                printf("Exiting.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}
