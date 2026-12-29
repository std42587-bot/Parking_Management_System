
#include <stdio.h>
#include <string.h>

#define MAX 50

// 2D character array for vehicle categories
char vehicleTypes[3][10] = {
    "Bike", "Car", "Van"
};

// Structure for vehicle information
struct Vehicle {
    char plate[20];
    int type;
    int entryHour;
};

// Function declarations
int loadVehicles(struct Vehicle v[]);
void saveVehicles(struct Vehicle v[], int count);
void vehicleEntry(struct Vehicle v[], int *count);
void vehicleExit(struct Vehicle v[], int *count);
void displayVehicles(struct Vehicle v[], int count);
void displaySpaces(int count);
struct Vehicle *findVehicle(
    struct Vehicle v[], int count, char plate[]);
int calculateCharge(int type, int duration);


// Load saved parking records
int loadVehicles(struct Vehicle v[]) {

    FILE *fp;
    int count = 0;

    fp = fopen("parking_data.txt", "r");

    if (fp == NULL) {
        return 0;
    }

    while (count < MAX &&
           fscanf(fp, "%19s %d %d",
                  v[count].plate,
                  &v[count].type,
                  &v[count].entryHour) == 3) {

        if (v[count].type >= 1 &&
            v[count].type <= 3 &&
            v[count].entryHour >= 0 &&
            v[count].entryHour <= 23) {
            count++;
        }
    }

    fclose(fp);

    return count;
}


// Save active parking records
void saveVehicles(struct Vehicle v[], int count) {

    FILE *fp;
    int i;

    fp = fopen("parking_data.txt", "w");

    if (fp == NULL) {
        printf("Error saving parking records!\n");
        return;
    }

    for (i = 0; i < count; i++) {

        fprintf(fp, "%s %d %d\n",
                v[i].plate,
                v[i].type,
                v[i].entryHour);
    }

    fclose(fp);
}


// Find vehicle using registration number
struct Vehicle *findVehicle(
    struct Vehicle v[], int count, char plate[]) {

    int i;

    for (i = 0; i < count; i++) {

        if (strcmp(v[i].plate, plate) == 0) {
            return &v[i];
        }
    }

    return NULL;
}


// Register a new vehicle
void vehicleEntry(struct Vehicle v[], int *count) {

    int type, hour;

    char plate[20];

    if (*count >= MAX) {
        printf("\nParking is FULL!\n");
        return;
    }

    printf("\nEnter Vehicle Registration Number: ");
    scanf("%19s", plate);

    if (findVehicle(v, *count, plate) != NULL) {

        printf("\nVehicle is already parked!\n");
        return;
    }

    printf("\nSelect Vehicle Category:\n");
    printf("1. Bike\n");
    printf("2. Car\n");
    printf("3. Van\n");

    printf("Enter choice: ");
    scanf("%d", &type);

    if (type < 1 || type > 3) {

        printf("\nInvalid vehicle category!\n");
        return;
    }

    printf("Enter Entry Hour (0-23): ");
    scanf("%d", &hour);

    if (hour < 0 || hour > 23) {

        printf("\nInvalid entry time!\n");
        return;
    }

    strcpy(v[*count].plate, plate);

    v[*count].type = type;

    v[*count].entryHour = hour;

    (*count)++;

    saveVehicles(v, *count);

    printf("\nVehicle Successfully Registered!\n");
    printf("Registration: %s\n", plate);
    printf("Category: %s\n", vehicleTypes[type - 1]);

    displaySpaces(*count);
}


// Calculate parking charges
int calculateCharge(int type, int duration) {

    int rate;

    switch (type) {

        case 1:
            rate = 30;
            break;

        case 2:
            rate = 60;
            break;

        case 3:
            rate = 100;
            break;

        default:
            rate = 0;
    }

    return rate * duration;
}


// Process vehicle exit
void vehicleExit(struct Vehicle v[], int *count) {

    char plate[20];

    int exitHour;
    int duration;
    int charge;
    int index;
    int i;

    struct Vehicle *found;

    FILE *fp;

    if (*count == 0) {

        printf("\nNo vehicles are currently parked!\n");
        return;
    }

    printf("\nEnter Vehicle Registration Number: ");
    scanf("%19s", plate);

    found = findVehicle(v, *count, plate);

    if (found == NULL) {

        printf("\nVehicle not found!\n");
        return;
    }

    printf("Enter Exit Hour (0-23): ");
    scanf("%d", &exitHour);

    if (exitHour < 0 || exitHour > 23) {

        printf("\nInvalid exit time!\n");
        return;
    }

    duration = exitHour - found->entryHour;

    // Handle overnight parking
    if (duration <= 0) {
        duration += 24;
    }

    charge = calculateCharge(found->type, duration);

    printf("\n========== PARKING BILL ==========\n");

    printf("Registration Number: %s\n", found->plate);

    printf("Vehicle Category: %s\n",
           vehicleTypes[found->type - 1]);

    printf("Entry Hour: %d\n", found->entryHour);

    printf("Exit Hour: %d\n", exitHour);

    printf("Parking Duration: %d Hours\n", duration);

    printf("Total Parking Fee: Rs. %d\n", charge);

    printf("==================================\n");

    // Save completed transaction
    fp = fopen("parking_history.txt", "a");

    if (fp != NULL) {

        fprintf(fp, "%s %s %d %d\n",
                found->plate,
                vehicleTypes[found->type - 1],
                duration,
                charge);

        fclose(fp);
    }

    // Find array index
    index = found - v;

    // Remove exited vehicle
    for (i = index; i < *count - 1; i++) {

        v[i] = v[i + 1];
    }

    (*count)--;

    saveVehicles(v, *count);

    printf("\nVehicle Exit Successfully Recorded!\n");

    displaySpaces(*count);
}


// Display currently parked vehicles
void displayVehicles(struct Vehicle v[], int count) {

    int i;

    if (count == 0) {

        printf("\nParking Area is Empty!\n");
        return;
    }

    printf("\n========== PARKED VEHICLES ==========\n");

    printf("%-20s %-12s %-12s\n",
           "Registration", "Category", "Entry Hour");

    for (i = 0; i < count; i++) {

        printf("%-20s %-12s %-12d\n",
               v[i].plate,
               vehicleTypes[v[i].type - 1],
               v[i].entryHour);
    }

    printf("=====================================\n");

    displaySpaces(count);
}


// Display available parking spaces
void displaySpaces(int count) {

    printf("\nTotal Parking Spaces: %d\n", MAX);

    printf("Occupied Spaces: %d\n", count);

    printf("Available Spaces: %d\n", MAX - count);
}


// Main function
int main() {

    struct Vehicle vehicles[MAX];

    int count;
    int choice;

    // Load existing records
    count = loadVehicles(vehicles);

    printf("\n");
    printf("====================================\n");
    printf("     SMART PARKING MANAGEMENT\n");
    printf("====================================\n");

    // Main menu
    do {

        printf("\n\n========== MAIN MENU ==========\n");

        printf("1. Vehicle Entry\n");

        printf("2. Vehicle Exit\n");

        printf("3. View Parked Vehicles\n");

        printf("4. View Parking Spaces\n");

        printf("5. Exit Program\n");

        printf("===============================\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Program terminated.\n");
            break;
        }

        switch (choice) {

            case 1:
                vehicleEntry(vehicles, &count);
                break;

            case 2:
                vehicleExit(vehicles, &count);
                break;

            case 3:
                displayVehicles(vehicles, count);
                break;

            case 4:
                displaySpaces(count);
                break;

            case 5:
                saveVehicles(vehicles, count);

                printf("\nParking Records Saved!\n");
                printf("Thank You for Using Our System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 5);

    return 0;
}

