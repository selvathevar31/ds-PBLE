#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// typedef structure
typedef struct Employee {
    int id;
    char name[50];
    float basicSalary;
    float totalSalary;
    struct Employee* next;
} Emp;

Emp* head = NULL;

// Function to calculate salary
float calculateSalary(float basic) {
    float hra = 0.20 * basic;
    float da = 0.10 * basic;
    return basic + hra + da;
}

// Function to clear input buffer
void clearBuffer() {
    while (getchar() != '\n');
}

// Add Employee
void addEmployee() {
    Emp* newEmp = (Emp*)malloc(sizeof(Emp));

    if (newEmp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%d", &newEmp->id);
    clearBuffer();

    printf("Enter Name: ");
    fgets(newEmp->name, sizeof(newEmp->name), stdin);
    newEmp->name[strcspn(newEmp->name, "\n")] = '\0'; // remove newline

    printf("Enter Basic Salary: ");
    scanf("%f", &newEmp->basicSalary);
    clearBuffer();

    newEmp->totalSalary = calculateSalary(newEmp->basicSalary);

    // Insert at beginning
    newEmp->next = head;
    head = newEmp;

    printf("✅ Employee Added Successfully!\n\n");
}

// Display Employees
void displayEmployees() {
    if (head == NULL) {
        printf("No employees found!\n\n");
        return;
    }

    Emp* temp = head;

    printf("\n--- Employee List ---\n");
    while (temp != NULL) {
        printf("ID: %d\n", temp->id);
        printf("Name: %s\n", temp->name);
        printf("Basic Salary: %.2f\n", temp->basicSalary);
        printf("Total Salary: %.2f\n", temp->totalSalary);
        printf("----------------------\n");
        temp = temp->next;
    }
}

// Search Employee
void searchEmployee() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);
    clearBuffer();

    Emp* temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("✅ Employee Found!\n");
            printf("Name: %s\n", temp->name);
            printf("Total Salary: %.2f\n\n", temp->totalSalary);
            return;
        }
        temp = temp->next;
    }

    printf("❌ Employee Not Found!\n\n");
}

// Delete Employee
void deleteEmployee() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    clearBuffer();

    Emp *temp = head, *prev = NULL;

    // If head is to be deleted
    if (temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("✅ Employee Deleted!\n\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("❌ Employee Not Found!\n\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("✅ Employee Deleted!\n\n");
}

// MAIN FUNCTION
int main() {
    int choice;

    while (1) {
        choice = 0;  // Reset every loop

        printf("\n===== Employee Payroll System =====\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees\n");
        printf("3. Search Employee\n");
        printf("4. Delete Employee\n");
        printf("5. Exit\n");

        printf("Enter choice: ");

        // Input validation
        if (scanf("%d", &choice) != 1) {
            printf("❌ Invalid input! Enter a number.\n");
            clearBuffer();
            continue;
        }

        clearBuffer();

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: deleteEmployee(); break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("❌ Invalid choice! Try again.\n");
        }
    }

    return 0;
}