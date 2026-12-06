s#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

/* Union to store either Aadhaar ID or Senior Citizen ID (Cycle 2: Ex 10) */
union IDProof {
    long long aadhaar;
    int seniorID;
};

/* Structure for Train Details (Cycle 2: Ex 8) */
struct Train {
    int trainNo;
    char trainName[30];
    char source[20];
    char dest[20];
    int totalSeats;
    int availSeats;
    float baseFare;
};

/* Structure for Ticket/Passenger Details (Cycle 2: Ex 9) */
struct Ticket {
    int pnr;
    int trainNo;
    char passengerName[30];
    int age;
    int seatNo;
    float finalFare;
    int isSenior;          /* 1 = Senior Citizen ID, 0 = Aadhaar */
    union IDProof id;
    char status[15];       /* "CONFIRMED" or "CANCELLED" */
};

/* Function Prototypes */
void initTrains();
void viewTrains();
void viewSeatMatrix();
void bookTicket();
void searchPNR();
void cancelTicket();
void viewSortedChart();
void backupData();
void swapTickets(struct Ticket *a, struct Ticket *b);

int main() {
    int choice;
    initTrains(); /* Create default trains file if it doesn't exist */

    do {
        system("cls");
        printf("==================================================\n");
        printf("         RAILWAY RESERVATION SYSTEM (DEV-C++)     \n");
        printf("==================================================\n");
        printf("1. View Available Trains\n");
        printf("2. View Coach Seat Matrix (2D Array View)\n");
        printf("3. Book Ticket\n");
        printf("4. Search / Print Ticket by PNR\n");
        printf("5. Cancel Ticket\n");
        printf("6. View Passenger Chart (Sorted by Seat No)\n");
        printf("7. Backup Ticket Database\n");
        printf("8. Exit\n");
        printf("==================================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: viewTrains(); break;
            case 2: viewSeatMatrix(); break;
            case 3: bookTicket(); break;
            case 4: searchPNR(); break;
            case 5: cancelTicket(); break;
            case 6: viewSortedChart(); break;
            case 7: backupData(); break;
            case 8: printf("\nThank you for using Railway Reservation System!\n"); break;
            default: printf("\nInvalid choice! Press any key..."); getch();
        }
    } while (choice != 8);

    return 0;
}

/* Pre-loads 3 Tamil Nadu Express trains if TRAINS.DAT does not exist */
void initTrains() {
    FILE *fp;
    struct Train t[3] = {
        {12636, "Vaigai Express", "Madurai", "Chennai", 20, 20, 450.0},
        {12638, "Pandian Express", "Madurai", "Chennai", 20, 20, 550.0},
        {16128, "Guruvayur Exp", "Dindigul", "Chennai", 20, 20, 400.0}
    };

    fp = fopen("TRAINS.DAT", "rb");
    if (fp == NULL) {
        fp = fopen("TRAINS.DAT", "wb");
        fwrite(t, sizeof(struct Train), 3, fp);
        fclose(fp);
    } else {
        fclose(fp);
    }
}

/* Displays all trains from TRAINS.DAT */
void viewTrains() {
    FILE *fp;
    struct Train t;
    system("cls");

    fp = fopen("TRAINS.DAT", "rb");
    if (fp == NULL) {
        printf("Error opening train database!\n");
        getch();
        return;
    }

    printf("------------------------------------------------------------------------\n");
    printf("%-8s %-18s %-12s %-12s %-10s %-8s\n", "Tr.No", "Train Name", "Source", "Dest", "Avail", "Fare");
    printf("------------------------------------------------------------------------\n");

    while (fread(&t, sizeof(struct Train), 1, fp)) {
        printf("%-8d %-18s %-12s %-12s %-10d Rs.%.2f\n",
               t.trainNo, t.trainName, t.source, t.dest, t.availSeats, t.baseFare);
    }
    printf("------------------------------------------------------------------------\n");
    fclose(fp);
    printf("\nPress any key to return...");
    getch();
}

/* Displays 4x5 Seat Matrix using a 2D Array (Cycle 1: Ex 12) */
void viewSeatMatrix() {
    FILE *fp;
    struct Ticket tk;
    int matrix[4][5];
    int i, j, tNo, seatNum;
    system("cls");

    /* Initialize all 20 seats to 0 (Available) */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            matrix[i][j] = 0;
        }
    }

    printf("Enter Train Number to view Coach S1 Seat Map: ");
    scanf("%d", &tNo);

    fp = fopen("TICKETS.DAT", "rb");
    if (fp != NULL) {
        while (fread(&tk, sizeof(struct Ticket), 1, fp)) {
            if (tk.trainNo == tNo && strcmp(tk.status, "CONFIRMED") == 0) {
                if (tk.seatNo >= 1 && tk.seatNo <= 20) {
                    i = (tk.seatNo - 1) / 5;
                    j = (tk.seatNo - 1) % 5;
                    matrix[i][j] = 1; /* Mark as Booked */
                }
            }
        }
        fclose(fp);
    }

    printf("\nSeat Map for Train %d ([XX] = Booked, [01..20] = Open):\n\n", tNo);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            seatNum = (i * 5) + j + 1;
            if (matrix[i][j] == 1)
                printf(" [ XX ] ");
            else
                printf(" [ %02d ] ", seatNum);
        }
        printf("\n\n");
    }
    printf("Press any key to return...");
    getch();
}

/* Books a ticket, applies concession, and updates TRAINS.DAT via fseek() */
void bookTicket() {
    FILE *fpTrain, *fpTicket;
    struct Train tr;
    struct Ticket tk;
    int tNo, found = 0, count = 0;
    system("cls");

    fpTrain = fopen("TRAINS.DAT", "rb+");
    if (fpTrain == NULL) {
        printf("Train database not found!\n");
        getch();
        return;
    }

    printf("Enter Train Number: ");
    scanf("%d", &tNo);

    while (fread(&tr, sizeof(struct Train), 1, fpTrain)) {
        if (tr.trainNo == tNo) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nTrain Number %d not found!\n", tNo);
        fclose(fpTrain);
        getch();
        return;
    }

    if (tr.availSeats <= 0) {
        printf("\nSorry! No seats available on %s.\n", tr.trainName);
        fclose(fpTrain);
        getch();
        return;
    }

    /* Count existing tickets to generate a unique PNR */
    fpTicket = fopen("TICKETS.DAT", "ab+");
    fseek(fpTicket, 0, SEEK_END);
    count = ftell(fpTicket) / sizeof(struct Ticket);

    tk.pnr = 1001 + count;
    tk.trainNo = tr.trainNo;
    tk.seatNo = (tr.totalSeats - tr.availSeats) + 1;

    printf("Enter Passenger Name: ");
    scanf(" %[^\n]s", tk.passengerName); /* Allows spaces in full name */
    printf("Enter Age: ");
    scanf("%d", &tk.age);

    /* Branching logic for Fare & Concession (Cycle 1: Ex 5) */
    if (tk.age < 5) {
        tk.finalFare = 0.0;
        tk.isSenior = 0;
        printf("Enter Parent 12-digit Aadhaar No: ");
        scanf("%lld", &tk.id.aadhaar);
    } else if (tk.age >= 60) {
        tk.finalFare = tr.baseFare * 0.50; /* 50% Senior Citizen Discount */
        tk.isSenior = 1;
        printf("Senior Citizen Concession Applied (50%% OFF)!\n");
        printf("Enter Senior Citizen ID: ");
        scanf("%d", &tk.id.seniorID);
    } else {
        tk.finalFare = tr.baseFare;
        tk.isSenior = 0;
        printf("Enter 12-digit Aadhaar Number: ");
        scanf("%lld", &tk.id.aadhaar);
    }

    strcpy(tk.status, "CONFIRMED");
    fwrite(&tk, sizeof(struct Ticket), 1, fpTicket);
    fclose(fpTicket);

    /* Update available seats in TRAINS.DAT using fseek (Cycle 2: Ex 13) */
    tr.availSeats--;
    fseek(fpTrain, -(long)sizeof(struct Train), SEEK_CUR);
    fwrite(&tr, sizeof(struct Train), 1, fpTrain);
    fclose(fpTrain);

    printf("\n========================================\n");
    printf("   TICKET BOOKED SUCCESSFULLY!\n");
    printf("   PNR Number : %d\n", tk.pnr);
    printf("   Seat Number: %d\n", tk.seatNo);
    printf("   Total Fare : Rs. %.2f\n", tk.finalFare);
    printf("========================================\n");
    getch();
}

/* Searches ticket by PNR */
void searchPNR() {
    FILE *fp;
    struct Ticket tk;
    int pnr, found = 0;
    system("cls");

    fp = fopen("TICKETS.DAT", "rb");
    if (fp == NULL) {
        printf("No bookings found!\n");
        getch();
        return;
    }

    printf("Enter PNR Number to Search: ");
    scanf("%d", &pnr);

    while (fread(&tk, sizeof(struct Ticket), 1, fp)) {
        if (tk.pnr == pnr) {
            found = 1;
            printf("\n--- E-TICKET DETAILS ---\n");
            printf("PNR Number    : %d\n", tk.pnr);
            printf("Train Number  : %d\n", tk.trainNo);
            printf("Passenger Name: %s (Age: %d)\n", tk.passengerName, tk.age);
            printf("Seat Number   : %d\n", tk.seatNo);
            if (tk.isSenior)
                printf("Senior ID     : %d\n", tk.id.seniorID);
            else
                printf("Aadhaar No    : %lld\n", tk.id.aadhaar);
            printf("Fare Paid     : Rs. %.2f\n", tk.finalFare);
            printf("Status        : %s\n", tk.status);
            break;
        }
    }

    if (!found) {
        printf("\nPNR %d not found!\n", pnr);
    }
    fclose(fp);
    getch();
}

/* Cancels ticket via fseek() and restores train seat count */
void cancelTicket() {
    FILE *fpTicket, *fpTrain;
    struct Ticket tk;
    struct Train tr;
    int pnr, found = 0;
    system("cls");

    fpTicket = fopen("TICKETS.DAT", "rb+");
    if (fpTicket == NULL) {
        printf("No bookings available to cancel!\n");
        getch();
        return;
    }

    printf("Enter PNR Number to Cancel: ");
    scanf("%d", &pnr);

    while (fread(&tk, sizeof(struct Ticket), 1, fpTicket)) {
        if (tk.pnr == pnr && strcmp(tk.status, "CONFIRMED") == 0) {
            found = 1;
            strcpy(tk.status, "CANCELLED");
            fseek(fpTicket, -(long)sizeof(struct Ticket), SEEK_CUR);
            fwrite(&tk, sizeof(struct Ticket), 1, fpTicket);
            break;
        }
    }
    fclose(fpTicket);
    if (!found) {
printf("\nConfirmed PNR %d not found!\n", pnr);
getch();
return;
}
/* Restore 1 seat back to TRAINS.DAT */
fpTrain = fopen("TRAINS.DAT", "rb+");
if (fpTrain != NULL) {
while (fread(&tr, sizeof(struct Train), 1, fpTrain)) {
if (tr.trainNo == tk.trainNo) {
tr.availSeats++;
fseek(fpTrain, -(long)sizeof(struct Train), SEEK_CUR);
fwrite(&tr, sizeof(struct Train), 1, fpTrain);
break;
}
}
fclose(fpTrain);
}
printf("\nTicket PNR %d has been CANCELLED and seat restored.\n", pnr);
getch();
}
/* Call by Reference Swap using Pointers (Cycle 1: Ex 16 & Cycle 2: Ex 5) */
void swapTickets(struct Ticket *a, struct Ticket *b) {
struct Ticket temp;
temp = *a;
*a = *b;
*b = temp;
}
/* Uses malloc() and Bubble Sort to print chart sorted by Seat No (Cycle 1: Ex 15 & Cycle 2: Ex 1) */
void viewSortedChart() {
FILE *fp;
struct Ticket *list;
int totalRecords, i, j, tNo;
system("cls");
fp = fopen("TICKETS.DAT", "rb");
if (fp == NULL) {
printf("No booking records found!\n");
getch();
return;
}
fseek(fp, 0, SEEK_END);
totalRecords = ftell(fp) / sizeof(struct Ticket);
rewind(fp);
if (totalRecords == 0) {
printf("No bookings available.\n");
fclose(fp);
getch();
return;
}
/* Dynamic Memory Allocation using malloc() */
list = (struct Ticket *)malloc(totalRecords * sizeof(struct Ticket));
if (list == NULL) {
printf("Memory allocation failed!\n");
fclose(fp);
getch();
return;
}
fread(list, sizeof(struct Ticket), totalRecords, fp);
fclose(fp);
/* Bubble Sort by Seat Number */
for (i = 0; i < totalRecords - 1; i++) {
for (j = 0; j < totalRecords - i - 1; j++) {
if (list[j].seatNo > list[j + 1].seatNo) {
swapTickets(&list[j], &list[j + 1]);
}
}
}
printf("Enter Train Number for Chart: ");
scanf("%d", &tNo);
printf("\n--- RESERVATION CHART (TRAIN %d) ---\n", tNo);
printf("%-6s %-8s %-18s %-6s %-12s\n", "Seat", "PNR", "Passenger", "Age", "Status");
printf("------------------------------------------------------\n");
for (i = 0; i < totalRecords; i++) {
if (list[i].trainNo == tNo) {
printf("%-6d %-8d %-18s %-6d %-12s\n",
list[i].seatNo, list[i].pnr, list[i].passengerName,
list[i].age, list[i].status);
}
}
free(list); /* Free dynamic memory */
getch();
}
/* Copies TICKETS.DAT to BACKUP.DAT and reports byte size using ftell() (Cycle 2: Ex 12) */
void backupData() {
FILE *src, *dest;
char ch;
long fileSize;
system("cls");
src = fopen("TICKETS.DAT", "rb");
if (src == NULL) {
printf("No TICKETS.DAT file found to backup!\n");
getch();
return;
}
dest = fopen("BACKUP.DAT", "wb");
if (dest == NULL) {
printf("Unable to create BACKUP.DAT!\n");
fclose(src);
getch();
return;
}
while (fread(&ch, 1, 1, src) == 1) {
fwrite(&ch, 1, 1, dest);
}
fileSize = ftell(dest);
fclose(src);
fclose(dest);
printf("Database backup completed successfully!\n");
printf("Backup File : BACKUP.DAT\n");
printf("Total Size  : %ld bytes\n", fileSize);
getch();
}

    

