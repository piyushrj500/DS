#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int id;
    char crop[20];
    int moisture;
    int rain_forecast; 
    struct Node *next;
} Field;

Field *head = NULL;

void add_field() {
    Field *new_node = (Field*)malloc(sizeof(Field));
    if (!new_node) return;

    printf("Enter Field ID: ");
    scanf("%d", &new_node->id);
    printf("Enter Crop Type: ");
    scanf("%s", new_node->crop);
    printf("Enter Soil Moisture (%%): ");
    scanf("%d", &new_node->moisture);
    printf("Rain Forecast (1 for Yes, 0 for No): ");
    scanf("%d", &new_node->rain_forecast);
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        Field *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void generate_schedule() {
    Field *ptr = head;
    if (ptr == NULL) {
        printf("No fields to analyze.\n");
        return;
    }

    printf("\n--- Irrigation Schedule ---\n");
    while (ptr != NULL) {
        int threshold = 50;
        
        if (strcmp(ptr->crop, "Rice") == 0) threshold = 75;
        else if (strcmp(ptr->crop, "Cotton") == 0) threshold = 40;
        else if (strcmp(ptr->crop, "Wheat") == 0) threshold = 45;

        if (ptr->rain_forecast == 1) {
            printf("Field %d (%s): SKIP WATERING (Rain Expected)\n", ptr->id, ptr->crop);
        } else if (ptr->moisture < threshold) {
            printf("Field %d (%s): TURN ON IRRIGATION (Moisture %d%% < %d%%)\n", 
                   ptr->id, ptr->crop, ptr->moisture, threshold);
        } else {
            printf("Field %d (%s): NO ACTION NEEDED (Moisture Sufficient)\n", ptr->id, ptr->crop);
        }
        ptr = ptr->next;
    }
}

int main() {
    int choice;
    while (1) {
        printf("\n1. Add Field\n2. Analyze & Schedule\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_field();
                break;
            case 2:
                generate_schedule();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}