#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILENAME "members.dat"

typedef struct {
    int studentID;             
    char fullName[100];
    char batch[32];            
    char membershipType[16];   
    char registrationDate[11]; 
    char dob[11];              
    char interest[16];         
} Student;

Student *students = NULL;
size_t studentCount = 0;
size_t studentCapacity = 0;

void ensureCapacity() {
    if (studentCount >= studentCapacity) {
        size_t newCap = studentCapacity == 0 ? 8 : studentCapacity * 2;
        Student *tmp = realloc(students, newCap * sizeof(Student));
        if (!tmp) {
            fprintf(stderr, "Memory allocation failed. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        students = tmp;
        studentCapacity = newCap;
    }
}

char *readLine(char *buffer, size_t size) {
    if (!fgets(buffer, (int)size, stdin)) return NULL;
    size_t len = strlen(buffer);
    if (len && buffer[len-1] == '\n') buffer[len-1] = '\0';
    return buffer;
}

int findStudentIndexByID(int id) {
    for (size_t i = 0; i < studentCount; ++i) {
        if (students[i].studentID == id) return (int)i;
    }
    return -1;
}

void pauseAndClear() {
    printf("\nPress Enter to continue...");
    getchar();
}

int loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    rewind(fp);
    if (filesize <= 0) {
        fclose(fp);
        return 0;
    }
    size_t count = (size_t)(filesize / sizeof(Student));
    students = malloc(count * sizeof(Student));
    if (!students) {
        fprintf(stderr, "Memory allocation failed while loading database.\n");
        fclose(fp);
        return -1;
    }
    size_t read = fread(students, sizeof(Student), count, fp);
    if (read != count) {
        fprintf(stderr, "Warning: read fewer records than expected (read %zu expected %zu).\n", read, count);
        count = read;
    }
    studentCount = count;
    studentCapacity = count ? count : 8;
    if (studentCapacity < 8) studentCapacity = 8;
    if (studentCapacity != count) {
        Student *tmp = realloc(students, studentCapacity * sizeof(Student));
        if (tmp) students = tmp; 
    }
    fclose(fp);
    return 0;
}

int saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open %s for writing.\n", filename);
        return -1;
    }
    if (studentCount > 0) {
        size_t written = fwrite(students, sizeof(Student), studentCount, fp);
        if (written != studentCount) {
            fprintf(stderr, "Error: failed to write all records to file. Written %zu out of %zu.\n", written, studentCount);
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    return 0;
}

int addStudentToFile(const Student *s, const char *filename) {
    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        fprintf(stderr, "Error: could not open %s to append.\n", filename);
        return -1;
    }
    size_t written = fwrite(s, sizeof(Student), 1, fp);
    if (written != 1) {
        fprintf(stderr, "Error: failed to append record to file.\n");
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return 0;
}

int addStudent(Student s, const char *filename) {
    if (findStudentIndexByID(s.studentID) != -1) {
        printf("Error: Student ID %d already exists.\n", s.studentID);
        return -1;
    }
    ensureCapacity();
    students[studentCount++] = s;
    if (addStudentToFile(&s, filename) != 0) {
        studentCount--;
        return -1;
    }
    return 0;
}

int updateStudent(int studentID, const char *filename) {
    int idx = findStudentIndexByID(studentID);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", studentID);
        return -1;
    }
    printf("Updating student: %d - %s\n", students[idx].studentID, students[idx].fullName);
    printf("Current batch: %s\n", students[idx].batch);
    printf("Current membership type: %s\n", students[idx].membershipType);
    char buffer[128];
    printf("Enter new batch (CS/SE/Cyber Security/AI) or press Enter to keep: ");
    readLine(buffer, sizeof(buffer));
    if (strlen(buffer) > 0) strncpy(students[idx].batch, buffer, sizeof(students[idx].batch)-1);
    printf("Enter new membership type (IEEE/ACM) or press Enter to keep: ");
    readLine(buffer, sizeof(buffer));
    if (strlen(buffer) > 0) strncpy(students[idx].membershipType, buffer, sizeof(students[idx].membershipType)-1);
    if (saveDatabase(filename) != 0) {
        fprintf(stderr, "Error: unable to save database after update.\n");
        return -1;
    }
    printf("Update successful.\n");
    return 0;
}

int deleteStudent(int studentID, const char *filename) {
    int idx = findStudentIndexByID(studentID);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", studentID);
        return -1;
    }
    for (size_t i = idx; i + 1 < studentCount; ++i) students[i] = students[i+1];
    studentCount--;
    if (studentCount * 4 <= studentCapacity && studentCapacity > 8) {
        size_t newCap = studentCapacity / 2;
        Student *tmp = realloc(students, newCap * sizeof(Student));
        if (tmp) { students = tmp; studentCapacity = newCap; }
    }
    if (saveDatabase(filename) != 0) {
        fprintf(stderr, "Error: unable to save database after deletion.\n");
        return -1;
    }
    printf("Deletion successful.\n");
    return 0;
}

void listAllStudents() {
    if (studentCount == 0) { printf("No student records found.\n"); return; }
    printf("\nAll Student Records (Total: %zu)\n", studentCount);
    printf("--------------------------------------------------------------------------\n");
    for (size_t i = 0; i < studentCount; ++i) {
        Student *s = &students[i];
        printf("ID: %d | Name: %s | Batch: %s | Mem: %s | Reg: %s | DOB: %s | Interest: %s\n",
               s->studentID, s->fullName, s->batch, s->membershipType, s->registrationDate, s->dob, s->interest);
    }
    printf("--------------------------------------------------------------------------\n");
}

void reportBatch(const char *batchName, const char *membership) {
    int found = 0;
    printf("\nReport for Batch='%s' Membership='%s'\n", batchName, membership);
    printf("--------------------------------------------------------------------------\n");
    for (size_t i = 0; i < studentCount; ++i) {
        Student *s = &students[i];
        if (strcasecmp(s->batch, batchName) == 0) {
            if (membership == NULL || strlen(membership) == 0) {
                printf("ID: %d | %s | Mem: %s | Interest: %s\n", s->studentID, s->fullName, s->membershipType, s->interest);
                found = 1;
            } else {
                if (strcasecmp(membership, "Both") == 0) {
                    if (strcasecmp(s->interest, "Both") == 0) {
                        printf("ID: %d | %s | Mem: %s | Interest: %s\n", s->studentID, s->fullName, s->membershipType, s->interest);
                        found = 1;
                    }
                } else {
                    if (strcasecmp(s->membershipType, membership) == 0 || strcasecmp(s->interest, membership) == 0) {
                        printf("ID: %d | %s | Mem: %s | Interest: %s\n", s->studentID, s->fullName, s->membershipType, s->interest);
                        found = 1;
                    }
                }
            }
        }
    }
    if (!found) printf("No matching records found.\n");
    printf("--------------------------------------------------------------------------\n");
}

void registerStudentFlow() {
    Student s;
    char buffer[256];
    printf("Enter Student ID (integer): ");
    readLine(buffer, sizeof(buffer));
    s.studentID = atoi(buffer);
    if (s.studentID <= 0) { printf("Invalid ID. Must be positive integer.\n"); return; }
    if (findStudentIndexByID(s.studentID) != -1) { printf("ID already exists.\n"); return; }
    printf("Full Name: "); readLine(s.fullName, sizeof(s.fullName));
    printf("Batch (CS/SE/Cyber Security/AI): "); readLine(s.batch, sizeof(s.batch));
    printf("Membership Type (IEEE/ACM): "); readLine(s.membershipType, sizeof(s.membershipType));
    printf("Registration Date (YYYY-MM-DD): "); readLine(s.registrationDate, sizeof(s.registrationDate));
    printf("Date of Birth (YYYY-MM-DD): "); readLine(s.dob, sizeof(s.dob));
    printf("Interest (IEEE/ACM/Both): "); readLine(s.interest, sizeof(s.interest));

    if (addStudent(s, FILENAME) == 0) {
        printf("Student registered and saved.\n");
    }
}

void updateStudentFlow() {
    char buf[64];
    printf("Enter Student ID to update: ");
    readLine(buf, sizeof(buf));
    int id = atoi(buf);
    if (id <= 0) { printf("Invalid ID.\n"); return; }
    updateStudent(id, FILENAME);
}

void deleteStudentFlow() {
    char buf[64];
    printf("Enter Student ID to delete: ");
    readLine(buf, sizeof(buf));
    int id = atoi(buf);
    if (id <= 0) { printf("Invalid ID.\n"); return; }
    deleteStudent(id, FILENAME);
}

void generateReportFlow() {
    char batch[64];
    char membership[64];
    printf("Enter batch (CS/SE/Cyber Security/AI): "); readLine(batch, sizeof(batch));
    printf("Enter membership filter (IEEE/ACM/Both) or leave blank for all: "); readLine(membership, sizeof(membership));
    reportBatch(batch, membership);
    pauseAndClear();
}

const char *sampleNames[] = {
    "Aisha Khan","Mohammad Ali","Zainab Ahmed","Usman Qureshi","Fatima Noor",
    "Hassan Javed","Sana Iqbal","Bilal Sheikh","Mariam Raza","Omer Farooq",
    "Noor Bukhari","Ibrahim Tariq","Hira Shah","Danish Siddiqui","Khadija Aslam",
    "Hamza Rauf","Amna Mir","Rayan Aziz","Laila Saeed","Shoaib Nadeem",
};
const char *batches[] = {"CS","SE","Cyber Security","AI"};
const char *memTypes[] = {"IEEE","ACM"};
const char *interests[] = {"IEEE","ACM","Both"};

void stressTestFlow(const char *filename) {
    printf("Starting stress test: adding 25 random students...\n");
    srand((unsigned)time(NULL));
    for (int i = 0; i < 25; ++i) {
        Student s = {0};
        int id = rand() % 90000 + 10000 + i; 
        while (findStudentIndexByID(id) != -1) id++;
        s.studentID = id;
        strncpy(s.fullName, sampleNames[rand() % (sizeof(sampleNames)/sizeof(sampleNames[0]))], sizeof(s.fullName)-1);
        strncpy(s.batch, batches[rand() % 4], sizeof(s.batch)-1);
        strncpy(s.membershipType, memTypes[rand() % 2], sizeof(s.membershipType)-1);
        int y = 2023; int m = rand()%12 + 1; int d = rand()%28 + 1;
        snprintf(s.registrationDate, sizeof(s.registrationDate), "%04d-%02d-%02d", y, m, d);
        int y2 = 1998 + rand()%6; m = rand()%12 +1; d = rand()%28 +1;
        snprintf(s.dob, sizeof(s.dob), "%04d-%02d-%02d", y2, m, d);
        strncpy(s.interest, interests[rand()%3], sizeof(s.interest)-1);
        addStudent(s, filename);
    }
    printf("Added 25 records. Now deleting 7 random records...\n");
    for (int i = 0; i < 7; ++i) {
        if (studentCount == 0) break;
        int idx = rand() % studentCount;
        int id = students[idx].studentID;
        deleteStudent(id, filename);
    }
    printf("Now updating 5 random records...\n");
    for (int i = 0; i < 5; ++i) {
        if (studentCount == 0) break;
        int idx = rand()%studentCount;
        if (strcasecmp(students[idx].membershipType, "IEEE") == 0) strncpy(students[idx].membershipType, "ACM", sizeof(students[idx].membershipType)-1);
        else strncpy(students[idx].membershipType, "IEEE", sizeof(students[idx].membershipType)-1);
    }
    if (saveDatabase(filename) == 0) printf("Stress test completed and database saved.\n");
    else printf("Stress test finished but saving failed.\n");
    pauseAndClear();
}

void menu() {
    while (1) {
        printf("\n=== IEEE/ACM Membership Registration Manager ===\n");
        printf("1. Register a new student\n");
        printf("2. Update student (batch or membership)\n");
        printf("3. Delete a student\n");
        printf("4. View all registrations\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Stress test (add/update/delete random records)\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        char opt[8];
        if (!readLine(opt, sizeof(opt))) break;
        if (strcmp(opt, "1") == 0) registerStudentFlow();
        else if (strcmp(opt, "2") == 0) updateStudentFlow();
        else if (strcmp(opt, "3") == 0) deleteStudentFlow();
        else if (strcmp(opt, "4") == 0) { listAllStudents(); pauseAndClear(); }
        else if (strcmp(opt, "5") == 0) generateReportFlow();
        else if (strcmp(opt, "6") == 0) stressTestFlow(FILENAME);
        else if (strcmp(opt, "7") == 0) {
            printf("Saving database and exiting...\n");
            if (saveDatabase(FILENAME) != 0) fprintf(stderr, "Error while saving database before exit.\n");
            break;
        }
        else printf("Invalid option. Try again.\n");
    }
}

int main(void) {
    if (loadDatabase(FILENAME) != 0) {
        fprintf(stderr, "Failed to load existing database. Exiting.\n");
        return EXIT_FAILURE;
    }
    menu();
    free(students);
    return 0;
}
