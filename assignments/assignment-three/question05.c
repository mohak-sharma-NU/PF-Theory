#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
WHY DYNAMIC ALLOCATION?
-----------------------
Instead of allocating a fixed 2D array like char lines[100][100],
we use dynamic allocation so memory grows EXACTLY based on how many
lines the user adds, and how long each line is.

This avoids wasting RAM and allows unlimited number/size of lines.
This is why editors (like Notepad) store text as dynamic arrays of char*.
*/


void printAllLines(char **lines, int numLines) {
    printf("\n--- TEXT BUFFER ---\n");
    for (int i = 0; i < numLines; i++) {
        printf("%d: %s\n", i, lines[i]);
    }
}

int insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text) {
    if (index < 0 || index > *numLines) {
        printf("ERROR: Invalid index.\n");
        return 0;
    }

    if (*numLines >= *capacity) {
        *capacity *= 2;
        char **temp = realloc(*lines, (*capacity) * sizeof(char*));
        if (!temp) {
            printf("ERROR: realloc failed while growing.\n");
            return 0;
        }
        *lines = temp;
    }

    for (int i = *numLines; i > index; i--) {
        (*lines)[i] = (*lines)[i - 1];
    }

    (*lines)[index] = malloc(strlen(text) + 1);
    if (!(*lines)[index]) {
        printf("ERROR: malloc failed for new line.\n");
        return 0;
    }
    strcpy((*lines)[index], text);

    (*numLines)++;
    return 1;
}

int deleteLine(char **lines, int *numLines, int index) {
    if (index < 0 || index >= *numLines) {
        printf("ERROR: Invalid index.\n");
        return 0;
    }

    free(lines[index]);

    memmove(&lines[index], &lines[index + 1],
            (*numLines - index - 1) * sizeof(char*));

    (*numLines)--;
    return 1;
}

int shrinkToFit(char ***lines, int numLines, int *capacity) {
    char **temp = realloc(*lines, numLines * sizeof(char*));

    if (!temp && numLines > 0) {
        printf("WARNING: shrink realloc failed. Keeping old capacity.\n");
        return 0;
    }

    *lines = temp;
    *capacity = numLines;
    printf("Memory shrunk. New capacity = %d\n", *capacity);
    return 1;
}

int saveToFile(char **lines, int numLines, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("ERROR: Cannot open file for writing.\n");
        return 0;
    }

    for (int i = 0; i < numLines; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }
    fclose(fp);
    return 1;
}

int loadFromFile(char ***lines, int *numLines, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0; 

    char buffer[2048];

    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (*numLines >= *capacity) {
            *capacity *= 2;
            char **temp = realloc(*lines, (*capacity) * sizeof(char*));
            if (!temp) {
                printf("ERROR: realloc failed while loading file.\n");
                fclose(fp);
                return 0;
            }
            *lines = temp;
        }

        (*lines)[*numLines] = malloc(strlen(buffer) + 1);
        if (!(*lines)[*numLines]) {
            printf("ERROR: malloc failed while loading.\n");
            fclose(fp);
            return 0;
        }

        strcpy((*lines)[*numLines], buffer);
        (*numLines)++;
    }

    fclose(fp);
    return 1;
}

void freeAll(char **lines, int numLines) {
    for (int i = 0; i < numLines; i++) {
        free(lines[i]);
    }
    free(lines);
}

char *readLongLine(void) {
    int size = 128;
    int len = 0;

    char *buffer = malloc(size);
    if (!buffer) {
        printf("ERROR: malloc failed for input buffer.\n");
        return NULL;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        buffer[len++] = c;

        if (len >= size - 1) {
            size *= 2;
            char *temp = realloc(buffer, size);
            if (!temp) {
                printf("ERROR: realloc failed while reading input.\n");
                free(buffer);
                return NULL;
            }
            buffer = temp;
        }
    }

    buffer[len] = '\0';
    return buffer;
}

int main() {
    int capacity = 2;     
    int numLines = 0;

    char **lines = malloc(capacity * sizeof(char*));
    if (!lines) {
        fprintf(stderr, "ERROR: Initial malloc failed.\n");
        return 1;
    }

    loadFromFile(&lines, &numLines, &capacity, "notes.txt");

    int choice, index;
    char *text;

    while (1) {
        printf("\n--- TEXT EDITOR MENU ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print All Lines\n");
        printf("4. Shrink To Fit\n");
        printf("5. Save & Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // clear leftover newline

        if (choice == 1) {
            printf("Enter index (0-based): ");
            if (scanf("%d", &index) != 1) {
                printf("Invalid input.\n");
                while (getchar() != '\n');
                continue;
            }
            while (getchar() != '\n');

            printf("Enter text: ");
            text = readLongLine();
            if (!text) continue;

            insertLine(&lines, &numLines, &capacity, index, text);
            free(text); // temporary buffer freed, stored copy remains in array
        }

        else if (choice == 2) {
            printf("Enter index to delete: ");
            if (scanf("%d", &index) != 1) {
                printf("Invalid input.\n");
                while (getchar() != '\n');
                continue;
            }
            while (getchar() != '\n');

            deleteLine(lines, &numLines, index);
        }

        else if (choice == 3) {
            printAllLines(lines, numLines);
        }

        else if (choice == 4) {
            shrinkToFit(&lines, numLines, &capacity);
        }

        else if (choice == 5) {
            shrinkToFit(&lines, numLines, &capacity);
            saveToFile(lines, numLines, "notes.txt");
            freeAll(lines, numLines);
            printf("Saved. Exiting.\n");
            return 0;
        }

        else {
            printf("Invalid choice!\n");
        }
    }
}
