#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EMPLOYEES 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 15

struct Date {
    int day, month, year;
};

struct Employee {
    int employeeID;
    char name[MAX_NAME_LENGTH];
    char department[20];
    char designation[20];
    float salary;
    struct Date joiningDate;
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    int yearsInCurrentRole;
};
struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;
int nextEmployeeID = 1001;

void addEmployee();
void displayAllEmployees();
void searchEmployees();
void departmentWiseStats();
void annualAppraisal();
void displayPromotionEligible();
int calculateExperience(struct Date joinDate);
int yearsInCurrentRole(struct Employee emp);
void getCurrentDate(struct Date *currentDate);

int main() {
    int choice;
    
    printf("=== Employee Record System ===\n");
    
    do {
        printf("\n1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employees\n");
        printf("4. Department-wise Salary Statistics\n");
        printf("5. Annual Appraisal\n");
        printf("6. Display Promotion Eligible Employees\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addEmployee(); break;
            case 2: displayAllEmployees(); break;
            case 3: searchEmployees(); break;
            case 4: departmentWiseStats(); break;
            case 5: annualAppraisal(); break;
            case 6: displayPromotionEligible(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 7);
    
    return 0;
}
void getCurrentDate(struct Date *currentDate) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    currentDate->day = tm.tm_mday;
    currentDate->month = tm.tm_mon + 1;
    currentDate->year = tm.tm_year + 1900;
}
int calculateExperience(struct Date joinDate) {
    struct Date currentDate;
    getCurrentDate(&currentDate);
    
    int experience = currentDate.year - joinDate.year;
    if(currentDate.month < joinDate.month || 
       (currentDate.month == joinDate.month && currentDate.day < joinDate.day)) {
        experience--;
    }
    return experience;
}

int yearsInCurrentRole(struct Employee emp) {
    return calculateExperience(emp.joiningDate);
}

void addEmployee() {
    if(employeeCount >= MAX_EMPLOYEES) {
        printf("Maximum employee limit reached!\n");
        return;
    }
    
    struct Employee newEmployee;
    int deptChoice, desigChoice;
    
    printf("\nEnter employee name: ");
    scanf(" %[^\n]", newEmployee.name);
    
    printf("\nSelect department:\n");
    printf("1. IT\n2. HR\n3. Finance\n4. Marketing\n5. Operations\n");
    printf("Enter choice: ");
    scanf("%d", &deptChoice);
    
    switch(deptChoice) {
        case 1: strcpy(newEmployee.department, "IT"); break;
        case 2: strcpy(newEmployee.department, "HR"); break;
        case 3: strcpy(newEmployee.department, "Finance"); break;
        case 4: strcpy(newEmployee.department, "Marketing"); break;
        case 5: strcpy(newEmployee.department, "Operations"); break;
        default: strcpy(newEmployee.department, "IT");
    }
    
    printf("\nSelect designation:\n");
    printf("1. Intern\n2. Junior\n3. Senior\n4. Manager\n5. Director\n");
    printf("Enter choice: ");
    scanf("%d", &desigChoice);
    
    switch(desigChoice) {
        case 1: strcpy(newEmployee.designation, "Intern"); break;
        case 2: strcpy(newEmployee.designation, "Junior"); break;
        case 3: strcpy(newEmployee.designation, "Senior"); break;
        case 4: strcpy(newEmployee.designation, "Manager"); break;
        case 5: strcpy(newEmployee.designation, "Director"); break;
        default: strcpy(newEmployee.designation, "Junior");
    }
    
    printf("Enter salary: $");
    scanf("%f", &newEmployee.salary);
    
    printf("Enter joining date (DD MM YYYY): ");
    scanf("%d %d %d", &newEmployee.joiningDate.day, 
                       &newEmployee.joiningDate.month, 
                       &newEmployee.joiningDate.year);
    
    printf("Enter phone number: ");
    scanf("%s", newEmployee.phone);
    
    printf("Enter email: ");
    scanf("%s", newEmployee.email);
    
    newEmployee.employeeID = nextEmployeeID++;
    newEmployee.yearsInCurrentRole = 0; 
    
    employees[employeeCount++] = newEmployee;
    
    printf("\nEmployee added successfully!\n");
    printf("Employee ID: %d\n", newEmployee.employeeID);
}

void displayAllEmployees() {
    if(employeeCount == 0) {
        printf("No employees found!\n");
        return;
    }
    
    printf("\n%-8s %-20s %-12s %-12s %-10s %-12s %-15s %-20s %-6s\n", 
           "Emp ID", "Name", "Department", "Designation", "Salary", "Join Date", 
           "Phone", "Email", "Exp(Yrs)");
    printf("____________________________________________________________________________________\n");
    int i;
    for( i = 0; i < employeeCount; i++) {
        printf("%-8d %-20s %-12s %-12s $%-9.2f %02d/%02d/%-6d %-15s %-20s %-6d\n",
               employees[i].employeeID, employees[i].name, employees[i].department,
               employees[i].designation, employees[i].salary, 
               employees[i].joiningDate.day, employees[i].joiningDate.month, 
               employees[i].joiningDate.year, employees[i].phone, employees[i].email,
               calculateExperience(employees[i].joiningDate));
    }
}

void searchEmployees() {
    int choice, found = 0;
    char searchDept[20], searchDesig[20];
    int minExperience,i;
    
    printf("\nSearch by:\n");
    printf("1. Department\n");
    printf("2. Designation\n");
    printf("3. Experience (minimum years)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    
    printf("\n%-8s %-20s %-12s %-12s %-10s %-6s\n", 
           "Emp ID", "Name", "Department", "Designation", "Salary", "Exp(Yrs)");
    printf("_________________________________________________________________________\n");
    
    if(choice == 1) {
        printf("Enter department to search: ");
        scanf("%s", searchDept);
        
        for( i = 0; i < employeeCount; i++) {
            if(strcmp(employees[i].department, searchDept) == 0) {
                printf("%-8d %-20s %-12s %-12s $%-9.2f %-6d\n",
                       employees[i].employeeID, employees[i].name, employees[i].department,
                       employees[i].designation, employees[i].salary,
                       calculateExperience(employees[i].joiningDate));
                found = 1;
            }
        }
    } else if(choice == 2) {
        printf("Enter designation to search: ");
        scanf("%s", searchDesig);
        
        for( i = 0; i < employeeCount; i++) {
            if(strcmp(employees[i].designation, searchDesig) == 0) {
                printf("%-8d %-20s %-12s %-12s $%-9.2f %-6d\n",
                       employees[i].employeeID, employees[i].name, employees[i].department,
                       employees[i].designation, employees[i].salary,
                       calculateExperience(employees[i].joiningDate));
                found = 1;
            }
        }
    } else if(choice == 3) {
        printf("Enter minimum experience (years): ");
        scanf("%d", &minExperience);
        
        for( i = 0; i < employeeCount; i++) {
            if(calculateExperience(employees[i].joiningDate) >= minExperience) {
                printf("%-8d %-20s %-12s %-12s $%-9.2f %-6d\n",
                       employees[i].employeeID, employees[i].name, employees[i].department,
                       employees[i].designation, employees[i].salary,
                       calculateExperience(employees[i].joiningDate));
                found = 1;
            }
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }
    
    if(!found) {
        printf("No employees found!\n");
    }
}

void departmentWiseStats() {
    if(employeeCount == 0) {
        printf("No employees found!\n");
        return;
    }
    
    char departments[5][20] = {"IT", "HR", "Finance", "Marketing", "Operations"};
    
    printf("\nDepartment-wise Salary Statistics:\n");
    printf("%-12s %-8s %-12s %-12s %-12s\n", 
           "Department", "Count", "Avg Salary", "Min Salary", "Max Salary");
    printf("____________________________________________________________________\n");
    int d;
    for( d = 0; d < 5; d++) {
        int count = 0,i;
        float totalSalary = 0, minSalary = 0, maxSalary = 0;
        int first = 1;
        
        for(i = 0; i < employeeCount; i++) {
            if(strcmp(employees[i].department, departments[d]) == 0) {
                count++;
                totalSalary += employees[i].salary;
                
                if(first) {
                    minSalary = employees[i].salary;
                    maxSalary = employees[i].salary;
                    first = 0;
                } else {
                    if(employees[i].salary < minSalary) minSalary = employees[i].salary;
                    if(employees[i].salary > maxSalary) maxSalary = employees[i].salary;
                }
            }
        }
        
        if(count > 0) {
            printf("%-12s %-8d $%-11.2f $%-11.2f $%-11.2f\n",
                   departments[d], count, totalSalary/count, minSalary, maxSalary);
        }
    }
}

void annualAppraisal() {
    int empID, found = 0,i;
    float performanceRating, incrementPercentage;
    
    printf("Enter employee ID for appraisal: ");
    scanf("%d", &empID);
    
    for( i = 0; i < employeeCount; i++) {
        if(employees[i].employeeID == empID) {
            found = 1;
            
            do {
                printf("Enter performance rating (1-5, where 5 is excellent): ");
                scanf("%f", &performanceRating);
                
                if(performanceRating < 1 || performanceRating > 5) {
                    printf("Invalid rating! Please enter between 1-5.\n");
                }
            } while(performanceRating < 1 || performanceRating > 5);

            if(performanceRating >= 4.5) incrementPercentage = 15;
            else if(performanceRating >= 4.0) incrementPercentage = 12;
            else if(performanceRating >= 3.5) incrementPercentage = 10;
            else if(performanceRating >= 3.0) incrementPercentage = 8;
            else incrementPercentage = 5;
            
            float incrementAmount = employees[i].salary * incrementPercentage / 100;
            float oldSalary = employees[i].salary;
            employees[i].salary += incrementAmount;
            
            printf("\nAppraisal Details:\n");
            printf("Employee: %s\n", employees[i].name);
            printf("Performance Rating: %.1f/5\n", performanceRating);
            printf("Increment Percentage: %.1f%%\n", incrementPercentage);
            printf("Increment Amount: $%.2f\n", incrementAmount);
            printf("Old Salary: $%.2f\n", oldSalary);
            printf("New Salary: $%.2f\n", employees[i].salary);
            
            break;
        }
    }
    
    if(!found) {
        printf("Employee not found!\n");
    }
}

void displayPromotionEligible() {
    int found = 0,i;
    
    printf("\nEmployees eligible for promotion (>3 years in current role):\n");
    printf("%-8s %-20s %-12s %-12s %-6s\n", 
           "Emp ID", "Name", "Department", "Designation", "Exp(Yrs)");
    printf("__________________________________________________________________\n");
    
    for( i = 0; i < employeeCount; i++) {
        int experience = calculateExperience(employees[i].joiningDate);
        if(experience > 3) {
            printf("%-8d %-20s %-12s %-12s %-6d\n",
                   employees[i].employeeID, employees[i].name, employees[i].department,
                   employees[i].designation, experience);
            found = 1;
        }
    }
    
    if(!found) {
        printf("No employees eligible for promotion.\n");
    }
}
