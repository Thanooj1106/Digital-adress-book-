#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CONTACTS 2000
#define CONTACTS_FILE "contacts.dat"

typedef struct {
    int id;
    char name[100];
    char address[200];
    char email[100];
    char phone[20];
    time_t created_at;
} Contact;

Contact contacts[MAX_CONTACTS];
int contact_count = 0;
int next_id = 1;

/* ------------------ Function Declarations ------------------ */
void loadContacts();
void saveContacts();
void createBackup();
void addContact();
void editContact();
void searchContact();
void deleteContact();
void viewContacts();
void sortContacts();
int compareNames(const void *a, const void *b);
void displayMenu();
int getChoice();
void clearInputBuffer();
int str_case_contains(const char *text, const char *pattern);

/* ------------------ Utility ------------------ */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int str_case_contains(const char *text, const char *pattern) {
    char t[300], p[100];
    int i;

    strncpy(t, text, sizeof(t) - 1);
    t[sizeof(t) - 1] = '\0';
    strncpy(p, pattern, sizeof(p) - 1);
    p[sizeof(p) - 1] = '\0';

    for (i = 0; t[i]; i++) t[i] = (char)tolower((unsigned char)t[i]);
    for (i = 0; p[i]; i++) p[i] = (char)tolower((unsigned char)p[i]);

    return strstr(t, p) != NULL;
}

/* ------------------ File Operations ------------------ */
void loadContacts() {
    FILE *fp = fopen(CONTACTS_FILE, "rb");
    if (!fp) {
        printf("No contacts file found. Starting fresh.\n");
        return;
    }

    contact_count = 0;
    while (fread(&contacts[contact_count], sizeof(Contact), 1, fp) == 1) {
        if (contact_count < MAX_CONTACTS) {
            if (contacts[contact_count].id >= next_id) {
                next_id = contacts[contact_count].id + 1;
            }
            contact_count++;
        }
    }
    fclose(fp);
    printf("Loaded %d contacts from file.\n", contact_count);
}

void saveContacts() {
    FILE *fp = fopen(CONTACTS_FILE, "wb");
    if (!fp) {
        printf("Error: Cannot save contacts!\n");
        return;
    }
    if (fwrite(contacts, sizeof(Contact), contact_count, fp) != (size_t)contact_count) {
        printf("Error while saving contacts.\n");
    } else {
        printf("Saved %d contacts successfully.\n", contact_count);
    }
    fclose(fp);
}

void createBackup() {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char filename[100];

    strftime(filename, sizeof(filename), "contacts_backup_%Y%m%d_%H%M%S.dat", tm_info);

    FILE *src = fopen(CONTACTS_FILE, "rb");
    if (!src) {
        printf("No main contacts file to backup.\n");
        return;
    }
    FILE *dest = fopen(filename, "wb");
    if (!dest) {
        printf("Backup file could not be created.\n");
        fclose(src);
        return;
    }

    Contact temp;
    int count = 0;
    while (fread(&temp, sizeof(Contact), 1, src) == 1) {
        fwrite(&temp, sizeof(Contact), 1, dest);
        count++;
    }
    fclose(src);
    fclose(dest);
    printf("Backup created: %s (%d contacts)\n", filename, count);
}

/* ------------------ Contact Operations ------------------ */
void addContact() {
    if (contact_count >= MAX_CONTACTS) {
        printf("Maximum %d contacts reached!\n", MAX_CONTACTS);
        return;
    }

    Contact *c = &contacts[contact_count];
    c->id = next_id++;
    c->created_at = time(NULL);

    printf("\nAdding New Contact\n");
    printf("ID: %d\n", c->id);

    printf("Enter Name: ");
    clearInputBuffer();
    fgets(c->name, sizeof(c->name), stdin);
    c->name[strcspn(c->name, "\n")] = '\0';

    printf("Enter Address: ");
    fgets(c->address, sizeof(c->address), stdin);
    c->address[strcspn(c->address, "\n")] = '\0';

    printf("Enter Email: ");
    fgets(c->email, sizeof(c->email), stdin);
    c->email[strcspn(c->email, "\n")] = '\0';

    printf("Enter Phone: ");
    fgets(c->phone, sizeof(c->phone), stdin);
    c->phone[strcspn(c->phone, "\n")] = '\0';

    contact_count++;
    printf("Contact added. Total: %d\n", contact_count);
}

void editContact() {
    int id;
    printf("Enter Contact ID to edit: ");
    scanf("%d", &id);
    clearInputBuffer();

    int index = -1;
    for (int i = 0; i < contact_count; i++) {
        if (contacts[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Contact ID %d not found.\n", id);
        return;
    }

    Contact *c = &contacts[index];
    char input[200];

    printf("Editing Contact ID: %d (%s)\n", c->id, c->name);

    printf("New Name (Enter to keep current): ");
    fgets(input, sizeof(input), stdin);
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strcpy(c->name, input);
    }

    printf("New Address (Enter to keep current): ");
    fgets(input, sizeof(input), stdin);
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strcpy(c->address, input);
    }

    printf("New Email (Enter to keep current): ");
    fgets(input, sizeof(input), stdin);
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strcpy(c->email, input);
    }

    printf("New Phone (Enter to keep current): ");
    fgets(input, sizeof(input), stdin);
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strcpy(c->phone, input);
    }

    printf("Contact updated.\n");
}

void searchContact() {
    char query[100];
    printf("Enter name/email/phone to search: ");
    clearInputBuffer();
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    int found = 0;
    printf("\nSearch Results for '%s':\n", query);
    printf("%-5s %-20s %-15s %-25s\n", "ID", "Name", "Phone", "Email");

    for (int i = 0; i < contact_count; i++) {
        if (str_case_contains(contacts[i].name, query) ||
            str_case_contains(contacts[i].email, query) ||
            str_case_contains(contacts[i].phone, query)) {

            printf("%-5d %-20s %-15s %-25s\n",
                   contacts[i].id,
                   contacts[i].name,
                   contacts[i].phone,
                   contacts[i].email);
            found++;
        }
    }

    if (!found) {
        printf("No contacts found.\n");
    } else {
        printf("Total found: %d\n", found);
    }
}

void deleteContact() {
    int id;
    char confirm;
    printf("Enter Contact ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();

    int index = -1;
    for (int i = 0; i < contact_count; i++) {
        if (contacts[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Contact ID %d not found.\n", id);
        return;
    }

    printf("Delete '%s' (ID %d)? (y/n): ", contacts[index].name, id);
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = index; i < contact_count - 1; i++) {
            contacts[i] = contacts[i + 1];
        }
        contact_count--;
        printf("Contact deleted. Total: %d\n", contact_count);
    } else {
        printf("Deletion cancelled.\n");
    }
}

/* ------------------ Sorting & View ------------------ */
int compareNames(const void *a, const void *b) {
    const Contact *c1 = (const Contact *)a;
    const Contact *c2 = (const Contact *)b;
    return stricmp(c1->name, c2->name);  /* Dev-C++ / Windows has stricmp */
}

void sortContacts() {
    qsort(contacts, contact_count, sizeof(Contact), compareNames);
}

void viewContacts() {
    if (contact_count == 0) {
        printf("No contacts to display.\n");
        return;
    }

    sortContacts();
    printf("\nAddress Book (%d contacts)\n", contact_count);
    printf("%-5s %-25s %-15s %-25s\n", "ID", "Name", "Phone", "Email");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < contact_count; i++) {
        printf("%-5d %-25s %-15s %-25s\n",
               contacts[i].id,
               contacts[i].name,
               contacts[i].phone,
               contacts[i].email);
    }
}

/* ------------------ Menu ------------------ */
void displayMenu() {
    printf("\n================= Digital Address Book =================\n");
    printf("Total Contacts: %d / %d   Next ID: %d\n", contact_count, MAX_CONTACTS, next_id);
    printf("1. Add New Contact\n");
    printf("2. Edit Contact\n");
    printf("3. Search Contacts\n");
    printf("4. Delete Contact\n");
    printf("5. View All Contacts (Sorted)\n");
    printf("6. Create Backup\n");
    printf("0. Exit and Save\n");
    printf("========================================================\n");
    printf("Enter your choice: ");
}

int getChoice() {
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    return choice;
}

/* ------------------ Main ------------------ */
int main() {
    int choice;
    printf("Initializing Digital Address Book...\n");
    loadContacts();

    do {
        displayMenu();
        choice = getChoice();

        switch (choice) {
            case 1: addContact(); break;
            case 2: editContact(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: viewContacts(); break;
            case 6: createBackup(); break;
            case 0:
                printf("Saving and exiting...\n");
                saveContacts();
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
