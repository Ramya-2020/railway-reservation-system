# 🚆 RAILWAY RESERVATION SYSTEM

## 1. Project Overview

The **Railway Reservation System** is a menu-driven console application developed using the C programming language. This project is designed to perform basic railway reservation operations such as viewing available trains, checking seat availability, booking tickets, searching tickets using PNR numbers, cancelling tickets, displaying passenger charts, and backing up ticket records.

The system uses binary file handling to store train and passenger details permanently.

## 2. Features

### 1. View Available Trains
- Displays all available trains.
- Shows train number, train name, source, destination, available seats, and base fare.

### 2. View Coach Seat Matrix
- Displays a 4 × 5 seat matrix.
- Shows booked seats as `XX`.
- Displays available seat numbers from 01 to 20.

### 3. Book Ticket
- Accepts passenger name and age.
- Generates a unique PNR number based on existing ticket records.
- Automatically assigns a seat number.
- Applies fare concessions based on passenger age:
  - Below 5 years: Free ticket.
  - 60 years and above: 50% concession.
  - Other passengers: Full fare.
- Accepts Aadhaar number or Senior Citizen ID based on passenger category.
- Updates available seats after successful booking.

### 4. Search / Print Ticket by PNR
- Searches for a ticket using its PNR number.
- Displays passenger details, train number, seat number, fare, ID details, and booking status.

### 5. Cancel Ticket
- Cancels a confirmed ticket using its PNR number.
- Changes the ticket status to `CANCELLED`.
- Restores the available seat count.

### 6. View Passenger Chart
- Displays passenger reservation details for a selected train.
- Sorts passenger records by seat number using Bubble Sort.
- Uses dynamic memory allocation.

### 7. Backup Ticket Database
- Copies `TICKETS.DAT` into `BACKUP.DAT`.
- Displays the backup file size in bytes.

## 3. Default Train Details

The system initializes the following three trains automatically if the train database file does not exist.

| Train No. | Train Name | Source | Destination | Seats | Fare |
|---|---|---|---|---:|---:|
| 12636 | Vaigai Express | Madurai | Chennai | 20 | ₹450 |
| 12638 | Pandian Express | Madurai | Chennai | 20 | ₹550 |
| 16128 | Guruvayur Exp | Dindigul | Chennai | 20 | ₹400 |

## 4. C Programming Concepts Used

This project demonstrates the following C programming concepts:

**Structures:** Used to store train and passenger ticket details.
**Union:** Used to store either Aadhaar number or Senior Citizen ID.
**Arrays:** Used for storing train information and displaying seat availability.
**Two-Dimensional Arrays:** Used to create the 4 × 5 coach seat matrix.
**Functions:** Used to divide the program into separate operations.
**Pointers:** Used in swapping ticket records.
**File Handling:** Used to store and retrieve train and ticket information.
**Dynamic Memory Allocation:** Uses `malloc()` and `free()`.
**Bubble Sort:** Sorts passenger records based on seat number.
**Call by Reference:** Used in the `swapTickets()` function.
**File Positioning:** Uses `fseek()`, `ftell()`, and `rewind()`.
**Binary File Operations:** Uses `fread()` and `fwrite()`.

## 5. Functions Used

| Function | Purpose |
|---|---|
| `initTrains()` | Initializes default train records |
| `viewTrains()` | Displays available trains |
| `viewSeatMatrix()` | Displays the coach seat matrix |
| `bookTicket()` | Books a passenger ticket |
| `searchPNR()` | Searches ticket details using PNR |
| `cancelTicket()` | Cancels a confirmed ticket |
| `viewSortedChart()` | Displays passenger chart sorted by seat number |
| `backupData()` | Creates a backup of ticket records |
| `swapTickets()` | Swaps two ticket records using pointers |

## 6. File Storage

The project uses binary files for data storage.

| File Name | Description |
|---|---|
| `TRAINS.DAT` | Stores train details and available seats |
| `TICKETS.DAT` | Stores passenger ticket details |
| `BACKUP.DAT` | Stores a backup copy of ticket records |

These files are automatically created during program execution when required.

## 7. Main Menu
==================================================
         RAILWAY RESERVATION SYSTEM (DEV-C++)
==================================================
1. View Available Trains
2. View Coach Seat Matrix (2D Array View)
3. Book Ticket
4. Search / Print Ticket by PNR
5. Cancel Ticket
6. View Passenger Chart (Sorted by Seat No)
7. Backup Ticket Database
8. Exit
==================================================
Enter your choice:

## 8. Requirements

- Programming Language: C
- IDE: Dev-C++
- Compiler: GCC / MinGW
- Operating System: Windows-compatible environment

The program uses `conio.h`, `getch()`, and `system("cls")`, so it is designed for a compatible Windows environment.

## 9. How to Execute

1. Download or clone this repository.
2. Open the C source file in Dev-C++.
3. Compile the program.
4. Run the executable.
5. Select an option from the main menu.
6. Follow the instructions displayed on the console.

## 10. Project Objective

The objective of this mini project is to implement a basic Railway Reservation System using C programming and demonstrate the practical application of structures, unions, arrays, pointers, functions, file handling, dynamic memory allocation, and sorting techniques.

## 11. Conclusion

The Railway Reservation System provides a simple way to manage train information and passenger ticket reservations. Through this project, various C programming concepts are implemented together to perform railway booking operations and maintain records using binary file handling.
**Project Type:** Mini Project  
**Programming Language:** C  
**IDE:** Dev-C++
