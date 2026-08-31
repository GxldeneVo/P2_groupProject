/*Group Members: Mikai Blake (2409636), Justin Coleman (2408176), John-Paul Bailey (), & Javon Williams (2404391)*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h> //for getch()

#define maxUsername 50
#define maxPassword 20

typedef struct {
    int ID;
    char firstName[20];
    char lastName[20];
    char role[50]; //Must match category role list
    char status[50]; //active, on-leave, terminated
    } Employee;

//function prototypes

void setupAdmin();
int adminLogin();
void addEmployee();
void listEmployees();
void deleteEmployee();
void updateEmployeeStatus();
int validatePassword(const char *password);
void getMaskedPassword(char *password, int maxLen);
void createDefaultAdmin();

void setupAdmin() {
	FILE *adminPtr = fopen("admin.txt", "r");
	
	if (adminPtr == NULL) {
		printf("\n========================================\n");
		printf("FIRST TIME SETUP - Create Admin Account\n");
		printf("========================================\n");
		
		char username[maxUsername];
		char password[maxPassword];
		char confirmPassword[maxPassword];
		
		//get username
		printf("\nEnter admin username: ");
		scanf("%s", username);
		
		//get password with validation
		int valid = 0;
		while (!valid) {
			printf("Enter admin password (6+ characters): ");
			getMaskedPassword(password, maxPassword);
			
			//check password length
			if (strlen(password) < 6) {
				printf("\nError: Password must be at least 6 characters!\n");
				continue;
			}
			
			//confirm password
			printf("Confirm password: ");
			getMaskedPassword(confirmPassword, maxPassword);
			
			if (strcmp(password, confirmPassword) != 0) {
				printf("\nError: Passwords do not match!\n");
			} else {
				valid = 1;
			}
		}
		
		//save to file
		adminPtr = fopen("admin.txt", "w");
		if (adminPtr != NULL) {
			fprintf(adminPtr, "%s,%s\n", username, password);
			fclose(adminPtr);
			printf("\nAdmin account created successfully!\n");
			printf("You can now login with your admin account!\n");
		} else {
			printf("Error: Could not create admin file!\n");
		}
	} else {
		fclose(adminPtr);
		printf("\nAccount has already been created. Please restart code and log in.\n");
	}
}

//password masking function

void getMaskedPassword(char *password, int maxLen) {
	int i  = 0;
	char ch;
	
	while (1) {
		ch = getch();
		
		if (ch == '\r' || ch == '\n') {
			break;
		} else if (ch == '\b') {
			if (i > 0) {
				i--;
				printf("\b \b");
			}
		} else if (i < maxLen - 1) {
			password[i++] = ch;
			printf("*");
		}
	}
	
	password[i] = '\0';
	printf("\n");
}

//password validation function

int validatePassword(const char *password) {
	int length = strlen(password);
	
	//check minimum length
	if (length < 6) {
		printf("Password too short. Minimum 6 characters required.\n");
		return 0;
	}
}

//admin login function

int adminLogin() {
	char username[maxUsername];
	char password[maxPassword];
	char storedUsername[maxUsername];
	char storedPassword[maxPassword];
	
	printf("\n========================================\n");
	printf("           Admin Login\n");
	printf("========================================\n");
	
	//check if admin file exists
	FILE *adminPtr = fopen("admin.txt", "r");
	if (adminPtr == NULL) {
		printf("System error: Admin configuration missing.\n");
		printf("Please restart the program.\n");
		return 0;
	}
	
	//read store credentials
	if (fscanf(adminPtr, "%[^,],%s", storedUsername, storedPassword) != 2) {
		printf("Error: Corrupted admin file.\n");
		fclose(adminPtr);
		return 0;
	}
	fclose(adminPtr);
	
	//get login credentials
	printf("Username: ");
	scanf("%s", username);
	
	printf("Password: ");
	getMaskedPassword(password, maxPassword);
	
	//validate
	if (strcmp(username, storedUsername) == 0 &&
		strcmp(password, storedPassword) == 0) {
			printf("\nLogin Successful!\n");
			return 1;
		} else {
			printf("\nLogin failed! Invalid username or password.\n");
			return 0;
		}
}

//create default admin (for testing)

void createDefaultAdmin(){
	FILE *adminPtr = fopen("admin.txt", "w");
	if (adminPtr != NULL) {
		fprintf(adminPtr, "admin,password1234\n");
		fclose(adminPtr);
		printf("Default admin account created: admin / password1234\n");
	}
}

//File Based Add (Searching for Unique ID)
void addEmployee() {
    Employee e;
    int duplicate = 0;
    
    printf("Enter ID: ");
    scanf("%d", &e.ID);

    // Check if ID already exists
    FILE *readPtr = fopen("employee.csv", "r");
    if (readPtr != NULL) {
        Employee temp;
        while (fscanf(readPtr, "%d,%[^,],%[^,],%[^,],%s\n", &temp.ID, temp.firstName, temp.lastName, temp.role, temp.status) != EOF) {
            if (temp.ID == e.ID) {
                duplicate = 1;
                break;
            }
        }
        fclose(readPtr);
    }

    if (duplicate) {
        printf("Error: Employee ID %d already exists!\n", e.ID);
        return;
    }

    printf("First Name: "); scanf("%19s", e.firstName);
    printf("Last Name: "); scanf("%19s", e.lastName);
    printf("Role (Manager/Accountant/Supervisor): "); scanf("%s", e.role);
    
    // Validation: Using strcmp again
    if (strcmp(e.role, "Manager") != 0 && strcmp(e.role, "Accountant") != 0 && strcmp(e.role, "Supervisor") != 0) {
        printf("Invalid Role! Record not saved.\n");
        return;
    }

    printf("Status: "); scanf("%s", e.status);

    // Append to file
    FILE *writePtr = fopen("employee.csv", "a");
    fprintf(writePtr, "%d,%s,%s,%s,%s\n", e.ID, e.firstName, e.lastName, e.role, e.status);
    fclose(writePtr);
    printf("Employee added successfully.\n");
}


void listEmployees() {
    FILE *fptr = fopen("employee.csv", "r");
    if (fptr == NULL) {
        printf("No records found.\n");
        return;
    }

    Employee e;
    printf("\n%-5s %-20s %-15s %-10s\n", "ID", "Name", "Role", "Status");
    while (fscanf(fptr, "%d,%[^,],%[^,],%[^,],%s\n", &e.ID, e.firstName, e.lastName, e.role, e.status) != EOF) {
        printf("%-5d %-10s %-10s %-15s %-10s\n", e.ID, e.firstName, e.lastName, e.role, e.status);
    }
    fclose(fptr);
}



void updateEmployeeStatus() {
    int targetID;
    char newStatus[50];
    int found = 0;
    
    printf("Enter Employee ID to update: ");
    scanf("%d", &targetID);
    
    printf("Enter new status: ");
    scanf("%49s", newStatus);
    
    // Validate status
    if (strcmp(newStatus, "active") != 0 && 
        strcmp(newStatus, "on-leave") != 0 && 
        strcmp(newStatus, "terminated") != 0) {
        printf("Invalid status! Must be: active, on-leave, or terminated\n");
        return;
    }
    
    FILE *fptr = fopen("employee.csv", "r");
    FILE *temp = fopen("temp.csv", "w");
    
    if (fptr == NULL) {
        printf("No employee records found.\n");
        return;
    }
    
    Employee e;
    while (fscanf(fptr, "%d,%[^,],%[^,],%[^,],%s\n", 
                  &e.ID, e.firstName, e.lastName, e.role, e.status) != EOF) {
        if (e.ID == targetID) {
            // Update the status
            strcpy(e.status, newStatus);
            found = 1;
            printf("Employee %d status updated to %s\n", targetID, newStatus);
        }
        // Write to temp file (with updated status if changed)
        fprintf(temp, "%d,%s,%s,%s,%s\n", e.ID, e.firstName, e.lastName, e.role, e.status);
    }
    
    fclose(fptr);
    fclose(temp);
    
    remove("employee.csv");
    rename("temp.csv", "employee.csv");
    
    if (!found) {
        printf("Employee ID %d not found.\n", targetID);
    }
}

void deleteEmployee() {
    int targetID, found = 0;
    printf("Enter ID to delete: ");
    scanf("%d", &targetID);

    FILE *fptr = fopen("employee.csv", "r");
    // Temporary file to store non-deleted records
    FILE *temp = fopen("temp.csv", "w"); 

    if (fptr == NULL) {
        printf("File is empty or missing.\n");
        return;
    }

    Employee e;
    // Read every line from original
    while (fscanf(fptr, "%d,%[^,],%[^,],%[^,],%s\n", &e.ID, e.firstName, e.lastName, e.role, e.status) != EOF) {
        if (e.ID != targetID) {
            // Copy everything EXCEPT the target to the new file
            fprintf(temp, "%d,%s,%s,%s,%s\n", e.ID, e.firstName, e.lastName, e.role, e.status);
        } else {
            found = 1;
        }
    }

    fclose(fptr);
    fclose(temp);

    // Delete old file and rename new file to previous original file name
    remove("employee.csv");      
    rename("temp.csv", "employee.csv");

    if (found) printf("\n=== Employee deleted. ===\n");
    else printf("ID not found.\n");
}

//main function

int main () {
	int loginAttempts = 0;
	int maxAttempts = 3;
	int loggedIn = 0;
	
	//step 1: setup admin account [only first time]
	setupAdmin();
	
	//step 2: Login loop
	while (loginAttempts < maxAttempts && !loggedIn) {
		loggedIn = adminLogin();
		
		if (!loggedIn) {
			loginAttempts++;
			if (loginAttempts < maxAttempts) {
				printf("Attempts remaining: %d\n", maxAttempts - loginAttempts);
			}
		}
	}
	
	//step 3: handle failed login
	if (!loggedIn) {
		printf("\nToo many failed attempts. Exiting program");
		return 1;
	}
	
	//step 4: main menu (only reaches here if the login is successful)
	printf("\n========================================\n");
	printf("    WELCOME TO PAPINE INVESTMENT\n");
	printf("========================================\n");
	
	int choice;
	
	do {
		printf("\n=== Main Menu ===\n");
		printf("\n1. Add Employee\n");
		printf("2. List Employee\n");
		printf("3. Update Employee Status\n");
		printf("4. Delete Employee\n");
		printf("5. Exit\n");
		printf("\nEnter choice: ");
		scanf("%d", &choice);
		
		switch (choice) {
		case 1:
			printf("\n=== Add Employee ===\n");
			addEmployee();
			break;
		case 2:
			printf("\n=== Employee List ===\n");
			listEmployees();
			break;
		case 3:
			printf("\n=== Update Employee Status ===\n");
			updateEmployeeStatus();
			break;
		case 4:
			printf("\n=== Delete Employee ===\n");
			deleteEmployee();
			break;
		case 5:
			printf("\nExiting...\n");
			break;
		default:
			printf("Invalid choice. Try again.\n");
		}
	} while (choice != 5);
	
	return 0;
}
