#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void displayEmployees(struct Employee e[], int n) {
    printf("\nID\tName\t\tDesignation\tSalary\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%-10s\t%-12s\t%.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
    }
}

void findHighestSalary(struct Employee e[], int n) {
    int index = 0;
    for (int i = 1; i < n; i++) {
        if (e[i].salary > e[index].salary)
            index = i;
    }
    printf("\nHighest Salary:\n");
    printf("%d\t%s\t%s\t%.2f\n", e[index].id, e[index].name, e[index].designation, e[index].salary);
}

void searchEmployee(struct Employee e[], int n) {
    int choice;
    printf("\n1. Search by ID\n2. Search by Name\n");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);
        for (int i = 0; i < n; i++) {
            if (e[i].id == id) {
                printf("Found: %d %s %s %.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        }
        printf("No employee found.\n");
    }

    else if (choice == 2) {
        char name[50];
        printf("Enter Name: ");
        scanf("%s", name);
        for (int i = 0; i < n; i++) {
            if (strcmp(e[i].name, name) == 0) {
                printf("Found: %d %s %s %.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        }
        printf("No employee found.\n");
    }
}

void updateSalary(struct Employee e[], int n, float limit) {
    /* 
       This function applies a 10% salary bonus 
       to employees whose salary is below the given limit.
       Because arrays are passed by reference in C, 
       this directly updates the original employee records.
    */
    for (int i = 0; i < n; i++) {
        if (e[i].salary < limit)
            e[i].salary *= 1.10;
    }
}

int main() {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee e[n];

    for (int i = 0; i < n; i++) {
        printf("\nEmployee %d\n", i + 1);
        printf("ID: ");
        scanf("%d", &e[i].id);
        printf("Name: ");
        scanf("%s", e[i].name);
        printf("Designation: ");
        scanf("%s", e[i].designation);
        printf("Salary: ");
        scanf("%f", &e[i].salary);
    }

    displayEmployees(e, n);
    findHighestSalary(e, n);
    searchEmployee(e, n);

    printf("\nApplying 10%% bonus to employees earning below 50000...\n");
    updateSalary(e, n, 50000);

    printf("\nUpdated Employee Records:\n");
    displayEmployees(e, n);

    return 0;
}
