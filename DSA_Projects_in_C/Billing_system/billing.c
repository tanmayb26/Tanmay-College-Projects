
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include <time.h>

#define MAX 20   // Maximum items per bill

void input(char str[], int size)
{
    fgets(str, size, stdin);   // Read full string
    str[strcspn(str, "\n")] = '\0';   // Remove newline
}

int getNumber()
{
    char str[50];
    int n;
    char extra;

    while(1)
    {
        input(str, sizeof(str));

        if(sscanf(str, "%d %c", &n, &extra) == 1)
            return n;   // Return valid integer

        printf("Enter a valid number: ");
    }
}

void belowThousand(int n)
{
    char *one[] = {"", "One", "Two", "Three", "Four",
        "Five", "Six", "Seven", "Eight", "Nine",
        "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen",
        "Seventeen", "Eighteen", "Nineteen"};

    char *ten[] = {"", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};

    if(n >= 100)
    {
        printf("%s Hundred ", one[n / 100]);   // Print hundreds
        n %= 100;
    }

    if(n >= 20)
    {
        printf("%s ", ten[n / 10]);   // Print tens
        n %= 10;
    }

    if(n > 0 && n < 20)
        printf("%s ", one[n]);   // Print remaining number
}

void numberWords(long n)
{
    if(n >= 10000000)
    {
        numberWords(n / 10000000);   // Convert crore
        printf("Crore ");
        n %= 10000000;
    }

    if(n >= 100000)
    {
        numberWords(n / 100000);   // Convert lakh
        printf("Lakh ");
        n %= 100000;
    }

    if(n >= 1000)
    {
        numberWords(n / 1000);   // Convert thousand
        printf("Thousand ");
        n %= 1000;
    }

    if(n > 0)
        belowThousand(n);   // Convert remaining number
}

int main()
{
    MYSQL *conn;       // Database connection
    MYSQL_RES *res;    // Query result
    MYSQL_ROW row;     // Database row

    char customer[100], mobile[20];
    char query[1000];
    char safeName[201], safeMobile[41];

    char itemNames[MAX][100];

    int itemIDs[MAX];
    int quantities[MAX];
    double prices[MAX];
    double amounts[MAX];

    int choice, itemID, qty, stock;
    int count, i;
    int customerID, billID;

    double subtotal, gst, total;
    long rupees;
    int paise;

    char date[20];
    time_t now;
    struct tm *t;

    conn = mysql_init(NULL);   // Initialize MySQL

    if(conn == NULL)
    {
        printf("MySQL Initialization Failed!");
        return 1;
    }

    if(!mysql_real_connect(conn,
        "127.0.0.1",
        "root",
        "tanmay2604",
        "billing_system",
        3307,
        NULL,
        0))   // Connect to database
    {
        printf("\nConnection Failed: %s", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    while(1)   // Display menu repeatedly
    {
        printf("\n====================================");
        printf("\n       TANMAY BILLING SYSTEM");
        printf("\n====================================");
        printf("\n1. Generate New Bill");
        printf("\n2. Exit");
        printf("\n====================================");
        printf("\nEnter Your Choice: ");

        choice = getNumber();

        if(choice == 2)
            break;   // Exit menu

        if(choice != 1)
        {
            printf("\nInvalid Choice!");
            continue;
        }

        count = 0;
        subtotal = 0;   // Initialize bill values

        printf("\nEnter Customer Name: ");
        input(customer, sizeof(customer));

        printf("Enter Mobile Number: ");
        input(mobile, sizeof(mobile));

        mysql_real_escape_string(conn, safeName,
                                 customer, strlen(customer));

        mysql_real_escape_string(conn, safeMobile,
                                 mobile, strlen(mobile));

        if(mysql_query(conn, "START TRANSACTION"))   // Start transaction
        {
            printf("\nTransaction Error: %s", mysql_error(conn));
            continue;
        }

        sprintf(query,
            "INSERT INTO customers(customer_name,mobile) "
            "VALUES('%s','%s')",
            safeName, safeMobile);

        if(mysql_query(conn, query))   // Insert customer
        {
            printf("\nCustomer Error: %s", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            continue;
        }

        customerID = mysql_insert_id(conn);   // Get customer ID

        sprintf(query,
            "INSERT INTO bills(bill_date,customer_id,subtotal,gst_amount,total) "
            "VALUES(CURDATE(),%d,0,0,0)",
            customerID);

        if(mysql_query(conn, query))   // Create new bill
        {
            printf("\nBill Error: %s", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            continue;
        }

        billID = mysql_insert_id(conn);   // Get bill ID

        printf("\nCustomer Added Successfully!");

        printf("\n\n========== AVAILABLE ITEMS ==========\n");

        if(mysql_query(conn,
            "SELECT item_id,item_name,price,stock FROM items"))
        {
            printf("\nItem Error: %s", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            continue;
        }

        res = mysql_store_result(conn);   // Store query result

        printf("\n%-5s %-15s %10s %8s",
            "ID", "Item Name", "Price", "Stock");

        printf("\n---------------------------------------------");

        while((row = mysql_fetch_row(res)))   // Fetch each product
        {
            printf("\n%-5s %-15s %10s %8s",
                row[0], row[1], row[2], row[3]);
        }

        mysql_free_result(res);   // Free result memory

        printf("\n\n========== ADD ITEMS ==========\n");

        while(count < MAX)   // Add maximum 20 items
        {
            printf("\nEnter Product ID (0 to finish): ");
            itemID = getNumber();

            if(itemID == 0)
                break;   // Stop adding items

            if(itemID < 0)
            {
                printf("\nInvalid Product ID!");
                continue;
            }

            sprintf(query,
                "SELECT item_name,price,stock FROM items "
                "WHERE item_id=%d",
                itemID);

            if(mysql_query(conn, query))
            {
                printf("\nQuery Error: %s", mysql_error(conn));
                continue;
            }

            res = mysql_store_result(conn);
            row = mysql_fetch_row(res);

            if(row == NULL)   // Check product ID
            {
                printf("\nInvalid Product ID!");
                mysql_free_result(res);
                continue;
            }

            strcpy(itemNames[count], row[0]);
            prices[count] = atof(row[1]);
            stock = atoi(row[2]);

            mysql_free_result(res);

            printf("Enter Quantity: ");
            qty = getNumber();

            if(qty <= 0)
            {
                printf("\nInvalid Quantity!");
                continue;
            }

            if(qty > stock)   // Check available stock
            {
                printf("\nInsufficient Stock! Available: %d", stock);
                continue;
            }

            itemIDs[count] = itemID;
            quantities[count] = qty;
            amounts[count] = prices[count] * qty;   // Calculate amount

            subtotal += amounts[count];   // Update subtotal

            sprintf(query,
                "UPDATE items SET stock=stock-%d "
                "WHERE item_id=%d AND stock >= %d",
                qty, itemID, qty);

            if(mysql_query(conn, query) ||
               mysql_affected_rows(conn) != 1)   // Update stock
            {
                printf("\nStock Update Failed!");
                mysql_query(conn, "ROLLBACK");
                count = 0;
                break;
            }

            sprintf(query,
                "INSERT INTO bill_details"
                "(bill_id,item_id,quantity,price,amount) "
                "VALUES(%d,%d,%d,%.2f,%.2f)",
                billID, itemID, qty, prices[count], amounts[count]);

            if(mysql_query(conn, query))   // Insert bill details
            {
                printf("\nBill Details Error: %s", mysql_error(conn));
                mysql_query(conn, "ROLLBACK");
                count = 0;
                break;
            }

            printf("\nItem Added Successfully!");

            count++;
        }

        if(count == 0)
        {
            mysql_query(conn, "ROLLBACK");   // Cancel empty bill
            printf("\nNo Items Added. Bill Cancelled!");
            continue;
        }

        gst = subtotal * 18.0 / 100.0;   // Calculate GST
        total = subtotal + gst;          // Calculate grand total

        sprintf(query,
            "UPDATE bills SET subtotal=%.2f,"
            "gst_amount=%.2f,total=%.2f WHERE bill_id=%d",
            subtotal, gst, total, billID);

        if(mysql_query(conn, query))   // Update bill amount
        {
            printf("\nBill Update Error: %s", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            continue;
        }

        if(mysql_query(conn, "COMMIT"))   // Save transaction
        {
            printf("\nBill Save Error: %s", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            continue;
        }

        now = time(NULL);   // Get current date
        t = localtime(&now);
        strftime(date, sizeof(date), "%d/%m/%Y", t);

        printf("\n\n");

        printf("================================================\n");
        printf("             TANMAY BILLING SYSTEM\n");
        printf("                   TAX INVOICE\n");
        printf("================================================\n");

        printf("\nSHOP DETAILS\n");
        printf("Shop Name : Tanmay General Store\n");
        printf("Address   : Mumbai, Maharashtra\n");
        printf("Contact   : 9876543210\n");

        printf("\n------------------------------------------------\n");

        printf("Invoice No : BILL%03d\n", billID);
        printf("Date       : %s\n", date);

        printf("\nCUSTOMER DETAILS\n");
        printf("Customer Name : %s\n", customer);
        printf("Mobile        : %s\n", mobile);

        printf("\n------------------------------------------------\n");
        printf("ITEM DETAILS\n\n");

        printf("%-5s %-12s %5s %9s %11s\n",
            "No.", "Item", "Qty", "Price", "Amount");

        printf("------------------------------------------------\n");

        for(i = 0; i < count; i++)   // Display all bill items
        {
            printf("%-5d %-12s %5d %9.2f %11.2f\n",
                i + 1,
                itemNames[i],
                quantities[i],
                prices[i],
                amounts[i]);
        }

        printf("------------------------------------------------\n");

        printf("%-32s %12.2f\n", "Subtotal:", subtotal);
        printf("%-32s %12.2f\n", "GST (18%):", gst);

        printf("\n================================================\n");
        printf("%-32s %12.2f\n", "GRAND TOTAL:", total);
        printf("================================================\n");

        rupees = (long)total;   // Extract rupees
        paise = (int)((total - rupees) * 100 + 0.5);   // Extract paise

        printf("\nAmount in Words:\n");

        if(rupees == 0)
            printf("Zero ");
        else
            numberWords(rupees);   // Convert rupees into words

        printf("Rupees ");

        if(paise > 0)
        {
            printf("and ");
            numberWords(paise);   // Convert paise into words
            printf("Paise ");
        }

        printf("Only.\n");

        printf("\n              THANK YOU!\n");
        printf("               VISIT AGAIN\n");
        printf("================================================\n");

        printf("\nBill Saved Successfully in MySQL!");
        printf("\nStock Updated Successfully!\n");
    }

    mysql_close(conn);   // Close database connection

    printf("\nThank You for Using Billing System!\n");

    return 0;   // End program successfully
}
