bus_reservation_system.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Bus {
    int busNo;
    char source[30];
    char destination[30];
    int seats;
    float fare;
};

struct Booking {
    int busNo;
    char name[50];
    int seatNo;
};

void displayBuses();
void bookTicket();
void viewBookings();
void cancelTicket();

int main() {
    int choice;
    while (1) {
        printf("\n========== BUS RESERVATION SYSTEM ==========\n");
        printf("1. View Available Buses\n");
        printf("2. Book Ticket\n");
        printf("3. View All Bookings\n");
        printf("4. Cancel Booking\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayBuses(); break;
            case 2: bookTicket(); break;
            case 3: viewBookings(); break;
            case 4: cancelTicket(); break;
            case 5: 
                printf("Thank you for using the system!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void displayBuses() {
    struct Bus buses[3] = {
        {101, "Delhi", "Jaipur", 30, 500},
        {102, "Delhi", "Agra", 40, 400},
        {103, "Delhi", "Chandigarh", 35, 450}
    };
    
    printf("\nAvailable Buses:\n");
    printf("---------------------------------------------\n");
    printf("Bus No | From       | To           | Seats | Fare\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < 3; i++) {
        printf("%-7d | %-10s | %-10s | %-5d | %.2f\n", 
               buses[i].busNo, buses[i].source, buses[i].destination, buses[i].seats, buses[i].fare);
    }
}

void bookTicket() {
    FILE *fp = fopen("bookings.txt", "a");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    struct Booking b;
    printf("\nEnter Bus Number: ");
    scanf("%d", &b.busNo);
    printf("Enter Passenger Name: ");
    getchar(); // clear buffer
    fgets(b.name, sizeof(b.name), stdin);
    b.name[strcspn(b.name, "\n")] = '\0';
    printf("Enter Seat Number: ");
    scanf("%d", &b.seatNo);

    fprintf(fp, "%d,%s,%d\n", b.busNo, b.name, b.seatNo);
    fclose(fp);
    printf("\nTicket booked successfully!\n");
}

void viewBookings() {
    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) {
        printf("No bookings found!\n");
        return;
    }
    struct Booking b;
    char line[100];
    printf("\nAll Bookings:\n");
    printf("---------------------------------------------\n");
    printf("Bus No | Passenger Name           | Seat No\n");
    printf("---------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%49[^,],%d", &b.busNo, b.name, &b.seatNo);
        printf("%-7d | %-24s | %-7d\n", b.busNo, b.name, b.seatNo);
    }
    fclose(fp);
}

void cancelTicket() {
    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) {
        printf("No bookings found!\n");
        return;
    }

    struct Booking b[MAX];
    int count = 0;
    while (fscanf(fp, "%d,%49[^,],%d\n", &b[count].busNo, b[count].name, &b[count].seatNo) != EOF)
        count++;
    fclose(fp);

    int seatNo, found = 0;
    printf("\nEnter Seat Number to Cancel: ");
    scanf("%d", &seatNo);

    fp = fopen("bookings.txt", "w");
    for (int i = 0; i < count; i++) {
        if (b[i].seatNo != seatNo)
            fprintf(fp, "%d,%s,%d\n", b[i].busNo, b[i].name, b[i].seatNo);
        else
            found = 1;
    }
    fclose(fp);

    if (found)
        printf("Booking cancelled successfully!\n");
    else
        printf("Seat not found!\n");
}
Added Bus Reservation System C code 
