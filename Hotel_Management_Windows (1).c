#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define MAX 500
#define FLOORS 8
#define ROOMS_PER_FLOOR 8
#define TOTAL_ROOMS 64


struct Customer
{
    char name[50];
    char phone[20];

    int room;
    char type[10];

    char inDate[11];
    char inTime[6];

    char plannedOutDate[11];
    char plannedOutTime[6];

    double advance;
    double totalBill;
    double due;
    double perDayRent;

    char status[5];

    char actualOutDate[11];
    char actualOutTime[6];

    double paidNow;
    double refund;

    int rating;
    char comment[200];
};

struct Customer customer[MAX];
int totalCustomers = 0;

/* ---------- INPUT FUNCTIONS ---------- */

void inputString(char str[], int size)
{
    int ch;

    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    /* Clear remaining characters if the input line is too long. */
    if (strchr(str, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* discard extra characters */
        }
    }

    /* Remove newline, if present. */
    str[strcspn(str, "\n")] = '\0';
}

int inputInt()
{
    char line[50];
    int x = 0;

    if (fgets(line, sizeof(line), stdin) != NULL)
        sscanf(line, "%d", &x);

    return x;
}

double inputDouble()
{
    char line[50];
    double x = 0;

    if (fgets(line, sizeof(line), stdin) != NULL)
        sscanf(line, "%lf", &x);

    return x;
}

/* ---------- WINDOWS CONSOLE DESIGN ---------- */

void gotoxy(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void setcolor(int color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;

    if (GetConsoleScreenBufferInfo(hConsole, &info))
    {
        WORD attributes = (info.wAttributes & 0xF0) + (color & 0x0F);
        SetConsoleTextAttribute(hConsole, attributes);
    }
}

void setCursorVisible(int visible)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 25;
    cursorInfo.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void drawLine(int x, int y, int length)
{
    int i;
    setcolor(6);
    gotoxy(x, y);
    printf("%c", 201);
    for (i = 1; i < length; i++)
        printf("%c", 205);
    printf("%c", 187);
    setcolor(7);
}

void loadingScreen(void)
{
    int i;
    setCursorVisible(0);
    system("cls");
    setcolor(11);
    printf("\n\n\n\n\n\n\n\t\t\t	HOTEL MANAGEMENT SYSTEM\n");
    setcolor(7);
    printf("\n\t\t\t\tPLEASE WAIT, SYSTEM IS LOADING...\n\n\t\t\t\t");
    setcolor(6);
    for (i = 0; i < 50; i++)
    {
        printf("%c", 219);
        Sleep(35);
    }
    setcolor(7);
    system("cls");
}

void endScreen(void)
{
    int i;
    system("cls");
    setcolor(6);
    printf("\n\n\n\n\n\n\t\t\t\tPLEASE WAIT...\n\n\t\t\t\t");
    for (i = 0; i < 40; i++)
    {
        printf("%c", 219);
        Sleep(25);
    }
    system("cls");
    setcolor(10);
    gotoxy(25, 10);
    printf("%c", 201);
    for (i = 0; i < 55; i++) printf("%c", 205);
    printf("%c", 187);
    gotoxy(25, 11);
    printf("%c", 186);
    gotoxy(81, 11);
    printf("%c", 186);
    gotoxy(25, 12);
    printf("%c", 200);
    for (i = 0; i < 55; i++) printf("%c", 205);
    printf("%c", 188);
    gotoxy(32, 11);
    printf("THANK YOU FOR USING HOTEL MANAGEMENT SYSTEM");
    setcolor(7);
    gotoxy(0, 15);
    getch();
}

void screenTitle(const char title[])
{
    system("cls");
    setCursorVisible(1);
    setcolor(6);
    gotoxy(20, 2);
    printf("%c", 201);
    {
        int i;
        for (i = 0; i < 65; i++) printf("%c", 205);
    }
    printf("%c", 187);
    gotoxy(20, 3);
    printf("%c", 186);
    gotoxy(86, 3);
    printf("%c", 186);
    gotoxy(20, 4);
    printf("%c", 200);
    {
        int i;
        for (i = 0; i < 65; i++) printf("%c", 205);
    }
    printf("%c", 188);
    setcolor(11);
    gotoxy(35, 3);
    printf("%s", title);
    setcolor(7);
    gotoxy(25, 6);
}

void pauseScreen(void)
{
    setCursorVisible(1);
    setcolor(8);
    printf("\n\nPress any key to return to menu...");
    setcolor(7);
    getch();
}

/* ---------- DATE AND TIME ---------- */

/* Date format: DD-MM-YYYY
   Time format: HH:MM */

time_t convertToTime(char date[], char time[])
{
    struct tm t;
    int day, month, year;
    int hour, minute;

    memset(&t, 0, sizeof(t));

    sscanf(date, "%d-%d-%d", &day, &month, &year);
    sscanf(time, "%d:%d", &hour, &minute);

    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = 0;
    t.tm_isdst = -1;

    return mktime(&t);
}

/* ---------- ROOM FUNCTIONS ---------- */

int roomExists(int room)
{
    int floor, number;

    floor = room / 100;
    number = room % 100;

    if (floor < 1 || floor > 8)
        return 0;

    if (number < 1 || number > 8)
        return 0;

    return 1;
}

int isRoomAvailable(int room)
{
    int i;

    for (i = 0; i < totalCustomers; i++)
    {
        if (customer[i].room == room &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return 0;
        }
    }

    return 1;
}

void getRoomType(int room, char type[])
{
    int number;

    number = room % 100;

    if (number >= 1 && number <= 4)
        strcpy(type, "AC");
    else
        strcpy(type, "Non-AC");
}

void showRooms()
{
    screenTitle("ROOM STATUS");
    int floor, number, room;
    char type[10];

    printf("\n========== HOTEL ROOM STATUS ==========\n");

    for (floor = 1; floor <= FLOORS; floor++)
    {
        printf("\nFLOOR %d\n", floor);

        for (number = 1; number <= ROOMS_PER_FLOOR; number++)
        {
            room = floor * 100 + number;

            getRoomType(room, type);

            printf("Room %d | %-6s | ",
                   room, type);

            if (isRoomAvailable(room))
                printf("AVAILABLE\n");
            else
                printf("UNAVAILABLE\n");
        }
    }

    printf("\n=======================================\n");
}

/* Show only rooms that are currently available */
int showAvailableRooms()
{
    screenTitle("AVAILABLE ROOMS");
    int floor, number, room;
    int count = 0;
    char type[10];

    printf("\n========== AVAILABLE ROOMS ==========\n");

    for (floor = 1; floor <= FLOORS; floor++)
    {
        printf("\nFLOOR %d\n", floor);

        for (number = 1; number <= ROOMS_PER_FLOOR; number++)
        {
            room = floor * 100 + number;

            if (isRoomAvailable(room))
            {
                getRoomType(room, type);
                printf("Room %d | %s\n", room, type);
                count++;
            }
        }
    }

    if (count == 0)
        printf("No rooms are currently available.\n");

    printf("\nTotal available rooms: %d\n", count);
    printf("=====================================\n");

    return count;
}

/* ---------- CUSTOMER INFORMATION ---------- */

void showCustomer(int index)
{
    screenTitle("CUSTOMER INFORMATION");
    printf("\n========== CUSTOMER INFORMATION ==========\n");

    printf("Name              : %s\n", customer[index].name);
    printf("Phone             : %s\n", customer[index].phone);
    printf("Room Number       : %d\n", customer[index].room);
    printf("Room Type         : %s\n", customer[index].type);

    printf("Check-in Date     : %s\n", customer[index].inDate);
    printf("Check-in Time     : %s\n", customer[index].inTime);

    printf("Planned Check-out : %s\n",
           customer[index].plannedOutDate);

    printf("Planned Out Time  : %s\n",
           customer[index].plannedOutTime);

    printf("Advance Payment   : %.2lf\n",
           customer[index].advance);

    printf("Total Bill        : %.2lf\n",
           customer[index].totalBill);

    printf("Due Amount        : %.2lf\n",
           customer[index].due);

    printf("Room Rent/Day     : %.2lf\n",
           customer[index].perDayRent);

    printf("Status            : %s\n",
           customer[index].status);

    if (strcmp(customer[index].status, "OUT") == 0)
    {
        printf("Actual Out Date   : %s\n",
               customer[index].actualOutDate);

        printf("Actual Out Time   : %s\n",
               customer[index].actualOutTime);

        printf("Rating            : %d/5\n",
               customer[index].rating);

        printf("Comment           : %s\n",
               customer[index].comment);

        printf("Refund            : %.2lf\n",
               customer[index].refund);
    }

    printf("===========================================\n");
}

/* ---------- SEARCH CUSTOMER ---------- */

int searchCustomer()
{
    screenTitle("SEARCH CUSTOMER");
    char name[50];
    char phone[20];
    int i;

    printf("\nEnter customer name: ");
    inputString(name, sizeof(name));

    for (i = totalCustomers - 1; i >= 0; i--)
    {
        if (strcmp(customer[i].name, name) == 0 &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return i;
        }
    }

    printf("\nName not found!\n");

    printf("Now enter phone number: ");
    inputString(phone, sizeof(phone));

    for (i = totalCustomers - 1; i >= 0; i--)
    {
        if (strcmp(customer[i].phone, phone) == 0 &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return i;
        }
    }

    return -1;
}

/* ---------- NEW CUSTOMER / CHECK-IN ---------- */

void checkIn()
{
    screenTitle("NEW CUSTOMER CHECK-IN");
    struct Customer c;
    char type[10];

    int room;
    int days;
    time_t in, out;
    double hours;

    if (totalCustomers >= MAX)
    {
        printf("Customer storage is full!\n");
        return;
    }

    printf("\n========== NEW CUSTOMER CHECK-IN ==========\n");

    printf("Enter customer name: ");
    inputString(c.name, sizeof(c.name));

    printf("Enter phone number: ");
    inputString(c.phone, sizeof(c.phone));

    /* Show available rooms immediately after taking the phone number. */
    if (showAvailableRooms() == 0)
        return;

    printf("Choose an available room number: ");
    room = inputInt();

    if (!roomExists(room))
    {
        printf("Invalid room number! Please choose a room from the list.\n");
        return;
    }

    if (!isRoomAvailable(room))
    {
        printf("This room is not available! Please choose an available room.\n");
        return;
    }

    getRoomType(room, type);

    c.room = room;
    strcpy(c.type, type);

    /* Fixed room rent according to room type */
    if (strcmp(c.type, "AC") == 0)
        c.perDayRent = 3500.0;
    else
        c.perDayRent = 2000.0;

    printf("\nSelected Room : %d\n", c.room);
    printf("Room Type     : %s\n", c.type);
    printf("Room Rent/Day : %.2lf Taka\n", c.perDayRent);

    printf("Enter check-in date (DD-MM-YYYY): ");
    inputString(c.inDate, sizeof(c.inDate));

    printf("Enter check-in time (HH:MM): ");
    inputString(c.inTime, sizeof(c.inTime));

    printf("Enter planned check-out date (DD-MM-YYYY): ");
    inputString(c.plannedOutDate,
                sizeof(c.plannedOutDate));

    printf("Enter planned check-out time (HH:MM): ");
    inputString(c.plannedOutTime,
                sizeof(c.plannedOutTime));

    in = convertToTime(c.inDate, c.inTime);

    out = convertToTime(c.plannedOutDate,
                        c.plannedOutTime);

    if (difftime(out, in) <= 0)
    {
        printf("Invalid check-out date/time!\n");
        return;
    }

    hours = difftime(out, in) / 3600.0;

    days = (int)(hours / 24.0);

    if (hours > days * 24.0)
        days++;

    if (days < 1)
        days = 1;

    c.totalBill = days * c.perDayRent;

    printf("Total Bill: %.2lf\n", c.totalBill);

    printf("Enter advance payment: ");
    c.advance = inputDouble();

    if (c.advance < 0 || c.advance > c.totalBill)
    {
        printf("Invalid advance payment!\n");
        return;
    }

    c.due = c.totalBill - c.advance;

    strcpy(c.status, "IN");

    strcpy(c.actualOutDate, "-");
    strcpy(c.actualOutTime, "-");

    c.paidNow = 0;
    c.refund = 0;
    c.rating = 0;

    strcpy(c.comment, "-");

    customer[totalCustomers] = c;
    totalCustomers++;
    printf("\nCustomer successfully checked in!\n");
    printf("Room Number: %d\n", room);
    printf("Room Type  : %s\n", type);
    printf("Total Bill : %.2lf\n", c.totalBill);
    printf("Advance    : %.2lf\n", c.advance);
    printf("Due        : %.2lf\n", c.due);
}

/* ---------- CHECK-OUT ---------- */

void checkOut()
{
    screenTitle("CUSTOMER CHECK-OUT");
    int index;
    char actualDate[11];
    char actualTime[6];
    char confirm[10];

    double earlyHours;
    double refund;
    double remainingHours;
    double payment;

    time_t planned, actual;

    /* Start with no refund; extra payment will be added below. */
    refund = 0;

    index = searchCustomer();

    if (index == -1)
    {
        printf("\nNo active customer found!\n");
        return;
    }

    showCustomer(index);

    printf("\nDo you want to clear the due payment? (yes/no): ");
    inputString(confirm, sizeof(confirm));

    if (strcmp(confirm, "yes") != 0 &&
        strcmp(confirm, "YES") != 0)
    {
        printf("Check-out cancelled!\n");
        return;
    }

    if (customer[index].due > 0)
    {
        printf("Due Amount: %.2lf\n",
               customer[index].due);

        printf("Enter payment amount: ");
        payment = inputDouble();

        if (payment < customer[index].due)
        {
            printf("Payment is not enough!\n");
            return;
        }

        customer[index].paidNow = payment;

        /* Return any amount paid above the due amount. */
        refund += payment - customer[index].due;
        customer[index].due = 0;
    }

    printf("\nEnter actual check-out date (DD-MM-YYYY): ");
    inputString(actualDate, sizeof(actualDate));

    printf("Enter actual check-out time (HH:MM): ");
    inputString(actualTime, sizeof(actualTime));

    planned = convertToTime(
        customer[index].plannedOutDate,
        customer[index].plannedOutTime);

    actual = convertToTime(actualDate, actualTime);

    if (difftime(actual, convertToTime(
        customer[index].inDate,
        customer[index].inTime)) < 0)
    {
        printf("Invalid check-out time!\n");
        return;
    }

    earlyHours = difftime(planned, actual) / 3600.0;

    if (earlyHours >= 24)
    {
        int fullDays;

        fullDays = (int)(earlyHours / 24.0);

        remainingHours = earlyHours - fullDays * 24.0;

        refund += fullDays * customer[index].perDayRent;

        if (remainingHours >= 12)
        {
            refund += customer[index].perDayRent / 2.0;
        }

        printf("\nYou checked out early!\n");
        printf("Refund for early check-out: %.2lf\n", refund);
    }
    else if (earlyHours >= 12)
    {
        refund += customer[index].perDayRent / 2.0;

        printf("\nYou will get half-day room rent back.\n");
        printf("Refund: %.2lf\n", refund);
    }
    else if (earlyHours > 0)
    {
        printf("\nCongratulations! You will get a chocolate!\n");
    }
    else
    {
        printf("\nNo early check-out benefit.\n");
    }

    printf("\nRefund Amount: %.2lf\n", refund);

    customer[index].refund = refund;

    strcpy(customer[index].actualOutDate, actualDate);
    strcpy(customer[index].actualOutTime, actualTime);

    /* Rating and comment */

    printf("\n========== HOTEL FEEDBACK ==========\n");

    printf("Thank you for staying with us!\n");
    printf("We hope to see you again.\n");

    printf("\nGive us a rating (1 to 5): ");
    customer[index].rating = inputInt();

    if (customer[index].rating < 1 ||
        customer[index].rating > 5)
    {
        customer[index].rating = 0;
    }

    printf("Write your comment: ");
    inputString(customer[index].comment,
                sizeof(customer[index].comment));

    /* Make the room available */

    strcpy(customer[index].status, "OUT");
    printf("\n========== CHECK-OUT SUCCESSFUL ==========\n");
    printf("Customer : %s\n", customer[index].name);
    printf("Room     : %d\n", customer[index].room);
    printf("Refund   : %.2lf\n", customer[index].refund);
    printf("The room is now AVAILABLE.\n");
}

/* ---------- CHECK-IN HISTORY ---------- */

void showCheckInHistory(void)
{
    int i;

    screenTitle("CUSTOMER CHECK-IN HISTORY");
    setcolor(14);
    printf("\n%-5s %-22s %-15s %-8s %-10s %-12s\n",
           "NO.", "CUSTOMER NAME", "PHONE", "ROOM", "STATUS", "CHECK-IN");
    setcolor(6);
    printf("-------------------------------------------------------------------------------\n");
    setcolor(7);

    if (totalCustomers == 0)
    {
        printf("No customer records found yet.\n");
        return;
    }

    for (i = 0; i < totalCustomers; i++)
    {
        printf("%-5d %-22.22s %-15.15s %-8d %-10s %-12s\n",
               i + 1,
               customer[i].name,
               customer[i].phone,
               customer[i].room,
               strcmp(customer[i].status, "IN") == 0 ? "CHECKED-IN" : "CHECKED-OUT",
               customer[i].inDate);
    }

    setcolor(11);
    printf("\nTotal check-in records: %d\n", totalCustomers);
    setcolor(7);
}

/* ---------- DELETE A CHECKED-OUT RECORD ---------- */

void deleteCheckedOutRecord(void)
{
    int i, serial, selectedIndex, checkedOutCount;
    char confirm[10];

    screenTitle("DELETE CHECKED-OUT CUSTOMER RECORD");
    checkedOutCount = 0;

    printf("\nOnly CHECKED-OUT customer records can be deleted.\n\n");
    setcolor(14);
    printf("%-5s %-22s %-15s %-8s %-12s\n",
           "NO.", "CUSTOMER NAME", "PHONE", "ROOM", "CHECK-OUT");
    setcolor(6);
    printf("-----------------------------------------------------------------------\n");
    setcolor(7);

    for (i = 0; i < totalCustomers; i++)
    {
        if (strcmp(customer[i].status, "OUT") == 0)
        {
            checkedOutCount++;
            printf("%-5d %-22.22s %-15.15s %-8d %-12s\n",
                   checkedOutCount,
                   customer[i].name,
                   customer[i].phone,
                   customer[i].room,
                   customer[i].actualOutDate);
        }
    }

    if (checkedOutCount == 0)
    {
        printf("\nThere are no checked-out records to delete.\n");
        return;
    }

    printf("\nEnter the record number you want to delete (0 to cancel): ");
    setCursorVisible(1);
    serial = inputInt();
    setCursorVisible(0);

    if (serial == 0)
    {
        printf("Deletion cancelled.\n");
        return;
    }

    if (serial < 1 || serial > checkedOutCount)
    {
        printf("Invalid record number! No record was deleted.\n");
        return;
    }

    selectedIndex = -1;
    checkedOutCount = 0;
    for (i = 0; i < totalCustomers; i++)
    {
        if (strcmp(customer[i].status, "OUT") == 0)
        {
            checkedOutCount++;
            if (checkedOutCount == serial)
            {
                selectedIndex = i;
                break;
            }
        }
    }

    if (selectedIndex == -1)
    {
        printf("Record not found.\n");
        return;
    }

    printf("\nSelected customer: %s | Room: %d\n",
           customer[selectedIndex].name,
           customer[selectedIndex].room);
    printf("Are you sure you want to permanently delete this record? (yes/no): ");
    setCursorVisible(1);
    inputString(confirm, sizeof(confirm));
    setCursorVisible(0);

    if (strcmp(confirm, "yes") != 0 && strcmp(confirm, "YES") != 0 &&
        strcmp(confirm, "Yes") != 0)
    {
        printf("Deletion cancelled. The record is safe.\n");
        return;
    }

    /* Shift later records left to remove the selected record. */
    for (i = selectedIndex; i < totalCustomers - 1; i++)
    {
        customer[i] = customer[i + 1];
    }
    totalCustomers--;

    setcolor(10);
    printf("\nCustomer record deleted successfully.\n");
    setcolor(7);
}

/* ---------- MAIN MENU ---------- */

int main(void)
{
    int choice;

    loadingScreen();

    while (1)
    {
        system("cls");
        setCursorVisible(0);
        setcolor(6);
        gotoxy(18, 2);
        printf("%c", 201);
        {
            int i;
            for (i = 0; i < 74; i++) printf("%c", 205);
        }
        printf("%c", 187);

        gotoxy(18, 3);
        printf("%c", 186);
        gotoxy(93, 3);
        printf("%c", 186);
        gotoxy(18, 4);
        printf("%c", 204);
        for (int i = 0; i < 74; i++) printf("%c", 205);
        printf("%c", 185);

        {
            int row;
            for (row = 5; row <= 14; row++)
            {
                gotoxy(18, row);
                printf("%c", 186);
                gotoxy(93, row);
                printf("%c", 186);
            }
        }

        gotoxy(18, 15);
        printf("%c", 200);
        for (int i = 0; i < 74; i++) printf("%c", 205);
        printf("%c", 188);

        setcolor(11);
        gotoxy(42, 3);
        printf("HOTEL MANAGEMENT SYSTEM");
        setcolor(14);
        gotoxy(27, 5);  printf("1.  New Customer Check-in");
        gotoxy(27, 6);  printf("2.  Customer Check-out");
        gotoxy(27, 7);  printf("3.  Show All Room Status");
        gotoxy(27, 8);  printf("4.  Show Available Rooms");
        gotoxy(27, 9);  printf("5.  Check-in History / All Records");
        gotoxy(27, 10); printf("6.  Delete Checked-out Record");
        gotoxy(27, 11); printf("7.  Exit");

        setcolor(11);
        gotoxy(27, 17);
        printf("Choose an option [1-7]: ");
        setcolor(7);
        setCursorVisible(1);
        choice = inputInt();
        setCursorVisible(0);

        switch (choice)
        {
            case 1:
                checkIn();
                pauseScreen();
                break;
            case 2:
                checkOut();
                pauseScreen();
                break;
            case 3:
                showRooms();
                pauseScreen();
                break;
            case 4:
                showAvailableRooms();
                pauseScreen();
                break;
            case 5:
                showCheckInHistory();
                pauseScreen();
                break;
            case 6:
                deleteCheckedOutRecord();
                pauseScreen();
                break;
            case 7:
                setCursorVisible(1);
                endScreen();
                return 0;
            default:
                setcolor(12);
                printf("\nInvalid choice! Please select a number from 1 to 7.");
                setcolor(7);
                pauseScreen();
        }
    }
}
