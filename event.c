#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Event {
    int id;
    char name[50];
    char date[15];
    char venue[50];
};

void addEvent() {
    FILE *fp;
    struct Event e;

    fp = fopen("events.dat", "ab");

    printf("Enter Event ID: ");
    scanf("%d", &e.id);
    getchar();

    printf("Enter Event Name: ");
    gets(e.name);

    printf("Enter Event Date (DD/MM/YYYY): ");
    gets(e.date);

    printf("Enter Event Venue: ");
    gets(e.venue);

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);

    printf("\nEvent Added Successfully!\n");
}

void viewEvents() {
    FILE *fp;
    struct Event e;

    fp = fopen("events.dat", "rb");

    if (fp == NULL) {
        printf("\nNo Events Found!\n");
        return;
    }

    printf("\n--- Event List ---\n");
    while (fread(&e, sizeof(e), 1, fp)) {
        printf("\nID: %d", e.id);
        printf("\nName: %s", e.name);
        printf("\nDate: %s", e.date);
        printf("\nVenue: %s\n", e.venue);
    }

    fclose(fp);
}

void searchEvent() {
    FILE *fp;
    struct Event e;
    int id, found = 0;

    fp = fopen("events.dat", "rb");
    printf("Enter Event ID to Search: ");
    scanf("%d", &id);

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.id == id) {
            printf("\nEvent Found!");
            printf("\nName: %s", e.name);
            printf("\nDate: %s", e.date);
            printf("\nVenue: %s\n", e.venue);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nEvent Not Found!");

    fclose(fp);
}

void deleteEvent() {
    FILE *fp, *temp;
    struct Event e;
    int id, found = 0;

    fp = fopen("events.dat", "rb");
    temp = fopen("temp.dat", "wb");

    printf("Enter Event ID to Delete: ");
    scanf("%d", &id);

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.id != id)
            fwrite(&e, sizeof(e), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("events.dat");
    rename("temp.dat", "events.dat");

    if (found)
        printf("\nEvent Deleted Successfully!");
    else
        printf("\nEvent Not Found!");
}

int main() {
    int choice;

    do {
        printf("\n\n--- Event Management System ---");
        printf("\n1. Add Event");
        printf("\n2. View Events");
        printf("\n3. Search Event");
        printf("\n4. Delete Event");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEvent(); break;
            case 2: viewEvents(); break;
            case 3: searchEvent(); break;
            case 4: deleteEvent(); break;
            case 5: exit(0);
            default: printf("\nInvalid Choice!");
        }
    } while (1);

    return 0;
}