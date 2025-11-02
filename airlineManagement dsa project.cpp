#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#define MAX_SEATS 500
#define ADMIN_PASSWORD "admin123"
#define CANCELLATION_DEDUCTION 0.10 // Deduction for cancellations within 2 days


// Structures
struct Passenger {
    char passport[15];
    char name[30];
    char email[30];
    char destination[30];
    char departure[30];
    char classType[10];
    float payment;
    int seat_num;
    time_t bookingDate;
    int paymentStatus;    // 0 = Not Paid, 1 = Paid
    char paymentMethod[30];
    int approved;         // 0 = Pending, 1 = Approved
    struct Passenger *next;
};


struct Flight {
    char flightNumber[10];
    char departureTime[20];
     char departureDate[20];
     char departure[30];
    char destination[30];
    struct Flight *next;
};

struct User {
	char FirstName[20];
	char LastName[20];
    char username[20];
    char password[20];
    int approved; // 0 = Pending, 1 = Approved
    int paymentStatus;   // 0 = Not Paid, 1 = Paid
    char paymentMethod[30]; // Payment method: Bank Transfer, JazzCash, Easypaisa
    struct User *next;
};

struct User *headUser = NULL; // Head pointer for the user list


// Global Variables
struct Passenger *headPassenger = NULL;
struct Flight *headFlight = NULL;
int totalSeatsBooked = 0;

// Function Prototypes
void adminPage();
void userPage();
void reserveSeat(int seat_num);
void cancelBooking();
void displayPassengers();
void viewAllPassengerDetails();
void displayFlights();
void scheduleFlight();
float calculatePayment(char *classType);
int validateAdminPassword();
int validateEmail(const char *email);
int validateName(const char *name);
int validatePassport(const char *passport);
int isValidTime(const char *departureTime);
int isValidPassword(const char *password);
int isValidDate(const char *departueDate);
int isAlphabetic(const char *alphabetic);
void clearScreen();
void userLogin();
void adminApproveUsers();
void displayReceipt();
void processPayment(char *passport, char *paymentMethod);
void reserveSeat(int seat_num);
void userRegister();
void approveBookings();  // Function to approve/reject flight bookings




// Main Function
int main(){
	printf("Welcome to Airline Management System\n");
    printf("Loading... Please Wait");
    Sleep(3000);
    system("cls");

    int role;

    printf("Welcome to Airline Management System\n");
    do {
        printf("\nSelect your role:\n1. Admin\n2. User Register\n3. User Login\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &role);

        switch (role) {
            case 1:
                if (validateAdminPassword()) {
                    adminPage(); // Admin actions
                } else {
                    printf("Incorrect admin password. Returning to the main menu.\n");
                }
                break;
            case 2:
                userRegister(); // Register a new user
                break;
            case 3:
                userLogin(); // Login an existing user
                break;
            case 4:
                printf("Exiting the program. Thank you for using the system!\n");
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (role != 4);

    return 0;
}


// Admin Page
void adminPage() {
    int choice;

    do {
        clearScreen();
        printf("\nAdmin Page:\n");
        printf("1. Schedule Flight\n");
        printf("2. Display Scheduled Flights\n");
        printf("3. Approve/Decline User Registrations\n");
        printf("4. View Passengers Details\n");
        printf("5. Approve User Flight Bookings\n"); // New option
        printf("6. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                scheduleFlight();
                break;
            case 2:
                displayFlights();
                printf("Press any key to return to the menu...\n");
                getchar();
                getchar();
                break;
            case 3:
                adminApproveUsers();
                break;
            case 4:
               viewAllPassengerDetails(); // Call the new function
                printf("Press Enter to return to the menu...\n");
                getchar();
                getchar();
                break;
            case 5:
                approveBookings();  // Approve user flight bookings
                break;
            case 6:
                printf("Returning to the main menu...\n");
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
}
void approveBookings() {
    struct Passenger *current = headPassenger;
    int choice;

    printf("\nPending Flight Booking Approvals:\n");

    int pendingCount = 0;
    while (current) {
        if (current->approved == 0) { // Only show pending approvals
            pendingCount++;
            printf("\nPassenger Name: %s\n", current->name);
            printf("Passport: %s\n", current->passport);
            printf("Departure: %s\n", current->departure);
            printf("Destination: %s\n", current->destination);
            printf("Class: %s\n", current->classType);
            printf("Payment: %.2f (Status: %s)\n", 
                current->payment, 
                current->paymentStatus == 1 ? "Paid" : "Not Paid");

            printf("Approve this booking? (1 = Yes, 2 = No): ");
            scanf("%d", &choice);

            if (choice == 1) {
                if (current->paymentStatus == 1) { // Payment must be completed
                    current->approved = 1; // Mark as approved
                    printf("Booking for passenger %s approved successfully.\n", current->name);
                } else {
                    printf("Booking cannot be approved. Payment is pending for %s.\n", current->name);
                }
            } else if (choice == 2) {
                printf("Booking for passenger %s remains pending.\n", current->name);
            } else {
                printf("Invalid choice. Skipping booking for %s.\n", current->name);
            }
        }
        current = current->next;
    }

    if (pendingCount == 0) {
        printf("No flight bookings pending approval.\n");
    }

    printf("Press Enter to return to the menu...\n");
    getchar();
    getchar();
}

void adminApproveUsers() {
    struct User *current = headUser;
    int choice;

    printf("\nPending User Registrations:\n");

    int pendingCount = 0;
    while (current) {
        if (current->approved == 0) {  // Only show users pending registration approval
            pendingCount++;
            printf("Username: %s\n", current->username);
            printf("Approve this user? (1 = Yes, 2 = No): ");
            scanf("%d", &choice);

            if (choice == 1) {
                current->approved = 1;  // Directly approve the user
                printf("User %s approved successfully.\n", current->username);
            } else if (choice == 2) {
                current->approved = -1; // Mark as rejected
                printf("User %s rejected.\n", current->username);
            } else {
                printf("Invalid choice. Skipping user %s.\n", current->username);
            }
        }
        current = current->next;
    }

    if (pendingCount == 0) {
        printf("No pending user registrations.\n");
    }

    printf("Press Enter to return to the menu...\n");
    getchar();
    getchar();
}

//user register

void userRegister() {
    struct User *newUser = (struct User *)malloc(sizeof(struct User));
    if (!newUser) {
        printf("Memory allocation failed.\n");
        return;
    }

    // Validate First Name
    printf("Enter First Name: ");
    while (1) {
        scanf("%s", newUser->FirstName);
        if (isAlphabetic(newUser->FirstName)) {
            break; // Valid input, exit loop
        }
        printf("Invalid First Name. Please enter alphabetic characters only: ");
    }

    // Validate Last Name
    printf("Enter Last Name: ");
    while (1) {
        scanf("%s", newUser->LastName);
        if (isAlphabetic(newUser->LastName)) {
            break; // Valid input, exit loop
        }
        printf("Invalid Last Name. Please enter alphabetic characters only: ");
    }

    // Username
    printf("Enter User Name: ");
    scanf("%s", newUser->username);

    // Check for duplicate username
    struct User *current = headUser;
    while (current) {
        if (strcmp(current->username, newUser->username) == 0) {
            printf("Username already exists. Please choose a different username.\n");
            free(newUser);
            return;
        }
        current = current->next;
    }

    // Password
    while (1) {
        printf("Enter a password (min 8 characters, at least 1 uppercase, 1 special character): ");
        scanf("%s", newUser->password);

        if (isValidPassword(newUser->password)) {
            break; // Password is valid, exit the loop
        }
        printf("Invalid password. Please try again.\n");
    }

    // Additional fields
    newUser->approved = 0; // Pending admin approval
    newUser->paymentStatus = 0; // Payment not yet made
    newUser->next = headUser;
    headUser = newUser;

    printf("Registration successful! Your account is pending admin approval.\n");
}


void userLogin() {
    char username[20], password[20];
    int attempts = 3;  // Allow a maximum of 3 attempts for login

    printf("Enter username: ");
    scanf("%s", username);

    struct User *current = headUser;
    while (current) {
        // Check if the username exists
        if (strcmp(current->username, username) == 0) {
            if (current->approved == 0) {
                printf("Your account is pending admin approval. Please try again later.\n");
                return;
            }

            // Password verification with retry mechanism
            while (attempts > 0) {
                printf("Enter password: ");
                scanf("%s", password);

                if (strcmp(current->password, password) == 0) {
                    printf("Login successful! Welcome %s.\n", username);
                    userPage(); // Redirect to the user page
                    return; // Exit the function after successful login
                } else {
                    attempts--;
                    printf("Invalid password. You have %d attempts left.\n", attempts);
                    if (attempts == 0) {
                        printf("Too many failed attempts. Login blocked.\n");
                        return; // Exit after too many failed attempts
                    }
                }
            }
        }
        current = current->next;  // Move to the next user if not found
    }
    printf("User not found. Please register first.\n");
}
// User Page
void userPage() {
    int choice;
    static int seat_num = 1;

    do {
        clearScreen();
        printf("\nUser Page:\n");
        printf("1. Reserve a Seat\n");
        printf("2. Cancel Booking\n");
        printf("3. View Receipt\n"); // Added option to view receipt
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (totalSeatsBooked < MAX_SEATS) {
                    if (!headFlight) {
                        printf("No flights available for booking. Please check back later.\n");
                        break;
                    }
                    reserveSeat(seat_num++);
                    totalSeatsBooked++;
                } else {
                    printf("Sorry, all seats are booked.\n");
                }
                break;
            case 2:
                cancelBooking();
                break;
            case 3:
                displayReceipt(); // Added to view receipt
                break;
            case 4:
                printf("Returning to the main menu...\n");
                return; // Exit to Main Menu
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 4);
}

//reserve seat
void reserveSeat(int seat_num) {
    struct Flight *currentFlight = headFlight;
    int flightChoice, flightIndex = 1;
    
    // Check if there are any available flights
    if (!headFlight) {
        // If no flights are available, display an error message and wait for user input before returning
        printf("No flights available for booking. Please check back later.\n");
        printf("Press Enter to return to the User Page...\n");

        // Wait for user to press Enter before proceeding
        getchar(); // Clear any leftover input in the buffer
        getchar(); // Wait for the user to press Enter

        return;  // Return back to the user page (exit this function)
    }

    // If flights are available, proceed with seat reservation
    printf("\nAvailable Flights:\n");
    printf("-----------------------------------------------------------------------------------------\n");
    printf("| %-5s | %-10s | %-15s | %-20s | %-25s |\n", "SNo.", "Flight No", "Departure Time", "Departure", "Destination");
    printf("-----------------------------------------------------------------------------------------\n");

    while (currentFlight) {
        printf("| %-5d | %-10s | %-15s | %-20s | %-25s |\n", flightIndex, currentFlight->flightNumber, currentFlight->departureTime, currentFlight->departure, currentFlight->destination);
        currentFlight = currentFlight->next;
        flightIndex++;
    }
    printf("-----------------------------------------------------------------------------------------\n");

    // User selects a flight
    printf("Enter the Serial Number you wish to book: ");
    scanf("%d", &flightChoice);

    // Reset to the head to find the selected flight
    currentFlight = headFlight;
    flightIndex ;
    while (currentFlight && flightIndex < flightChoice) {
        currentFlight = currentFlight->next;
        flightIndex++;
    }

    if (!currentFlight) {
        printf("Invalid choice. Returning to user page.\n");
        return;
    }

    // Proceed with the reservation process (same as before)
    struct Passenger *newPassenger = (struct Passenger *)malloc(sizeof(struct Passenger));
    if (!newPassenger) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("\nEnter the following details to reserve a seat:\n");

    // Input Passenger Details (same as before)
    printf("Passport Number (PK followed by 9 digits): ");
    while (1) {
        scanf("%s", newPassenger->passport);
        if (validatePassport(newPassenger->passport)) break;
        printf("Invalid passport number. Please re-enter: ");
    }

    printf("Name: ");
    while (1) {
        scanf(" %[^\n]", newPassenger->name);
        if (validateName(newPassenger->name)) break;
        printf("Invalid name. Please enter alphabetic characters only: ");
    }

    printf("Email: ");
    while (1) {
        scanf("%s", newPassenger->email);
        if (validateEmail(newPassenger->email)) break;
        printf("Invalid email address. Please re-enter: ");
    }

    printf("Select Class (1 for Economy($150), 2 for Business($300)): ");
    int classChoice;
    while (1) {
        scanf("%d", &classChoice);
        if (classChoice == 1) {
            strcpy(newPassenger->classType, "Economy");
            break;
        } else if (classChoice == 2) {
            strcpy(newPassenger->classType, "Business");
            break;
        } else {
            printf("Invalid choice. Please select 1 or 2: ");
        }
    }

    printf("Select Payment Method (1 for Bank Transfer, 2 for JazzCash, 3 for Easypaisa): ");
    int paymentChoice;
    while (1) {
        scanf("%d", &paymentChoice);
        switch (paymentChoice) {
            case 1:
                strcpy(newPassenger->paymentMethod, "Bank Transfer");
                break;
            case 2:
                strcpy(newPassenger->paymentMethod, "JazzCash");
                break;
            case 3:
                strcpy(newPassenger->paymentMethod, "Easypaisa");
                break;
            default:
                printf("Invalid choice. Please select 1, 2, or 3: ");
                continue;
        }
        break;
    }

    newPassenger->payment = calculatePayment(newPassenger->classType);
    newPassenger->seat_num = seat_num;
    newPassenger->bookingDate = time(NULL);
    newPassenger->paymentStatus = 0;  // Set payment status to not paid initially

    // Format the booking date into a readable string
    char formattedDate[20];
    struct tm *timeInfo = localtime(&newPassenger->bookingDate);
    strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d %H:%M:%S", timeInfo);

    // Link the flight information to the passenger
    strcpy(newPassenger->destination, currentFlight->destination);

    // Add to the linked list
    newPassenger->next = headPassenger;
    headPassenger = newPassenger;

    printf("\nBooking Successful! Your Seat Number is A-%d\n", seat_num);
    printf("Flight Number: %s, Departure Time: %s, Destination: %s\n", currentFlight->flightNumber, currentFlight->departureTime, currentFlight->destination);
    printf("Total Payment: $%.2f\n", newPassenger->payment);
    printf("Booking Date: %s\n", formattedDate);  // Display formatted date

    // Display payment instructions and wait for user confirmation
    printf("To complete the payment, follow the instructions for %s.\n", newPassenger->paymentMethod);
    printf("Once payment is done, please confirm by selecting 1.\n");

    int confirmPayment;
    scanf("%d", &confirmPayment);
    if (confirmPayment == 1) {
        newPassenger->paymentStatus = 1;  // Mark as paid
        printf("Payment confirmed. Waiting for admin approval...\n");
        Sleep(3000);
        system("cls");

        // Check for admin approval
        processPayment(newPassenger->passport, newPassenger->paymentMethod);
    } else {
        printf("Payment not confirmed. Please try again later.\n");
    }
}
void processPayment(char *passport, char *paymentMethod) {
    struct Passenger *current = headPassenger;

    while (current) {
        if (strcmp(current->passport, passport) == 0) {
            if (current->paymentStatus == 1) {
                printf("Booking approved. Generating receipt...\n");
                displayReceipt();  // Call receipt display function
                return;
            } else {
                printf("Booking not yet paid. Please make payment via %s and confirm.\n", paymentMethod);
            }
        }
        current = current->next;
    }
    printf("No booking found with the given passport number.\n");
}

// Display Receipt
// Display Receipt
void displayReceipt() {
    struct Passenger *current = headPassenger;

    int found = 0; // Flag to check if there are any approved bookings
    while (current) {
        if (current->approved == 1) { // Only show approved bookings
            if (!found) {
                printf("\n----------------- RECEIPT ---------------------------------------------------------------\n");
                printf("| %-15s | %-20s | %-15s | %-10s | %-10s | %-10s |\n", "Passport", "Name", "Class", "Departure", "Destination", "Payment");
                printf("---------------------------------------------------------------------------------------------\n");
            }
            printf("| %-15s | %-20s | %-15s | %-10s | %-10s | %-10.2f |\n",
                   current->passport, current->name, current->classType, current->departure, current->destination, current->payment);
            found = 1;
        }
        current = current->next;
    }

    if (!found) {
        printf("No approved bookings found.\n");
    }

    printf("-----------------------------------------------------------------------------------------------\n");
            printf("Press Enter to return to the menu...\n");
            getchar(); // Consume newline character left by previous scanf
            getchar(); // Wait for user to press Enter
            return;
        }




// Cancel Booking
// Cancel Booking
void cancelBooking() {
    char passport[15];
    printf("Enter the passport number of the passenger to cancel booking: ");
    scanf("%s", passport);

    struct Passenger *current = headPassenger;
    struct Passenger *prev = NULL;

    while (current) {
        if (strcmp(current->passport, passport) == 0) {
            // Confirm cancellation
            printf("Are you sure you want to cancel the booking for %s? (1 = Yes, 2 = No): ", current->name);
            int choice;
            scanf("%d", &choice);

            if (choice == 1) {
                // Deduct cancellation fee if within 2 days
                time_t now = time(NULL);
                double days = difftime(now, current->bookingDate) / (60 * 60 * 24);

                if (days <= 2) {
                    current->payment *= (1 - CANCELLATION_DEDUCTION);
                    printf("A cancellation fee of %.2f has been deducted. New payment amount: $%.2f\n", CANCELLATION_DEDUCTION * current->payment, current->payment);
                }

                // Remove passenger from the list
                if (prev) {
                    prev->next = current->next;
                } else {
                    headPassenger = current->next;
                }
                free(current);

                printf("Booking canceled successfully.\n");
            } else {
                printf("Booking cancellation aborted.\n");
            }

            printf("Press Enter to return to the menu...\n");
            getchar(); // Consume newline character left by previous scanf
            getchar(); // Wait for user to press Enter
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("No booking found with the given passport number.\n");
    printf("Press Enter to return to the menu...\n");
    getchar(); // Consume newline character left by previous scanf
    getchar(); // Wait for user to press Enter
}

// View All Booked Passenger Details
void viewAllPassengerDetails() {
    struct Passenger *current = headPassenger;

    if (!current) {
        printf("\nNo passengers have booked flights yet.\n");
        return;
    }

    printf("\nAll Booked Passenger Details:\n");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("%-15s %-20s %-20s %-15s %-15s %-10s %-10s\n", 
           "Passport", "Name", "Email", "Departure", "Destination", "Class", "Payment");
    printf("---------------------------------------------------------------------------------------------------------------\n");

    while (current) {
        printf("%-15s %-20s %-20s %-15s %-15s %-10s %-10.2f\n", 
               current->passport, 
               current->name, 
               current->email, 
               current->departure,     // New: Display departure
               current->destination, 
               current->classType, 
               current->payment);

        current = current->next;
    }

    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("End of passenger list.\n");
}
void displayPassengers() {
    struct Passenger *current = headPassenger;

    if (!current) {
        printf("\nNo passengers found.\n");
        return;
    }

    printf("\nPassenger List:\n");
    printf("------------------------------------------------------------------------------------\n");
    printf("| %-5s | %-15s | %-20s | %-10s | %-15s | %-10s |\n",
           "Seat", "Passport", "Name", "Class","Departure", "Destination", "Payment");
    printf("------------------------------------------------------------------------------------\n");

    while (current) {
        printf("| %-5d | %-15s | %-20s | %-10s | %-15s | %-15s | %-10.2f |\n",
               current->seat_num, current->passport, current->name, current->classType,
               current->departure, current->destination, current->payment);
        current = current->next;
    }
    printf("------------------------------------------------------------------------------------\n");
}

// Schedule Flight
void scheduleFlight() {
    struct Flight *newFlight = (struct Flight *)malloc(sizeof(struct Flight));
    if (!newFlight) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter Flight Number: ");
    scanf("%s", newFlight->flightNumber);

    do {
        printf("Enter Departure Date (DD-MM-YYYY): ");
        scanf("%s", newFlight->departureDate);
        if (!isValidDate(newFlight->departureDate)) {
            printf("Invalid date format. Please try again.\n");
        }
    } while (!isValidDate(newFlight->departureDate));

    do {
        printf("Enter Departure Time (HH:MM AM/PM): ");
        scanf("%s", newFlight->departureTime);
        if (!isValidTime(newFlight->departureTime)) {
            printf("Invalid time format. Please try again.\n");
        }
    } while (!isValidTime(newFlight->departureTime));

    printf("Enter Departure: ");
    scanf("%s", newFlight->departure);

   
    printf("Enter Destination: ");
    scanf("%s", newFlight->destination);

    newFlight->next = headFlight;
    headFlight = newFlight;

    printf("Flight scheduled successfully!\n");
}


// Display Scheduled Flights
void displayFlights() {
    struct Flight *current = headFlight;

    if (!current) {
        printf("\nNo flights scheduled.\n");
        return;
    }

    printf("\nScheduled Flights:\n");
    printf("------------------------------------------------------------------------------------------------\n");
    printf("| %-10s | %-15s | %-15s | %-20s | %-20s |\n", 
           "Flight No", "Departure Date", "Departure Time", "Departure", "Destination");
    printf("------------------------------------------------------------------------------------------------\n");

    while (current) {
        printf("| %-10s | %-15s | %-15s | %-20s | %-20s |\n", 
               current->flightNumber, current->departureDate, current->departureTime, 
               current->departure, current->destination);
        current = current->next;
    }

    printf("------------------------------------------------------------------------------------------------\n");
}

// Calculate Payment
float calculatePayment(char *classType) {
    if (strcmp(classType, "Economy") == 0) {
        return 150.0; // Economy Class Fare
    } else if (strcmp(classType, "Business") == 0) {
        return 300.0; // Business Class Fare
    }
    return 0.0;
}

// Validate Admin Password
int validateAdminPassword() {
    char inputPassword[20];
    printf("Enter Admin Password: ");
    scanf("%s", inputPassword);
    return strcmp(inputPassword, ADMIN_PASSWORD) == 0;
}

// Validate Email
int validateEmail(const char *email) {
    const char *at = strchr(email, '@');
    const char *dot = strchr(email, 'gmail.com');
    return at && dot && at < dot;
}

// Validate Name
int validateName(const char *name) {
    while (*name) {
        if (!isalpha(*name) && *name != ' ') {
            return 0;
        }
        name++;
    }
    return 1;
}

// Validate Passport
int validatePassport(const char *passport) {
    if (strlen(passport) != 11 || strncmp(passport, "PK", 2) != 0) {
        return 0;
    }
    for (int i = 2; i < 11; i++) {
        if (!isdigit(passport[i])) {
            return 0;
        }
    }
    return 1;
}int isValidDate(const char *date) {
    int day, month, year;
    if (sscanf(date, "%2d-%2d-%4d", &day, &month, &year) != 3) {
        return 0;
    }

    if (year < 1900 || year > 2100 || month < 1 || month > 12 || day < 1) {
        return 0;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[1] = 29; // Leap year
    }

    return day <= daysInMonth[month - 1];
}
int isValidTime(const char *time) {
    int hour, minute;
    char meridian[3];
    if (sscanf(time, "%2d:%2d %2s", &hour, &minute, meridian) != 3) {
        return 0;
    }

    if (hour < 1 || hour > 12 || minute < 0 || minute > 59) {
        return 0;
    }

    if (strcmp(meridian, "AM") != 0 && strcmp(meridian, "PM") != 0) {
        return 0;
    }

    return 1;
}int isValidPassword(const char *password) {
    int length = strlen(password);

    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 0;
    }

    int hasUpperCase = 0;
    int hasSpecialChar = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpperCase = 1;
        } else if (ispunct(password[i])) {
            hasSpecialChar = 1;
        }
    }

    if (!hasUpperCase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }
    if (!hasSpecialChar) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }
    if (strchr(password, ' ')) {
        printf("Password must not contain spaces.\n");
        return 0;
    }

    return 1;  
}
// Function to validate alphabetic input
int isAlphabetic(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            return 0; // Return 0 if any non-alphabetic character is found
        }
    }
    return 1; // Return 1 if all characters are alphabetic
}

// Clear Screen
void clearScreen() {
    system("cls");
}