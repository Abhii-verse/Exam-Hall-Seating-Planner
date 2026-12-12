/*
 * EXAM HALL SEATING PLANNER
 * Compile: gcc exam_hall_seating_planner.c -o seating_planner
 * Run:     ./seating_planner
 *
 * In VS Code (Windows):
 *   gcc exam_hall_seating_planner.c -o seating_planner.exe
 *   .\seating_planner.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 5000
#define MAX_ROOMS 50
#define ROLL_LEN 30

typedef struct {
    char rollNo[ROLL_LEN];
    int roomNo;
    int row;
    int seat;
} Student;

typedef struct {
    int rows;
    int columns;
    int capacity;
    int assigned;
} Room;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard extra input */
    }
}

static int readInt(const char *prompt, int min, int max) {
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clearInputBuffer();
            if (value >= min && value <= max) {
                return value;
            }
        } else {
            clearInputBuffer();
        }
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

static void printPlan(const Student students[], int studentCount,
                      const Room rooms[], int roomCount) {
    int i;

    printf("\n================ EXAM HALL SEATING PLAN ================\n");
    printf("%-18s %-10s %-10s %-10s\n",
           "ROLL NUMBER", "ROOM", "ROW", "SEAT");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        printf("%-18s %-10d %-10d %-10d\n",
               students[i].rollNo,
               students[i].roomNo,
               students[i].row,
               students[i].seat);
    }

    printf("\nRoom-wise summary\n");
    printf("%-10s %-12s %-12s %-12s\n",
           "ROOM", "CAPACITY", "ALLOCATED", "AVAILABLE");
    for (i = 0; i < roomCount; i++) {
        printf("%-10d %-12d %-12d %-12d\n",
               i + 1,
               rooms[i].capacity,
               rooms[i].assigned,
               rooms[i].capacity - rooms[i].assigned);
    }
}

static int savePlan(const Student students[], int studentCount,
                    const Room rooms[], int roomCount) {
    FILE *file = fopen("seating_plan.txt", "w");
    int i;

    if (file == NULL) {
        printf("\nError: Could not create seating_plan.txt\n");
        return 0;
    }

    fprintf(file, "EXAM HALL SEATING PLAN\n");
    fprintf(file, "======================\n\n");
    fprintf(file, "%-18s %-10s %-10s %-10s\n",
            "ROLL NUMBER", "ROOM", "ROW", "SEAT");

    for (i = 0; i < studentCount; i++) {
        fprintf(file, "%-18s %-10d %-10d %-10d\n",
                students[i].rollNo,
                students[i].roomNo,
                students[i].row,
                students[i].seat);
    }

    fprintf(file, "\nROOM-WISE SUMMARY\n");
    for (i = 0; i < roomCount; i++) {
        fprintf(file,
                "Room %d: Capacity = %d, Allocated = %d, Available = %d\n",
                i + 1, rooms[i].capacity, rooms[i].assigned,
                rooms[i].capacity - rooms[i].assigned);
    }

    fclose(file);
    printf("\nSeating plan saved successfully to seating_plan.txt\n");
    return 1;
}

int main(void) {
    Student students[MAX_STUDENTS];
    Room rooms[MAX_ROOMS];
    int studentCount, roomCount;
    int totalCapacity = 0;
    int i, j, studentIndex = 0;
    char prompt[100];

    printf("========================================\n");
    printf("       EXAM HALL SEATING PLANNER\n");
    printf("========================================\n");

    studentCount = readInt("\nEnter number of students: ", 1, MAX_STUDENTS);
    roomCount = readInt("Enter number of exam halls: ", 1, MAX_ROOMS);

    /* Read room dimensions and calculate total capacity. */
    for (i = 0; i < roomCount; i++) {
        printf("\n--- Room %d details ---\n", i + 1);

        snprintf(prompt, sizeof(prompt), "Enter number of rows in Room %d: ", i + 1);
        rooms[i].rows = readInt(prompt, 1, 200);

        snprintf(prompt, sizeof(prompt), "Enter seats per row in Room %d: ", i + 1);
        rooms[i].columns = readInt(prompt, 1, 200);

        rooms[i].capacity = rooms[i].rows * rooms[i].columns;
        rooms[i].assigned = 0;
        totalCapacity += rooms[i].capacity;

        printf("Room %d capacity: %d students\n", i + 1, rooms[i].capacity);
    }

    if (totalCapacity < studentCount) {
        printf("\nNot enough seats! Students: %d, Available seats: %d\n",
               studentCount, totalCapacity);
        printf("Increase the room capacity and run the program again.\n");
        return 1;
    }

    /* Read roll numbers and check for duplicates. */
    printf("\nEnter student roll numbers:\n");
    for (i = 0; i < studentCount; i++) {
        int duplicate;

        do {
            duplicate = 0;
            printf("Student %d roll number: ", i + 1);

            if (fgets(students[i].rollNo, sizeof(students[i].rollNo), stdin) == NULL) {
                printf("Input error. Please try again.\n");
                i--;
                break;
            }

            students[i].rollNo[strcspn(students[i].rollNo, "\r\n")] = '\0';

            if (students[i].rollNo[0] == '\0') {
                printf("Roll number cannot be empty.\n");
                duplicate = 1;
                continue;
            }

            for (j = 0; j < i; j++) {
                if (strcmp(students[i].rollNo, students[j].rollNo) == 0) {
                    printf("That roll number has already been entered.\n");
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate);
    }

    /*
     * Allocate students in the order entered.
     * Seats are filled row by row, then the next room is used.
     */
    for (i = 0; i < roomCount && studentIndex < studentCount; i++) {
        int seatNumber;

        for (seatNumber = 0;
             seatNumber < rooms[i].capacity && studentIndex < studentCount;
             seatNumber++) {

            students[studentIndex].roomNo = i + 1;
            students[studentIndex].row = seatNumber / rooms[i].columns + 1;
            students[studentIndex].seat = seatNumber % rooms[i].columns + 1;

            rooms[i].assigned++;
            studentIndex++;
        }
    }

    printPlan(students, studentCount, rooms, roomCount);
    savePlan(students, studentCount, rooms, roomCount);

    printf("\nThank you for using Exam Hall Seating Planner!\n");
    return 0;
}
