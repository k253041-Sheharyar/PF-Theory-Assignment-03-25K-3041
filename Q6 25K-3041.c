#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define DB_FILENAME "members.dat"
#define NAME_LEN 100
#define BATCH_LEN 32
#define TYPE_LEN 16
#define DATE_LEN 11
#define INTEREST_LEN 16

typedef struct {
    int id;
    char name[NAME_LEN];
    char batch[BATCH_LEN];
    char membershipType[TYPE_LEN];
    char regDate[DATE_LEN];
    char dob[DATE_LEN];
    char interest[INTEREST_LEN];
} Student;

Student *students = NULL;
int studentCount = 0;
int studentCapacity = 0;

void trim_newline(char *s) {
    size_t len;
    if (!s) return;
    len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        --len;
    }
}

void ensureCapacity(int minCount) {
    if (studentCapacity >= minCount) return;
    if (studentCapacity == 0) studentCapacity = 4;
    while (studentCapacity < minCount) studentCapacity *= 2;
    students = (Student *)realloc(students, studentCapacity * sizeof(Student));
    if (students == NULL) {
        printf("Fatal: cannot allocate memory for students.\n");
        exit(EXIT_FAILURE);
    }
}

void loadDatabase(const char *filename) {
    FILE *fp;
    Student tmp;
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        if (errno == ENOENT) {
            studentCount = 0;
            studentCapacity = 0;
            students = NULL;
            return;
        } else {
            printf("Error opening file '%s'.\n", filename);
            exit(EXIT_FAILURE);
        }
    }
    studentCount = 0;
    studentCapacity = 0;
    free(students);
    students = NULL;
    while (fread(&tmp, sizeof(Student), 1, fp) == 1) {
        ensureCapacity(studentCount + 1);
        students[studentCount] = tmp;
        studentCount++;
    }
    fclose(fp);
}

void saveDatabase(const char *filename) {
    FILE *fp;
    int i;
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file '%s' for writing.\n", filename);
        return;
    }
    for (i = 0; i < studentCount; ++i) {
        if (fwrite(&students[i], sizeof(Student), 1, fp) != 1) {
            printf("Error writing to file '%s'.\n", filename);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
}

int findStudentIndexByID(int id) {
    int i;
    for (i = 0; i < studentCount; ++i) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void addStudent(Student s, const char *filename) {
    FILE *fp;
    if (findStudentIndexByID(s.id) != -1) {
        printf("Error: Student ID %d already exists.\n", s.id);
        return;
    }
    ensureCapacity(studentCount + 1);
    students[studentCount] = s;
    studentCount++;
    fp = fopen(filename, "ab");
    if (fp == NULL) {
        printf("Warning: could not open '%s' to append.\n", filename);
        return;
    }
    if (fwrite(&s, sizeof(Student), 1, fp) != 1) {
        printf("Warning: failed to append to '%s'.\n", filename);
    }
    fclose(fp);
    printf("Student ID %d added successfully.\n", s.id);
}

void updateStudent(int studentID) {
    int idx;
    char input[256];
    idx = findStudentIndexByID(studentID);
    if (idx == -1) {
        printf("Student ID %d not found.\n", studentID);
        return;
    }
    printf("Updating ID %d (Name: %s)\n", students[idx].id, students[idx].name);
    printf("Current Batch: %s\n", students[idx].batch);
    printf("Enter new Batch or press Enter to keep: ");
    fgets(input, sizeof(input), stdin);
    trim_newline(input);
    if (strlen(input) > 0) {
        strncpy(students[idx].batch, input, BATCH_LEN - 1);
        students[idx].batch[BATCH_LEN - 1] = '\0';
    }
    printf("Current Membership: %s\n", students[idx].membershipType);
    printf("Enter new Membership Type or press Enter to keep: ");
    fgets(input, sizeof(input), stdin);
    trim_newline(input);
    if (strlen(input) > 0) {
        strncpy(students[idx].membershipType, input, TYPE_LEN - 1);
        students[idx].membershipType[TYPE_LEN - 1] = '\0';
    }
    saveDatabase(DB_FILENAME);
    printf("Student ID %d updated and database saved.\n", studentID);
}

void deleteStudent(int studentID) {
    int idx, i;
    idx = findStudentIndexByID(studentID);
    if (idx == -1) {
        printf("Student ID %d not found.\n", studentID);
        return;
    }
    for (i = idx; i < studentCount - 1; ++i) {
        students[i] = students[i + 1];
    }
    studentCount--;
    if (studentCount * 4 < studentCapacity && studentCapacity > 8) {
        studentCapacity /= 2;
        students = (Student *)realloc(students, studentCapacity * sizeof(Student));
        if (students == NULL && studentCount > 0) {
            printf("Warning: realloc failed during shrink.\n");
            exit(EXIT_FAILURE);
        }
    }
    saveDatabase(DB_FILENAME);
    printf("Student ID %d deleted and database saved.\n", studentID);
}

void displayAll() {
    int i;
    if (studentCount == 0) {
        printf("No registrations.\n");
        return;
    }
    printf("Total students: %d\n", studentCount);
    printf("ID\tName\tBatch\tMembership\tRegDate\tDOB\tInterest\n");
    for (i = 0; i < studentCount; ++i) {
        printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n",
            students[i].id,
            students[i].name,
            students[i].batch,
            students[i].membershipType,
            students[i].regDate,
            students[i].dob,
            students[i].interest);
    }
}

void batchReport() {
    char batchQuery[BATCH_LEN], memQuery[TYPE_LEN];
    int i, found = 0;
    printf("Enter batch to filter: ");
    fgets(batchQuery, sizeof(batchQuery), stdin);
    trim_newline(batchQuery);
    printf("Enter membership filter (IEEE / ACM / Both / ALL): ");
    fgets(memQuery, sizeof(memQuery), stdin);
    trim_newline(memQuery);
    printf("Matching students for Batch '%s' and Membership '%s':\n", batchQuery, memQuery);
    printf("ID\tName\tMembership\tInterest\n");
    for (i = 0; i < studentCount; ++i) {
        if (strcmp(students[i].batch, batchQuery) == 0) {
            if (strcmp(memQuery, "ALL") == 0 ||
                (strcmp(memQuery, "Both") == 0 && strcmp(students[i].interest, "Both") == 0) ||
                strcmp(memQuery, students[i].membershipType) == 0 ||
                strcmp(memQuery, students[i].interest) == 0) {
                printf("%d\t%s\t%s\t%s\n",
                    students[i].id, students[i].name, students[i].membershipType, students[i].interest);
                found = 1;
            }
        }
    }
    if (!found) printf("No matching students found.\n");
}

void getLineInput(char *buf, int bufsize) {
    if (!fgets(buf, bufsize, stdin)) {
        buf[0] = '\0';
        return;
    }
    trim_newline(buf);
}

void registerStudent() {
    Student s;
    char buf[256];
    int id;
    printf("Enter Student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    if (findStudentIndexByID(id) != -1) {
        printf("Student ID %d already exists.\n", id);
        return;
    }
    s.id = id;
    printf("Full Name: ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.name, buf, NAME_LEN - 1);
    s.name[NAME_LEN - 1] = '\0';
    printf("Batch: ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.batch, buf, BATCH_LEN - 1);
    s.batch[BATCH_LEN - 1] = '\0';
    printf("Membership Type: ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.membershipType, buf, TYPE_LEN - 1);
    s.membershipType[TYPE_LEN - 1] = '\0';
    printf("Registration Date (YYYY-MM-DD): ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.regDate, buf, DATE_LEN - 1);
    s.regDate[DATE_LEN - 1] = '\0';
    printf("Date of Birth (YYYY-MM-DD): ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.dob, buf, DATE_LEN - 1);
    s.dob[DATE_LEN - 1] = '\0';
    printf("Interest (IEEE / ACM / Both): ");
    getLineInput(buf, sizeof(buf));
    strncpy(s.interest, buf, INTEREST_LEN - 1);
    s.interest[INTEREST_LEN - 1] = '\0';
    addStudent(s, DB_FILENAME);
}

void freeAll() {
    free(students);
    students = NULL;
    studentCount = 0;
    studentCapacity = 0;
}

int main() {
    int choice;
    int id;
    loadDatabase(DB_FILENAME);
    printf("FAST University - IEEE & ACM Membership System\n");
    while (1) {
        printf("\nMenu:\n");
        printf("1. Register new student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all registrations\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        while (getchar() != '\n');
        if (choice == 1) registerStudent();
        else if (choice == 2) {
            printf("Enter Student ID to update: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid input.\n");
                while (getchar() != '\n');
                continue;
            }
            while (getchar() != '\n');
            updateStudent(id);
        }
        else if (choice == 3) {
            printf("Enter Student ID to delete: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid input.\n");
                while (getchar() != '\n');
                continue;
            }
            while (getchar() != '\n');
            deleteStudent(id);
        }
        else if (choice == 4) displayAll();
        else if (choice == 5) batchReport();
        else if (choice == 6) {
            saveDatabase(DB_FILENAME);
            printf("Database saved. Exiting.\n");
            break;
        }
        else printf("Invalid choice.\n");
    }
    freeAll();
    return 0;
}

