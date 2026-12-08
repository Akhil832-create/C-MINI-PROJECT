/*
 * Course Feedback Collector
 * Features:
 *   1. Add feedback (course name + rating 1-5)
 *   2. View all feedback
 *   3. Search feedback by course name
 * Data is saved in "feedback.txt" so it persists between runs.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME 50
#define FILE_NAME "feedback.txt"

typedef struct {
    char course[MAX_NAME];
    int rating;
} Feedback;

/* ---------- helpers ---------- */

/* Read a line safely and remove the trailing newline */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

/* Read an integer safely; returns -1 if input is not a number */
int readInt(void) {
    char buf[32];
    char *end;
    readLine(buf, sizeof(buf));
    long val = strtol(buf, &end, 10);
    if (end == buf || *end != '\0') return -1;
    return (int)val;
}

/* Case-insensitive check: does 'text' contain 'word'? */
int containsIgnoreCase(const char *text, const char *word) {
    size_t tl = strlen(text), wl = strlen(word);
    if (wl == 0) return 0;
    for (size_t i = 0; i + wl <= tl; i++) {
        size_t j = 0;
        while (j < wl && tolower((unsigned char)text[i + j]) ==
                         tolower((unsigned char)word[j])) {
            j++;
        }
        if (j == wl) return 1;
    }
    return 0;
}

void printStars(int rating) {
    for (int i = 0; i < 5; i++) printf(i < rating ? "*" : "-");
}

void printRow(int no, const Feedback *f) {
    printf("%-4d %-30s %d/5  ", no, f->course, f->rating);
    printStars(f->rating);
    printf("\n");
}

void printHeader(void) {
    printf("\n%-4s %-30s %-6s %s\n", "No.", "Course", "Rating", "Stars");
    printf("---------------------------------------------------------\n");
}

/* ---------- features ---------- */

void addFeedback(void) {
    Feedback f;

    printf("\n--- Add Feedback ---\n");
    printf("Course name: ");
    readLine(f.course, MAX_NAME);

    if (strlen(f.course) == 0) {
        printf("Course name cannot be empty.\n");
        return;
    }

    printf("Rating (1-5): ");
    f.rating = readInt();

    if (f.rating < 1 || f.rating > 5) {
        printf("Invalid rating. Please enter a number from 1 to 5.\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error: could not open file for writing.\n");
        return;
    }
    fprintf(fp, "%s|%d\n", f.course, f.rating);
    fclose(fp);

    printf("Feedback saved!\n");
}

void viewAllFeedback(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("\nNo feedback found yet.\n");
        return;
    }

    char line[128];
    int count = 0;
    int total = 0;

    printf("\n--- All Feedback ---");
    printHeader();

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *sep = strrchr(line, '|');
        if (sep == NULL) continue;

        *sep = '\0';
        Feedback f;
        strncpy(f.course, line, MAX_NAME - 1);
        f.course[MAX_NAME - 1] = '\0';
        f.rating = atoi(sep + 1);

        count++;
        total += f.rating;
        printRow(count, &f);
    }
    fclose(fp);

    if (count == 0) {
        printf("(no entries)\n");
    } else {
        printf("---------------------------------------------------------\n");
        printf("Total entries: %d | Overall average rating: %.2f\n",
               count, (double)total / count);
    }
}

void searchFeedback(void) {
    char key[MAX_NAME];

    printf("\n--- Search Feedback ---\n");
    printf("Enter course name to search: ");
    readLine(key, MAX_NAME);

    if (strlen(key) == 0) {
        printf("Search text cannot be empty.\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("No feedback found yet.\n");
        return;
    }

    char line[128];
    int found = 0;
    int total = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *sep = strrchr(line, '|');
        if (sep == NULL) continue;

        *sep = '\0';
        Feedback f;
        strncpy(f.course, line, MAX_NAME - 1);
        f.course[MAX_NAME - 1] = '\0';
        f.rating = atoi(sep + 1);

        if (containsIgnoreCase(f.course, key)) {
            if (found == 0) printHeader();
            found++;
            total += f.rating;
            printRow(found, &f);
        }
    }
    fclose(fp);

    if (found == 0) {
        printf("No feedback found for \"%s\".\n", key);
    } else {
        printf("---------------------------------------------------------\n");
        printf("Matches: %d | Average rating: %.2f\n",
               found, (double)total / found);
    }
}

/* ---------- main ---------- */

int main(void) {
    int choice;

    do {
        printf("\n=========================================\n");
        printf("       COURSE FEEDBACK COLLECTOR\n");
        printf("=========================================\n");
        printf("1. Add feedback\n");
        printf("2. View all feedback\n");
        printf("3. Search feedback by course name\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        choice = readInt();

        switch (choice) {
            case 1: addFeedback();     break;
            case 2: viewAllFeedback(); break;
            case 3: searchFeedback();  break;
            case 4: printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Please enter 1-4.\n");
        }
    } while (choice != 4);

    return 0;
}
