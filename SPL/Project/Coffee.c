
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 7
#define FILE_NAME "coffee_bill.txt"

// Structure for coffee information
struct Coffee
{
    char name[30];
    float price;
};

// Structure for customer information
struct Customer
{
    char name[50];
};

// Structure for bill information
struct Bill
{
    int orderNo;
    struct Customer customer;
    int quantities[SIZE];

    float subtotal;
    float discount;
    float vat;
    float totalBill;
    float cash;
    float change;
};

// Coffee menu
struct Coffee coffeeMenu[SIZE] =
{
    {"Espresso", 120},
    {"Americano", 150},
    {"Cappuccino", 180},
    {"Latte", 200},
    {"Mocha", 220},
    {"Cold Coffee", 180},
    {"Frappe", 250}
};


// Function prototypes
int readInteger(char message[], int min, int max);
float readMoney(char message[]);

void displayHeader(void);
void displayCoffeeMenu(void);

float calculateSubtotal(struct Bill *bill);
float calculateDiscount(float subtotal);
float calculateVAT(float amount);
void calculateBill(struct Bill *bill);

void receivePayment(struct Bill *bill);
void printReceipt(struct Bill *bill);
void createBill(void);
void saveBill(struct Bill *bill);


// Read and validate integer input
int readInteger(char message[], int min, int max)
{
    char input[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Input error. Try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (end == input || *end != '\0' ||
            value < min || value > max)
        {
            printf("Invalid input! Enter a number between %d and %d.\n",
                   min, max);
            continue;
        }

        return (int)value;
    }
}


// Read and validate money
float readMoney(char message[])
{
    char input[100];
    char *end;
    float value;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Input error. Try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtof(input, &end);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (end == input || *end != '\0' || value < 0)
        {
            printf("Invalid amount! Please try again.\n");
            continue;
        }

        return value;
    }
}


// Display welcome header
void displayHeader(void)
{
    printf("\n");
    printf("================================================\n");
    printf("                  COFFEE HOUSE                  \n");
    printf("             FRESH COFFEE, FRESH MOMENTS        \n");
    printf("================================================\n");

    printf("\nCOFFEE SHOP BILLING SYSTEM\n");
    printf("================================================\n");
}


// Display coffee menu
void displayCoffeeMenu(void)
{
    int i;

    printf("\n                    COFFEE MENU\n");
    printf("------------------------------------------------\n");
    printf("%-5s %-25s %s\n", "No.", "Coffee Name", "Price");
    printf("------------------------------------------------\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%-5d %-25s Tk. %.2f\n",
               i + 1, coffeeMenu[i].name, coffeeMenu[i].price);
    }

    printf("------------------------------------------------\n");
    printf("0. Finish Order\n");
    printf("================================================\n");
}


// Calculate subtotal
float calculateSubtotal(struct Bill *bill)
{
    int i;
    float subtotal = 0;

    for (i = 0; i < SIZE; i++)
    {
        subtotal += bill->quantities[i] * coffeeMenu[i].price;
    }

    return subtotal;
}


// Calculate discount
float calculateDiscount(float subtotal)
{
    if (subtotal >= 500)
    {
        return subtotal * 0.05;
    }

    return 0;
}


// Calculate VAT
float calculateVAT(float amount)
{
    return amount * 0.05;
}


// Calculate complete bill
void calculateBill(struct Bill *bill)
{
    bill->subtotal = calculateSubtotal(bill);

    bill->discount = calculateDiscount(bill->subtotal);

    bill->vat = calculateVAT(bill->subtotal - bill->discount);

    bill->totalBill = bill->subtotal - bill->discount + bill->vat;
}


// Receive payment and calculate change
void receivePayment(struct Bill *bill)
{
    while (1)
    {
        bill->cash = readMoney("Enter received cash: Tk. ");

        if (bill->cash >= bill->totalBill)
        {
            break;
        }

        printf("Insufficient cash! Please enter enough money.\n");
    }

    bill->change = bill->cash - bill->totalBill;
}


// Print customer receipt
void printReceipt(struct Bill *bill)
{
    int i;

    printf("\n");
    printf("================================================\n");
    printf("                  COFFEE HOUSE                  \n");
    printf("             FRESH COFFEE, FRESH MOMENTS        \n");
    printf("================================================\n");
    printf("                 CUSTOMER RECEIPT               \n");
    printf("================================================\n");

    printf("Order No: %03d\n", bill->orderNo);

    printf("------------------------------------------------\n");
    printf("%-22s %-6s %s\n", "Coffee Name", "Qty", "Total");
    printf("------------------------------------------------\n");

    for (i = 0; i < SIZE; i++)
    {
        if (bill->quantities[i] > 0)
        {
            printf("%-22s %-6d Tk. %.2f\n",
                   coffeeMenu[i].name,
                   bill->quantities[i],
                   bill->quantities[i] * coffeeMenu[i].price);
        }
    }

    printf("------------------------------------------------\n");

    printf("Subtotal:             Tk. %.2f\n", bill->subtotal);
    printf("Discount:             Tk. %.2f\n", bill->discount);
    printf("VAT:                  Tk. %.2f\n", bill->vat);

    printf("------------------------------------------------\n");

    printf("TOTAL BILL:           Tk. %.2f\n", bill->totalBill);
    printf("Cash Received:        Tk. %.2f\n", bill->cash);
    printf("Change:               Tk. %.2f\n", bill->change);

    printf("================================================\n");
    printf("             THANK YOU FOR VISITING!            \n");
    printf("                PLEASE COME AGAIN                \n");
    printf("================================================\n");
}


// Save current bill to a file
void saveBill(struct Bill *bill)
{
    FILE *fp;

    fp = fopen(FILE_NAME, "a");

    if (fp == NULL)
    {
        printf("Error: Unable to save the bill.\n");
        return;
    }

    fprintf(fp, "Order No: %03d\n", bill->orderNo);
    fprintf(fp, "Subtotal: %.2f\n", bill->subtotal);
    fprintf(fp, "Discount: %.2f\n", bill->discount);
    fprintf(fp, "VAT: %.2f\n", bill->vat);
    fprintf(fp, "Total Bill: %.2f\n", bill->totalBill);
    fprintf(fp, "Cash: %.2f\n", bill->cash);
    fprintf(fp, "Change: %.2f\n", bill->change);
    fprintf(fp, "------------------------------\n");

    fclose(fp);
}


// Create a new bill
void createBill(void)
{
    struct Bill newBill = {0};

    int choice;
    int quantity;
    int i;
    int hasItem = 0;

    newBill.orderNo = 1;

    strcpy(newBill.customer.name, "Walk-in Customer");

    displayCoffeeMenu();

    while (1)
    {
        choice = readInteger("Enter your choice: ", 0, SIZE);

        if (choice == 0)
        {
            break;
        }

        quantity = readInteger("Enter quantity: ", 1, 1000);

        newBill.quantities[choice - 1] += quantity;

        printf("\n");
        printf("Selected Item: %s\n", coffeeMenu[choice - 1].name);
        printf("Price: Tk. %.2f\n", coffeeMenu[choice - 1].price);
        printf("Quantity: %d\n", quantity);
        printf("Item Total: Tk. %.2f\n",
               coffeeMenu[choice - 1].price * quantity);
    }

    for (i = 0; i < SIZE; i++)
    {
        if (newBill.quantities[i] > 0)
        {
            hasItem = 1;
            break;
        }
    }

    if (!hasItem)
    {
        printf("\nNo items selected. Bill cancelled.\n");
        return;
    }

    printf("\nOrder completed!\n");

    calculateBill(&newBill);

    printf("\n");
    printf("================================================\n");
    printf("                  BILL SUMMARY                  \n");
    printf("================================================\n");

    printf("Subtotal:             Tk. %.2f\n", newBill.subtotal);
    printf("Discount (5%%):        Tk. %.2f\n", newBill.discount);
    printf("VAT (5%%):             Tk. %.2f\n", newBill.vat);

    printf("------------------------------------------------\n");

    printf("TOTAL BILL:           Tk. %.2f\n", newBill.totalBill);

    printf("================================================\n");

    receivePayment(&newBill);

    printReceipt(&newBill);

    saveBill(&newBill);
}


// Main function
int main(void)
{
    displayHeader();

    printf("\nPress ENTER to create a new bill...");

    getchar();

    createBill();

    return 0;
}
