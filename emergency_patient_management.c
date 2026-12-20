#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CRITICAL 1
#define MODERATE 2
#define LOW 3

typedef struct Patient {
    int id;
    char name[50];
    int priority; /* 1 = CRITICAL, 2 = MODERATE, 3 = LOW */
    struct Patient *next;
} Patient;

Patient *head = NULL; /* List is always kept sorted by priority */

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static int readInt(const char *prompt, int *out) {
    printf("%s", prompt);
    while (scanf("%d", out) != 1) {
        if (feof(stdin)) return 0;
        clearInputBuffer();
        printf("Invalid number. Try again: ");
    }
    clearInputBuffer();
    return 1;
}

static void readName(char *buf, size_t size) {
    while (1) {
        printf("Enter Name: ");
        if (!fgets(buf, (int)size, stdin)) {
            buf[0] = '\0';
            return;
        }
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
            len--;
        } else {
            clearInputBuffer();
        }
        if (len > 0) return;
        printf("Name cannot be empty.\n");
    }
}

const char *levelName(int p) {
    switch (p) {
        case CRITICAL: return "CRITICAL";
        case MODERATE: return "MODERATE";
        default:       return "LOW";
    }
}

int readLevel(void) {
    int c = LOW;
    printf("Emergency level (1-CRITICAL, 2-MODERATE, 3-LOW): ");
    while (scanf("%d", &c) != 1 || c < 1 || c > 3) {
        if (feof(stdin)) return LOW;
        clearInputBuffer();
        printf("Invalid. Enter 1, 2 or 3: ");
    }
    clearInputBuffer();
    return c;
}

/* Stable sorted insertion: new node goes after existing same-priority nodes */
void insertSorted(Patient *n) {
    if (head == NULL || n->priority < head->priority) {
        n->next = head;
        head = n;
        return;
    }
    Patient *cur = head;
    while (cur->next != NULL && cur->next->priority <= n->priority) {
        cur = cur->next;
    }
    n->next = cur->next;
    cur->next = n;
}

Patient *findById(int id) {
    for (Patient *p = head; p != NULL; p = p->next) {
        if (p->id == id) return p;
    }
    return NULL;
}

/* Remove node from list WITHOUT freeing it */
Patient *unlink_node(int id) {
    Patient *cur = head;
    Patient *prev = NULL;
    while (cur != NULL && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return NULL;
    if (prev == NULL) head = cur->next;
    else prev->next = cur->next;
    cur->next = NULL;
    return cur;
}

void registerPatient(void) {
    int id = 0;
    if (!readInt("Enter Patient ID: ", &id)) return;
    if (findById(id)) {
        printf("A patient with this ID already exists.\n");
        return;
    }

    Patient *n = (Patient *)malloc(sizeof(Patient));
    if (n == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    n->id = id;
    readName(n->name, sizeof(n->name));
    n->priority = readLevel();
    n->next = NULL;
    insertSorted(n);
    printf("Patient registered successfully.\n");
}

void searchPatient(void) {
    int id = 0;
    if (!readInt("Enter Patient ID: ", &id)) return;
    Patient *p = findById(id);
    if (!p) {
        printf("Patient not found.\n");
        return;
    }
    printf("\nPatient ID: %d\nName: %s\nEmergency: %s\nPriority: %d\n",
           p->id, p->name, levelName(p->priority), p->priority);
}

void displayAll(void) {
    if (!head) {
        printf("No patients registered.\n");
        return;
    }
    printf("\n%-8s %-20s %-10s\n", "ID", "Name", "Emergency");
    printf("----------------------------------------\n");
    for (Patient *p = head; p != NULL; p = p->next) {
        printf("%-8d %-20s %-10s\n", p->id, p->name, levelName(p->priority));
    }
}

void displayPriorityList(void) {
    if (!head) {
        printf("No patients registered.\n");
        return;
    }
    printf("\n===== EMERGENCY PRIORITY LIST =====\n");
    for (Patient *p = head; p != NULL; p = p->next) {
        printf("\nPatient ID: %d\nName: %s\nEmergency: %s\nPriority: %d\n",
               p->id, p->name, levelName(p->priority), p->priority);
    }
}

void updatePatient(void) {
    int id = 0;
    if (!readInt("Enter Patient ID to update: ", &id)) return;
    Patient *n = unlink_node(id);
    if (!n) {
        printf("Patient not found.\n");
        return;
    }
    readName(n->name, sizeof(n->name));
    n->priority = readLevel();
    insertSorted(n);
    printf("Patient updated successfully.\n");
}

void dischargePatient(void) {
    int id = 0;
    if (!readInt("Enter Patient ID to discharge: ", &id)) return;
    Patient *n = unlink_node(id);
    if (!n) {
        printf("Patient not found.\n");
        return;
    }
    printf("Patient %s discharged.\n", n->name);
    free(n);
}

void freeAll(void) {
    while (head != NULL) {
        Patient *t = head;
        head = head->next;
        free(t);
    }
}

int main(void) {
    int choice = 0;
    do {
        printf("\n===== EMERGENCY PATIENT MANAGEMENT =====\n\n");
        printf("1. Register Patient\n");
        printf("2. Search Patient by ID\n");
        printf("3. Display All Patients\n");
        printf("4. Display Emergency-Wise Priority List\n");
        printf("5. Update Patient Details\n");
        printf("6. Discharge Patient\n");
        printf("7. Exit\n\n");

        if (!readInt("Enter choice: ", &choice)) {
            freeAll();
            printf("\nAll memory freed. Goodbye!\n");
            return 0;
        }

        switch (choice) {
            case 1: registerPatient(); break;
            case 2: searchPatient(); break;
            case 3: displayAll(); break;
            case 4: displayPriorityList(); break;
            case 5: updatePatient(); break;
            case 6: dischargePatient(); break;
            case 7: freeAll(); printf("All memory freed. Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 7);

    return 0;
}
