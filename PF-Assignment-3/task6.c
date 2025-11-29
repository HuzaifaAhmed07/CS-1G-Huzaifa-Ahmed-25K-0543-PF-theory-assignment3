#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "members.dat"

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char registrationDate[11];
    char dob[11];
    char interest[10];
} Student;

Student* students = NULL;
int studentCount = 0;
int studentCap = 0;

void loadDatabase(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) return;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    studentCount = size / sizeof(Student);
    studentCap = (studentCount > 0) ? studentCount * 2 : 4;
    students = malloc(studentCap * sizeof(Student));
    if (!students) exit(1);

    if (fread(students, sizeof(Student), studentCount, f) != studentCount) {
        fclose(f);
        exit(1);
    }

    fclose(f);
}

void saveDatabase(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (!f) return;

    if (fwrite(students, sizeof(Student), studentCount, f) != studentCount) {
        fclose(f);
        exit(1);
    }

    fclose(f);
}

int findStudent(int studentID) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) return i;
    }
    return -1;
}

void addStudent(Student s) {
    if (findStudent(s.studentID) != -1) {
        printf("Student ID already exists!\n");
        return;
    }

    if (studentCount == studentCap) {
        studentCap = (studentCap == 0) ? 4 : studentCap * 2;
        Student* temp = realloc(students, studentCap * sizeof(Student));
        if (!temp) exit(1);
        students = temp;
    }

    students[studentCount++] = s;
    saveDatabase(FILE_NAME);
    printf("Student added successfully.\n");
}

void updateStudent(int studentID) {
    int idx = findStudent(studentID);
    if (idx == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("Current Batch: %s, Membership Type: %s\n", students[idx].batch, students[idx].membershipType);
    printf("Enter new Batch (CS/SE/Cyber Security/AI): ");
    scanf("%19s", students[idx].batch);
    printf("Enter new Membership Type (IEEE/ACM): ");
    scanf("%9s", students[idx].membershipType);

    saveDatabase(FILE_NAME);
    printf("Student updated successfully.\n");
}

void deleteStudent(int studentID) {
    int idx = findStudent(studentID);
    if (idx == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = idx; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;
    saveDatabase(FILE_NAME);
    printf("Student deleted successfully.\n");
}

void displayAll() {
    if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        Student s = students[i];
        printf("%d. %s | %s | %s | Reg: %s | DOB: %s | Interest: %s\n",
               s.studentID, s.fullName, s.batch, s.membershipType,
               s.registrationDate, s.dob, s.interest);
    }
}

void batchReport() {
    char batch[20], membership[10];
    printf("Enter batch (CS/SE/Cyber Security/AI): ");
    scanf("%19s", batch);
    printf("Enter membership type (IEEE/ACM/Both): ");
    scanf("%9s", membership);

    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        Student s = students[i];
        if (strcmp(s.batch, batch) == 0 && (strcmp(s.interest, membership) == 0 || strcmp(membership, "Both") == 0)) {
            printf("%d. %s | %s | %s | Reg: %s | DOB: %s | Interest: %s\n",
                   s.studentID, s.fullName, s.batch, s.membershipType,
                   s.registrationDate, s.dob, s.interest);
            found = 1;
        }
    }
    if (!found) printf("No students found matching criteria.\n");
}

void freeMemory() {
    free(students);
    students = NULL;
    studentCount = 0;
    studentCap = 0;
}

int main() {
    loadDatabase(FILE_NAME);

    int choice;
    do {
        printf("\n--- IEEE/ACM Membership Manager ---\n");
        printf("1. Register New Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { getchar(); continue; }
        getchar();

        if (choice == 1) {
            Student s;
            printf("Student ID: "); scanf("%d", &s.studentID); getchar();
            printf("Full Name: "); fgets(s.fullName, 100, stdin); s.fullName[strcspn(s.fullName, "\n")] = '\0';
            printf("Batch (CS/SE/Cyber Security/AI): "); scanf("%19s", s.batch); getchar();
            printf("Membership Type (IEEE/ACM): "); scanf("%9s", s.membershipType); getchar();
            printf("Registration Date (YYYY-MM-DD): "); scanf("%10s", s.registrationDate); getchar();
            printf("Date of Birth (YYYY-MM-DD): "); scanf("%10s", s.dob); getchar();
            printf("Interest (IEEE/ACM/Both): "); scanf("%9s", s.interest); getchar();

            addStudent(s);
        }
        else if (choice == 2) {
            int id;
            printf("Enter Student ID to update: "); scanf("%d", &id); getchar();
            updateStudent(id);
        }
        else if (choice == 3) {
            int id;
            printf("Enter Student ID to delete: "); scanf("%d", &id); getchar();
            deleteStudent(id);
        }
        else if (choice == 4) displayAll();
        else if (choice == 5) batchReport();
        else if (choice == 6) break;
        else printf("Invalid choice!\n");

    } while (1);

    freeMemory();
    return 0;
}
