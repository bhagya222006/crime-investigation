#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

/* ================= STRUCTURES ================= */

struct Case {
    int caseID;
    char title[100];
    char crimeType[50];
    char date[20];
    char status[10];
    char priority[10];
};

struct Suspect {
    int suspectID;
    char name[100];
    int age;
    char address[150];
    char criminalHistory[5];
    int linkedCaseID;
};

struct Evidence {
    int evidenceID;
    char type[50];
    char description[200];
    int linkedCaseID;
};

/* ================= FUNCTION DECLARATIONS ================= */

int login();
void mainMenu();

void addCase();
void viewCases();
void searchCase();
void updateCaseStatus();
void deleteCase();

void addSuspect();
void viewSuspectsByCase();

void addEvidence();
void viewEvidenceByCase();

void generateReport();

/* ================= LOGIN MODULE ================= */

int login() {
    char username[50], password[50];
    char fileUser[50], filePass[50];

    FILE *fp = fopen("admin.txt", "r");
    if (fp == NULL) {
        printf("Admin file not found!\n");
        return 0;
    }

    printf("\n===== ADMIN LOGIN =====\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    fscanf(fp, "%s %s", fileUser, filePass);
    fclose(fp);

    if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
        printf("\nLogin Successful!\n");
        return 1;
    } else {
        printf("\nInvalid Credentials!\n");
        return 0;
    }
}

/* ================= CASE MANAGEMENT ================= */

void addCase() {
    struct Case c;
    FILE *fp = fopen("cases.txt", "a");

    printf("\nEnter Case ID: ");
    scanf("%d", &c.caseID);
    printf("Title: ");
    scanf(" %[^\n]", c.title);
    printf("Crime Type: ");
    scanf(" %[^\n]", c.crimeType);
    printf("Date: ");
    scanf("%s", c.date);
    printf("Status (Open/Closed): ");
    scanf("%s", c.status);
    printf("Priority (Low/Medium/High): ");
    scanf("%s", c.priority);

    fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
            c.caseID, c.title, c.crimeType, c.date, c.status, c.priority);

    fclose(fp);
    printf("Case Added Successfully!\n");
}

void viewCases() {
    struct Case c;
    FILE *fp = fopen("cases.txt", "r");

    printf("\n===== CASE LIST =====\n");

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &c.caseID, c.title, c.crimeType,
                  c.date, c.status, c.priority) != EOF) {

        printf("\nID: %d\nTitle: %s\nCrime: %s\nDate: %s\nStatus: %s\nPriority: %s\n",
               c.caseID, c.title, c.crimeType, c.date, c.status, c.priority);
    }

    fclose(fp);
}

void searchCase() {
    int id, found = 0;
    struct Case c;
    FILE *fp = fopen("cases.txt", "r");

    printf("Enter Case ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &c.caseID, c.title, c.crimeType,
                  c.date, c.status, c.priority) != EOF) {

        if (c.caseID == id) {
            printf("\nCase Found!\nTitle: %s\nCrime: %s\nStatus: %s\n",
                   c.title, c.crimeType, c.status);
            found = 1;
        }
    }

    if (!found)
        printf("Case Not Found!\n");

    fclose(fp);
}

void updateCaseStatus() {
    int id, found = 0;
    struct Case c;
    FILE *fp = fopen("cases.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Case ID to update: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &c.caseID, c.title, c.crimeType,
                  c.date, c.status, c.priority) != EOF) {

        if (c.caseID == id) {
            printf("Enter new Status (Open/Closed): ");
            scanf("%s", c.status);
            found = 1;
        }

        fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
                c.caseID, c.title, c.crimeType,
                c.date, c.status, c.priority);
    }

    fclose(fp);
    fclose(temp);

    remove("cases.txt");
    rename("temp.txt", "cases.txt");

    if (found)
        printf("Case Updated Successfully!\n");
    else
        printf("Case Not Found!\n");
}

void deleteCase() {
    int id, found = 0;
    struct Case c;
    FILE *fp = fopen("cases.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Case ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &c.caseID, c.title, c.crimeType,
                  c.date, c.status, c.priority) != EOF) {

        if (c.caseID != id) {
            fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
                    c.caseID, c.title, c.crimeType,
                    c.date, c.status, c.priority);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("cases.txt");
    rename("temp.txt", "cases.txt");

    if (found)
        printf("Case Deleted Successfully!\n");
    else
        printf("Case Not Found!\n");
}

/* ================= SUSPECT MANAGEMENT ================= */

void addSuspect() {
    struct Suspect s;
    FILE *fp = fopen("suspects.txt", "a");

    printf("\nEnter Suspect ID: ");
    scanf("%d", &s.suspectID);
    printf("Name: ");
    scanf(" %[^\n]", s.name);
    printf("Age: ");
    scanf("%d", &s.age);
    printf("Address: ");
    scanf(" %[^\n]", s.address);
    printf("Criminal History (Yes/No): ");
    scanf("%s", s.criminalHistory);
    printf("Linked Case ID: ");
    scanf("%d", &s.linkedCaseID);

    fprintf(fp, "%d|%s|%d|%s|%s|%d\n",
            s.suspectID, s.name, s.age,
            s.address, s.criminalHistory,
            s.linkedCaseID);

    fclose(fp);
    printf("Suspect Added Successfully!\n");
}

void viewSuspectsByCase() {
    int caseID;
    struct Suspect s;
    FILE *fp = fopen("suspects.txt", "r");

    printf("Enter Case ID: ");
    scanf("%d", &caseID);

    while (fscanf(fp, "%d|%[^|]|%d|%[^|]|%[^|]|%d\n",
                  &s.suspectID, s.name, &s.age,
                  s.address, s.criminalHistory,
                  &s.linkedCaseID) != EOF) {

        if (s.linkedCaseID == caseID) {
            printf("\nID: %d\nName: %s\nAge: %d\nHistory: %s\n",
                   s.suspectID, s.name, s.age, s.criminalHistory);
        }
    }

    fclose(fp);
}

/* ================= EVIDENCE MANAGEMENT ================= */

void addEvidence() {
    struct Evidence e;
    FILE *fp = fopen("evidence.txt", "a");

    printf("\nEnter Evidence ID: ");
    scanf("%d", &e.evidenceID);
    printf("Type: ");
    scanf(" %[^\n]", e.type);
    printf("Description: ");
    scanf(" %[^\n]", e.description);
    printf("Linked Case ID: ");
    scanf("%d", &e.linkedCaseID);

    fprintf(fp, "%d|%s|%s|%d\n",
            e.evidenceID, e.type,
            e.description, e.linkedCaseID);

    fclose(fp);
    printf("Evidence Added Successfully!\n");
}

void viewEvidenceByCase() {
    int caseID;
    struct Evidence e;
    FILE *fp = fopen("evidence.txt", "r");

    printf("Enter Case ID: ");
    scanf("%d", &caseID);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%d\n",
                  &e.evidenceID, e.type,
                  e.description,
                  &e.linkedCaseID) != EOF) {

        if (e.linkedCaseID == caseID) {
            printf("\nID: %d\nType: %s\nDescription: %s\n",
                   e.evidenceID, e.type, e.description);
        }
    }

    fclose(fp);
}

/* ================= REPORT ================= */

void generateReport() {
    int caseID;
    struct Suspect s;
    struct Evidence e;
    int suspectCount = 0, evidenceCount = 0;

    printf("Enter Case ID: ");
    scanf("%d", &caseID);

    FILE *fs = fopen("suspects.txt", "r");
    while (fscanf(fs, "%d|%[^|]|%d|%[^|]|%[^|]|%d\n",
                  &s.suspectID, s.name, &s.age,
                  s.address, s.criminalHistory,
                  &s.linkedCaseID) != EOF) {
        if (s.linkedCaseID == caseID)
            suspectCount++;
    }
    fclose(fs);

    FILE *fe = fopen("evidence.txt", "r");
    while (fscanf(fe, "%d|%[^|]|%[^|]|%d\n",
                  &e.evidenceID, e.type,
                  e.description,
                  &e.linkedCaseID) != EOF) {
        if (e.linkedCaseID == caseID)
            evidenceCount++;
    }
    fclose(fe);

    printf("\n===== INVESTIGATION REPORT =====\n");
    printf("Case ID: %d\n", caseID);
    printf("Total Suspects: %d\n", suspectCount);
    printf("Total Evidence: %d\n", evidenceCount);
    printf("=================================\n");
}

/* ================= MAIN MENU ================= */

void mainMenu() {
    int choice;

    do {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Add Case\n");
        printf("2. View Cases\n");
        printf("3. Search Case\n");
        printf("4. Update Case Status\n");
        printf("5. Delete Case\n");
        printf("6. Add Suspect\n");
        printf("7. View Suspects by Case\n");
        printf("8. Add Evidence\n");
        printf("9. View Evidence by Case\n");
        printf("10. Generate Report\n");
        printf("11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addCase(); break;
            case 2: viewCases(); break;
            case 3: searchCase(); break;
            case 4: updateCaseStatus(); break;
            case 5: deleteCase(); break;
            case 6: addSuspect(); break;
            case 7: viewSuspectsByCase(); break;
            case 8: addEvidence(); break;
            case 9: viewEvidenceByCase(); break;
            case 10: generateReport(); break;
            case 11: printf("Exiting...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 11);
}

/* ================= MAIN FUNCTION ================= */

int main() {
    if (login()) {
        mainMenu();
    } else {
        printf("Access Denied!\n");
    }
    return 0;
}
