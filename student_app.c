#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>   // for getch() - Windows/MinGW

#define STUDENT_FILE     "students.txt"
#define CREDENTIAL_FILE  "credentials.txt"

struct Student {
    int roll;
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

/* --------- FUNCTION PROTOTYPES --------- */
int  loginSystem(void);
void mainMenu(void);
void adminMenu(void);
void userMenu(void);
void staffMenu(void);
void guestMenu(void);

// CRUD operations for students
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

/* --------- HELPER: HIDDEN PASSWORD INPUT --------- */
void getHiddenPassword(char *password, int maxLen) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();   // read single char without echo

        if (ch == '\r' || ch == '\n') {  // Enter key
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) {            // Backspace
            if (i > 0) {
                i--;
                printf("\b \b");        // erase last '*'
            }
        } else if (i < maxLen - 1) {    // Regular character
            password[i++] = ch;
            printf("*");
        }
        // else ignore extra chars beyond maxLen-1
    }
}

/* -------------------------------------------- MAIN -------------------------------------------- */
int main(void) {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

/* ---------------------------------------- LOGIN SYSTEM ---------------------------------------- */
int loginSystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];

    int usernameAttempts = 0;
    const int MAX_USERNAME_ATTEMPTS = 3;   // 1 + 2 re-tries
    const int MAX_PASSWORD_ATTEMPTS = 3;   // up to 3 attempts per username

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: %s not found\n", CREDENTIAL_FILE);
        return 0;
    }

    while (usernameAttempts < MAX_USERNAME_ATTEMPTS) {
        int usernameFound = 0;

        printf("==== Login ====\n");
        printf("Username: ");
        scanf("%s", username);

        // Go to beginning of file each username try
        fseek(fp, 0, SEEK_SET);

        // Search for username in file
        while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) == 3) {
            if (strcmp(username, fileUser) == 0) {
                usernameFound = 1;
                break;
            }
        }

        if (!usernameFound) {
            usernameAttempts++;
            if (usernameAttempts >= MAX_USERNAME_ATTEMPTS) {
                printf("Too many wrong usernames. Access denied.\n");
                fclose(fp);
                return 0;
            } else {
                printf("Invalid username. You have %d attempt(s) left.\n\n",
                       MAX_USERNAME_ATTEMPTS - usernameAttempts);
                continue;   // ask username again
            }
        }

        // If username is found, give up to 3 chances for password
        int passwordAttempts = 0;
        while (passwordAttempts < MAX_PASSWORD_ATTEMPTS) {
            printf("Password: ");
            getHiddenPassword(password, sizeof(password));   // Hidden input

            if (strcmp(password, filePass) == 0) {
                // Successful login
                strcpy(currentRole, fileRole);
                strcpy(currentUser, fileUser);
                fclose(fp);
                printf("Login successful! Welcome, %s (%s)\n", currentUser, currentRole);
                return 1;
            } else {
                passwordAttempts++;
                if (passwordAttempts >= MAX_PASSWORD_ATTEMPTS) {
                    printf("Too many wrong passwords. Access denied.\n");
                    fclose(fp);
                    return 0;
                } else {
                    printf("Wrong password. You have %d attempt(s) left.\n",
                           MAX_PASSWORD_ATTEMPTS - passwordAttempts);
                }
            }
        }
    }

    fclose(fp);
    return 0;
}

/* -------------------------------------------- MAIN MENU --------------------------------------------*/
void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "USER") == 0)
        userMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        guestMenu();
}

/* -------------------------------------------- ADMIN MENU --------------------------------------------*/
void adminMenu() {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: addStudent();      break;
        case 2: displayStudents(); break;
        case 3: searchStudent();   break;
        case 4: updateStudent();   break;
        case 5: deleteStudent();   break;
        case 6:
            printf("Logging out...\n");
            return;
        default:
            printf("Invalid choice!\n");
        }
    } while (1);
}

/* -------------------------------------------- USER MENU --------------------------------------------*/
void userMenu() {
    int choice;
    do {
        printf("\n===== USER MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            displayStudents();
            break;
        case 2:
            searchStudent();
            break;
        case 3:
            printf("Logging out from USER menu...\n");
            return;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (1);
}

/* -------------------------------------------- STAFF MENU --------------------------------------------*/
void staffMenu() {
    int choice;
    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            displayStudents();
            break;
        case 2:
            searchStudent();
            break;
        case 3:
            printf("Logging out from STAFF menu...\n");
            return;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (1);
}

/* -------------------------------------------- GUEST MENU --------------------------------------------*/
void guestMenu() {
    printf("\n===== GUEST MENU =====\n");
    printf("Guests can only view student list.\n\n");
    displayStudents();
    printf("\nExiting GUEST view...\n");
}

/* ================================== STUDENT CRUD FUNCTIONS ================================== */

void addStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening %s for writing.\n", STUDENT_FILE);
        return;
    }

    struct Student s;
    printf("\n--- Add Student ---\n");
    printf("Enter roll: ");
    scanf("%d", &s.roll);

    printf("Enter name (no spaces): ");
    scanf("%49s", s.name);   // single word

    printf("Enter marks: ");
    scanf("%f", &s.marks);

    // Save record in text form: roll name marks
    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);

    fclose(fp);
    printf("Student added successfully!\n");
}

void displayStudents(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    struct Student s;
    printf("\n--- Student List ---\n");
    printf("Roll\tName\tMarks\n");
    printf("---------------------------\n");

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        printf("%d\t%s\t%.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
}

void searchStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    int targetRoll;
    printf("\n--- Search Student ---\n");
    printf("Enter roll number to search: ");
    scanf("%d", &targetRoll);

    struct Student s;
    int found = 0;

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            printf("Student found:\n");
            printf("Roll: %d\nName: %s\nMarks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with roll number %d not found.\n", targetRoll);
    }

    fclose(fp);
}

void updateStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error opening temp file.\n");
        fclose(fp);
        return;
    }

    int targetRoll;
    printf("\n--- Update Student ---\n");
    printf("Enter roll to update: ");
    scanf("%d", &targetRoll);

    struct Student s;
    int found = 0;

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            printf("Existing: Roll=%d Name=%s Marks=%.2f\n", s.roll, s.name, s.marks);

            printf("Enter new name (no spaces): ");
            scanf("%49s", s.name);
            printf("Enter new marks: ");
            scanf("%f", &s.marks);

            found = 1;
        }
        // Write updated or unchanged record
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student updated successfully.\n");
    else
        printf("Student with roll number %d not found.\n", targetRoll);
}

void deleteStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error opening temp file.\n");
        fclose(fp);
        return;
    }

    int targetRoll;
    printf("\n--- Delete Student ---\n");
    printf("Enter roll number to delete: ");
    scanf("%d", &targetRoll);

    struct Student s;
    int found = 0;

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            found = 1;   // skip writing this record (deleted)
            continue;
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student deleted successfully.\n");
    else
        printf("Student with roll number %d not found.\n", targetRoll);
}




