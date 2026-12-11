
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TOTAL_BUSES 12
#define TOTAL_DIVISIONS 8
#define MAX_BOOKINGS 500
#define MAX_SEATS 40

// Passenger information
struct Passenger
{
    char name[50];
    char phone[20];
};

// Journey information
struct Journey
{
    char from[30];
    char to[30];
    char travelDate[15];
};

// Bus information
struct Bus
{
    int busNo;
    char company[30];
    char type[20];
    char departureTime[20];
    char arrivalTime[20];
    int totalSeats;
    float fare;
};

// Booking information
struct Booking
{
    int bookingID;
    struct Passenger passenger;
    struct Journey journey;
    int busNo;
    int seatCount;
    int seatNumbers[MAX_SEATS];
    float totalFare;
};

// Available divisions
char divisions[TOTAL_DIVISIONS][30] =
{
    "Dhaka",
    "Chattogram",
    "Rajshahi",
    "Rangpur",
    "Khulna",
    "Barishal",
    "Sylhet",
    "Mymensingh"
};

// Bus information
struct Bus buses[TOTAL_BUSES] =
{
    {101, "Nabil", "AC", "08:00 AM", "04:00 PM", 36, 1500},
    {102, "Nabil", "Non-AC", "09:00 PM", "05:00 AM", 40, 900},

    {103, "Hanif", "AC", "09:00 AM", "05:00 PM", 36, 1400},
    {104, "Hanif", "Non-AC", "10:00 PM", "06:00 AM", 40, 850},

    {105, "Shyamoli", "AC", "07:00 AM", "03:00 PM", 36, 1400},
    {106, "Shyamoli", "Non-AC", "08:00 PM", "04:00 AM", 40, 850},

    {107, "Green Line", "AC Chair", "10:00 AM", "06:00 PM", 36, 1600},
    {108, "Green Line", "Sleeper", "09:30 PM", "05:30 AM", 20, 2200},

    {109, "Ena", "AC", "08:30 AM", "04:30 PM", 36, 1500},
    {110, "Ena", "Non-AC", "10:30 PM", "06:30 AM", 40, 900},

    {111, "SR Travels", "AC", "07:30 AM", "03:30 PM", 36, 1500},
    {112, "SR Travels", "Non-AC", "08:30 PM", "04:30 AM", 40, 900}
};

// Global booking records
struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

// Function prototypes
void displayHeader(void);
void displayMenu(void);
void displayAvailableRoutes(void);
void readText(char text[], int size);
int readInteger(void);
int sameText(char a[], char b[]);
int findDivision(char name[]);
int isDateValid(char date[]);
int findBusIndex(int busNo);
int countBookedSeats(int busNo, struct Journey *journey);
int isSeatBooked(int busNo, int seatNo, struct Journey *journey);
void displayAvailableBuses(struct Journey *journey);
void displaySeatLayout(int busIndex, struct Journey *journey);
void selectSeats(struct Booking *booking, int busIndex);
void loadBookings(void);
int saveBooking(struct Booking *booking);
void printTicket(struct Booking *booking, struct Bus *bus);
void bookTicket(void);
void viewMyTicket(void);

// Main function
int main(void)
{
    int choice;

    loadBookings();

    displayHeader();

    printf("\nPress ENTER to continue...");
    getchar();

    while(1)
    {
        displayMenu();

        printf("Enter your choice: ");
        choice = readInteger();

        switch(choice)
        {
            case 1:
                bookTicket();
                break;

            case 2:
                viewMyTicket();
                break;

            case 3:
                printf("\n============================================\n");
                printf("       THANK YOU FOR TRAVELLING WITH US\n");
                printf("              COME AGAIN!\n");
                printf("============================================\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Display heading
void displayHeader(void)
{
    printf("\n");
    printf("============================================\n");
    printf("             BUS TICKET BOOKING\n");
    printf("============================================\n");
    printf("          SAFE JOURNEY, HAPPY JOURNEY\n");
    printf("============================================\n");
}

// Display main menu
void displayMenu(void)
{
    printf("\n============== MAIN MENU ==============\n");
    printf("1. Book a Ticket\n");
    printf("2. View My Ticket\n");
    printf("3. Exit\n");
    printf("=======================================\n");
}

// Display available routes
void displayAvailableRoutes(void)
{
    int i;

    printf("\n=============== AVAILABLE ROUTES ===============\n\n");

    for(i = 0; i < TOTAL_DIVISIONS; i++)
    {
        printf("%d. %s\n", i + 1, divisions[i]);
    }

    printf("\n================================================\n");
}

// Read string input
void readText(char text[], int size)
{
    if(fgets(text, size, stdin) != NULL)
    {
        text[strcspn(text, "\n")] = '\0';
    }
    else
    {
        text[0] = '\0';
    }
}

// Read integer input
int readInteger(void)
{
    char input[50];
    char *end;
    long value;

    while(1)
    {
        readText(input, sizeof(input));

        value = strtol(input, &end, 10);

        while(isspace((unsigned char)*end))
        {
            end++;
        }

        if(end != input && *end == '\0' &&
           value >= 1 && value <= 1000000)
        {
            return (int)value;
        }

        printf("Invalid input! Enter a valid number: ");
    }
}

// Compare strings without case sensitivity
int sameText(char a[], char b[])
{
    int i = 0;

    while(a[i] != '\0' && b[i] != '\0')
    {
        if(tolower((unsigned char)a[i]) !=
           tolower((unsigned char)b[i]))
        {
            return 0;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

// Find division
int findDivision(char name[])
{
    int i;

    for(i = 0; i < TOTAL_DIVISIONS; i++)
    {
        if(sameText(name, divisions[i]))
        {
            return i;
        }
    }

    return -1;
}

// Validate journey date
int isDateValid(char date[])
{
    int day, month, year;
    int i;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if(strlen(date) != 10)
    {
        return 0;
    }

    if(date[2] != '-' || date[5] != '-')
    {
        return 0;
    }

    for(i = 0; i < 10; i++)
    {
        if(i != 2 && i != 5 &&
           !isdigit((unsigned char)date[i]))
        {
            return 0;
        }
    }

    day = (date[0] - '0') * 10 + (date[1] - '0');

    month = (date[3] - '0') * 10 + (date[4] - '0');

    year = (date[6] - '0') * 1000 +
           (date[7] - '0') * 100 +
           (date[8] - '0') * 10 +
           (date[9] - '0');

    if(year < 2026 || month < 1 || month > 12)
    {
        return 0;
    }

    if(year % 400 == 0 ||
       (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    if(day < 1 || day > daysInMonth[month - 1])
    {
        return 0;
    }

    return 1;
}

// Find bus using bus number
int findBusIndex(int busNo)
{
    int i;

    for(i = 0; i < TOTAL_BUSES; i++)
    {
        if(buses[i].busNo == busNo)
        {
            return i;
        }
    }

    return -1;
}

// Count booked seats for a particular bus, route and date
int countBookedSeats(int busNo, struct Journey *journey)
{
    int i, j;
    int count = 0;

    for(i = 0; i < bookingCount; i++)
    {
        if(bookings[i].busNo == busNo &&
           sameText(bookings[i].journey.from, journey->from) &&
           sameText(bookings[i].journey.to, journey->to) &&
           sameText(bookings[i].journey.travelDate,
                    journey->travelDate))
        {
            for(j = 0; j < bookings[i].seatCount; j++)
            {
                count++;
            }
        }
    }

    return count;
}

// Check whether a particular seat is booked
int isSeatBooked(int busNo, int seatNo, struct Journey *journey)
{
    int i, j;

    for(i = 0; i < bookingCount; i++)
    {
        if(bookings[i].busNo == busNo &&
           sameText(bookings[i].journey.from, journey->from) &&
           sameText(bookings[i].journey.to, journey->to) &&
           sameText(bookings[i].journey.travelDate,
                    journey->travelDate))
        {
            for(j = 0; j < bookings[i].seatCount; j++)
            {
                if(bookings[i].seatNumbers[j] == seatNo)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

// Display buses with available and booked seats
void displayAvailableBuses(struct Journey *journey)
{
    int i;
    int bookedSeats;
    int availableSeats;

    printf("\n================ AVAILABLE BUSES ================\n\n");

    printf("%-8s %-15s %-12s %-12s %-12s %-11s %-10s %-8s\n",
           "Bus No", "Company", "Type", "Departure",
           "Arrival", "Fare", "Available", "Booked");

    printf("--------------------------------------------------------------------------------------\n");

    for(i = 0; i < TOTAL_BUSES; i++)
    {
        bookedSeats = countBookedSeats(buses[i].busNo, journey);

        availableSeats = buses[i].totalSeats - bookedSeats;

        printf("%-8d %-15s %-12s %-12s %-12s Tk.%-8.2f %-10d %-8d\n",
               buses[i].busNo,
               buses[i].company,
               buses[i].type,
               buses[i].departureTime,
               buses[i].arrivalTime,
               buses[i].fare,
               availableSeats,
               bookedSeats);
    }

    printf("======================================================================================\n");
}

// Display seat layout
void displaySeatLayout(int busIndex, struct Journey *journey)
{
    int i, side;
    int seat;
    int totalSeats = buses[busIndex].totalSeats;
    char seatName[10];

    printf("\n================ SEAT LAYOUT ================\n\n");

    printf("       LEFT SIDE                         RIGHT SIDE\n\n");

    for(i = 0; i < totalSeats / 4; i++)
    {
        for(side = 0; side < 4; side++)
        {
            seat = i * 4 + side + 1;

            if(isSeatBooked(buses[busIndex].busNo,
                            seat, journey))
            {
                sprintf(seatName, "%c%d X",
                        'A' + i, side + 1);
            }
            else
            {
                sprintf(seatName, "%c%d",
                        'A' + i, side + 1);
            }

            if(side == 0)
            {
                printf(" %-8s", seatName);
            }
            else if(side == 1)
            {
                printf(" %-8s", seatName);
                printf("          ");
            }
            else
            {
                printf(" %-8s", seatName);
            }
        }

        printf("\n");
    }

    printf("\nX = BOOKED\n");
    printf("=============================================\n");
}

// Select multiple seats
void selectSeats(struct Booking *booking, int busIndex)
{
    char input[200];
    char *token;
    int row, column, seatNo;
    int count, duplicate, i;
    int totalSeats = buses[busIndex].totalSeats;

    while(1)
    {
        printf("\nEnter seat numbers (Example: A1,A2,B3): ");

        readText(input, sizeof(input));

        count = 0;

        token = strtok(input, ",");

        while(token != NULL)
        {
            while(isspace((unsigned char)*token))
            {
                token++;
            }

            if(strlen(token) < 2 ||
               !isalpha((unsigned char)token[0]) ||
               !isdigit((unsigned char)token[1]) ||
               token[2] != '\0')
            {
                count = -1;
                break;
            }

            row = toupper((unsigned char)token[0]) - 'A';
            column = token[1] - '1';

            if(row < 0 || row >= 10 ||
               column < 0 || column >= 4)
            {
                count = -1;
                break;
            }

            seatNo = row * 4 + column + 1;

            if(seatNo > totalSeats)
            {
                count = -1;
                break;
            }

            if(isSeatBooked(buses[busIndex].busNo,
                            seatNo, &booking->journey))
            {
                count = -1;
                break;
            }

            duplicate = 0;

            for(i = 0; i < count; i++)
            {
                if(booking->seatNumbers[i] == seatNo)
                {
                    duplicate = 1;
                    break;
                }
            }

            if(duplicate || count >= totalSeats ||
               count >= MAX_SEATS)
            {
                count = -1;
                break;
            }

            booking->seatNumbers[count] = seatNo;
            count++;

            token = strtok(NULL, ",");
        }

        if(count > 0)
        {
            break;
        }

        printf("Invalid or unavailable seat selection!\n");

        displaySeatLayout(busIndex, &booking->journey);
    }

    booking->seatCount = count;

    booking->totalFare = buses[busIndex].fare * count;
}

// Load previous bookings from file
void loadBookings(void)
{
    FILE *file;

    file = fopen("bus_bookings_v3.dat", "rb");

    if(file == NULL)
    {
        bookingCount = 0;
        return;
    }

    bookingCount = 0;

    while(bookingCount < MAX_BOOKINGS &&
          fread(&bookings[bookingCount],
                sizeof(struct Booking), 1, file) == 1)
    {
        bookingCount++;
    }

    fclose(file);
}

// Save booking information
int saveBooking(struct Booking *booking)
{
    FILE *file;

    if(bookingCount >= MAX_BOOKINGS)
    {
        printf("\nBooking storage is full!\n");
        return 0;
    }

    file = fopen("bus_bookings_v3.dat", "ab");

    if(file == NULL)
    {
        printf("\nFile opening error!\n");
        return 0;
    }

    if(fwrite(booking, sizeof(struct Booking), 1, file) != 1)
    {
        printf("\nCould not save booking!\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    bookings[bookingCount] = *booking;
    bookingCount++;

    return 1;
}

// Print ticket
void printTicket(struct Booking *booking, struct Bus *bus)
{
    int i;
    int seat;

    printf("\n\n");
    printf("================================================\n");
    printf("                  BUS TICKET\n");
    printf("================================================\n");

    printf("Booking ID   : %d\n", booking->bookingID);
    printf("Passenger    : %s\n", booking->passenger.name);
    printf("Phone        : %s\n", booking->passenger.phone);

    printf("From         : %s\n", booking->journey.from);
    printf("To           : %s\n", booking->journey.to);
    printf("Journey Date : %s\n", booking->journey.travelDate);

    printf("Company      : %s\n", bus->company);
    printf("Bus Number   : %d\n", bus->busNo);
    printf("Bus Type     : %s\n", bus->type);

    printf("Departure    : %s\n", bus->departureTime);
    printf("Arrival      : %s\n", bus->arrivalTime);

    printf("\nSelected Seats: ");

    for(i = 0; i < booking->seatCount; i++)
    {
        seat = booking->seatNumbers[i];

        printf("%c%d",
               'A' + (seat - 1) / 4,
               (seat - 1) % 4 + 1);

        if(i < booking->seatCount - 1)
        {
            printf(", ");
        }
    }

    printf("\n");

    printf("Total Seats  : %d\n", booking->seatCount);
    printf("Fare per Seat: Tk. %.2f\n", bus->fare);

    printf("-----------------------------------------------\n");

    printf("TOTAL FARE   : Tk. %.2f\n", booking->totalFare);

    printf("================================================\n");
    printf("              HAVE A SAFE JOURNEY!\n");
    printf("================================================\n");
}

// Main booking process
void bookTicket(void)
{
    struct Booking booking;

    int fromIndex, toIndex;
    int busIndex, busNo;
    int availableSeats;

    if(bookingCount >= MAX_BOOKINGS)
    {
        printf("\nBooking storage is full!\n");
        return;
    }

    // Select starting division
    displayAvailableRoutes();

    while(1)
    {
        printf("\nFrom: ");

        readText(booking.journey.from,
                 sizeof(booking.journey.from));

        fromIndex = findDivision(booking.journey.from);

        if(fromIndex != -1)
        {
            strcpy(booking.journey.from, divisions[fromIndex]);
            break;
        }

        printf("Invalid division! Try again.\n");
    }

    // Select destination
    while(1)
    {
        printf("To: ");

        readText(booking.journey.to,
                 sizeof(booking.journey.to));

        toIndex = findDivision(booking.journey.to);

        if(toIndex != -1 && toIndex != fromIndex)
        {
            strcpy(booking.journey.to, divisions[toIndex]);
            break;
        }

        printf("Invalid destination! Try again.\n");
    }

    // Enter journey date
    while(1)
    {
        printf("\nEnter Journey Date (DD-MM-YYYY): ");

        readText(booking.journey.travelDate,
                 sizeof(booking.journey.travelDate));

        if(isDateValid(booking.journey.travelDate))
        {
            break;
        }

        printf("Invalid date! Please use DD-MM-YYYY.\n");
    }

    // Display available buses
    displayAvailableBuses(&booking.journey);

    // Select bus
    while(1)
    {
        printf("\nSelect Bus Number: ");

        busNo = readInteger();

        busIndex = findBusIndex(busNo);

        if(busIndex != -1)
        {
            availableSeats = buses[busIndex].totalSeats -
                countBookedSeats(busNo, &booking.journey);

            if(availableSeats > 0)
            {
                break;
            }

            printf("Sorry! This bus is fully booked.\n");
        }
        else
        {
            printf("Invalid bus number! Try again.\n");
        }
    }

    // Display seat layout
    displaySeatLayout(busIndex, &booking.journey);

    // Select seats
    selectSeats(&booking, busIndex);

    // Enter passenger information
    printf("\n=============== PASSENGER INFORMATION ===============\n");

    printf("Enter Passenger Name: ");

    readText(booking.passenger.name,
             sizeof(booking.passenger.name));

    printf("Enter Phone Number: ");

    readText(booking.passenger.phone,
             sizeof(booking.passenger.phone));

    // Generate booking ID
    booking.bookingID = (int)time(NULL);

    booking.busNo = busNo;

    // Save booking
    if(saveBooking(&booking))
    {
        printTicket(&booking, &buses[busIndex]);
    }
    else
    {
        printf("\nBooking could not be completed.\n");
    }
}

// View passenger's tickets using phone number
void viewMyTicket(void)
{
    char phone[20];
    int i;
    int found = 0;
    int busIndex;

    printf("\n========== VIEW MY TICKET ==========\n");

    printf("Enter your phone number: ");
    readText(phone, sizeof(phone));

    for(i = 0; i < bookingCount; i++)
    {
        if(strcmp(bookings[i].passenger.phone, phone) == 0)
        {
            busIndex = findBusIndex(bookings[i].busNo);

            if(busIndex != -1)
            {
                printTicket(&bookings[i], &buses[busIndex]);
                found = 1;
            }
        }
    }

    if(!found)
    {
        printf("\nNo ticket found with this phone number!\n");
    }
}
