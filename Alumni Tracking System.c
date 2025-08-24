#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for an Alumni
typedef struct Alumni {
    int id;
    char name[50];
    char department[30];
    int yearOfGraduation;
    char currentOccupation[50];
    struct Alumni* next;
} Alumni;

// Function prototypes
Alumni* createAlumni(int id, char* name, char* department, int yearOfGraduation, char* currentOccupation);
void insertAlumni(Alumni** head, int id, char* name, char* department, int yearOfGraduation, char* currentOccupation);
void displayAlumni(Alumni* head);
void searchAlumniById(Alumni* head, int id);
void searchAlumniByName(Alumni* head, char* name);
void deleteAlumni(Alumni** head, int id);
void reverseDisplay(Alumni* head);
Alumni* cloneAlumniList(Alumni* head);
void displayDepartmentWise(Alumni* head, char* department);

// Create a new Alumni node
Alumni* createAlumni(int id, char* name, char* department, int yearOfGraduation, char* currentOccupation) {
    Alumni* newAlumni = (Alumni*)malloc(sizeof(Alumni));
    newAlumni->id = id;
    strcpy(newAlumni->name, name);
    strcpy(newAlumni->department, department);
    newAlumni->yearOfGraduation = yearOfGraduation;
    strcpy(newAlumni->currentOccupation, currentOccupation);
    newAlumni->next = NULL;
    return newAlumni;
}

// Insert a new Alumni at the end of the list
void insertAlumni(Alumni** head, int id, char* name, char* department, int yearOfGraduation, char* currentOccupation) {
    Alumni* newAlumni = createAlumni(id, name, department, yearOfGraduation, currentOccupation);
    if (*head == NULL) {
        *head = newAlumni;
        return;
    }
    Alumni* last = *head;
    while (last->next) {
        last = last->next;
    }
    last->next = newAlumni;
}

// Display all Alumni in the list
void displayAlumni(Alumni* head) {
    while (head) {
        printf("ID: %d, Name: %s, Department: %s, Year of Graduation: %d, Current Occupation: %s\n", 
               head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
        head = head->next;
    }
}

// Search for an Alumni by ID
void searchAlumniById(Alumni* head, int id) {
    while (head) {
        if (head->id == id) {
            printf("ID: %d, Name: %s, Department: %s, Year of Graduation: %d, Current Occupation: %s\n", 
                   head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
            return;
        }
        head = head->next;
    }
    printf("Alumni not found\n");
}

// Search for an Alumni by Name
void searchAlumniByName(Alumni* head, char* name) {
    while (head) {
        if (strcmp(head->name, name) == 0) {
            printf("ID: %d, Name: %s, Department: %s, Year of Graduation: %d, Current Occupation: %s\n", 
                   head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
            return;
        }
        head = head->next;
    }
    printf("Alumni not found\n");
}

// Delete an Alumni by ID
void deleteAlumni(Alumni** head, int id) {
    if (*head == NULL) return;
    if ((*head)->id == id) {
        Alumni* temp = *head;
        *head = (*head)->next;
        free(temp);
        return;
    }
    Alumni* current = *head;
    while (current->next) {
        if (current->next->id == id) {
            Alumni* temp = current->next;
            current->next->next;
            free(temp);
            return;
        }
        current = current->next;
    }
}
// Display Alumni list in reverse order
void reverseDisplay(Alumni* head) {
    if (head == NULL) return;
    reverseDisplay(head->next);
    printf("ID: %d, Name: %s, Department: %s, Year of Graduation: %d, Current Occupation: %s\n", 
           head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
}

// Clone the Alumni list
Alumni* cloneAlumniList(Alumni* head) {
    if (head == NULL) return NULL;
    Alumni* newHead = createAlumni(head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
    Alumni* current = head->next;
    Alumni* newCurrent = newHead;
    while (current) {
        newCurrent->next = createAlumni(current->id, current->name, current->department, current->yearOfGraduation, current->currentOccupation);
        newCurrent = newCurrent->next;
        current = current->next;
    }
    return newHead;
}

// Display Alumni list department-wise
void displayDepartmentWise(Alumni* head, char* department) {
    while (head) {
        if (strcmp(head->department, department) == 0) {
            printf("ID: %d, Name: %s, Department: %s, Year of Graduation: %d, Current Occupation: %s\n", 
                   head->id, head->name, head->department, head->yearOfGraduation, head->currentOccupation);
        }
        head = head->next;
    }
}

int main() {
    Alumni* head = NULL;
    int choice;
    while (1) {
        printf("Alumni Tracking System\n");
        printf("1. Insert Alumni\n");
        printf("2. Display Alumni\n");
        printf("3. Search Alumni by ID\n");
        printf("4. Search Alumni by Name\n");
        printf("5. Delete Alumni\n");
        printf("6. Display Alumni in Reverse Order\n");
        printf("7. Clone Alumni List\n");
        printf("8. Display Alumni Department-wise\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                int id, yearOfGraduation;
                char name[50], department[30], currentOccupation[50];
                printf("Enter Alumni ID: ");
                scanf("%d", &id);
                printf("Enter Alumni Name: ");
                scanf("%s", name);
                printf("Enter Alumni Department: ");
                scanf("%s", department);
                printf("Enter Year of Graduation: ");
                scanf("%d", &yearOfGraduation);
                printf("Enter Current Occupation: ");
                scanf("%s", currentOccupation);
                insertAlumni(&head, id, name, department, yearOfGraduation, currentOccupation);
                break;
            }
            case 2:
                displayAlumni(head);
                break;
            case 3: {
                int id;
                printf("Enter Alumni ID: ");
                scanf("%d", &id);
                searchAlumniById(head, id);
                break;
            }
            case 4: {
                char name[50];
                printf("Enter Alumni Name: ");
                scanf("%s", name);
                searchAlumniByName(head, name);
                break;
            }
            case 5: {
                int id;
                printf("Enter Alumni ID: ");
                scanf("%d", &id);
                deleteAlumni(&head, id);
                break;
            }
            case 6:
                reverseDisplay(head);
                break;
            case 7: {
                Alumni* clonedList = cloneAlumniList(head);
                printf("Cloned Alumni List:\n");
                displayAlumni(clonedList);
                break;
            }
            case 8: {
                char department[30];
                printf("Enter Department: ");
                scanf("%s", department);
                displayDepartmentWise(head, department);
                break;
            }
            case 9:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}
