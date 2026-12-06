
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FINE_PER_DAY 5
#define ISSUE_DAYS 7

struct Record {
    int bookID;
    int studentID;
    char studentName[50];
    char bookName[50];
    int status;
    int fine;
    int finePaid;
    time_t issueDate;
    time_t returnDate;
};

struct Node {
    struct Record data;
    struct Node *next;
};

struct Node *head = NULL;

int readInt() {
    char input[100];
    int value;

    while (1) {
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &value) == 1)
            return value;

        printf("Enter a valid number: ");
    }
}

void readText(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

time_t getDateOnly(time_t date) {
    struct tm *t = localtime(&date);

    t->tm_hour = 0;
    t->tm_min = 0;
    t->tm_sec = 0;

    return mktime(t);
}

time_t getDueDate(time_t issueDate) {
    struct tm *t = localtime(&issueDate);

    t->tm_mday += ISSUE_DAYS;

    return mktime(t);
}

int calculateLateDays(time_t dueDate, time_t returnDate) {
    time_t due = getDateOnly(dueDate);
    time_t returned = getDateOnly(returnDate);

    double days = difftime(returned, due) / 86400.0;

    if (days > 0)
        return (int)(days + 0.5);

    return 0;
}

void displayDate(time_t date) {
    struct tm *t = localtime(&date);

    printf("%02d-%02d-%04d",
           t->tm_mday,
           t->tm_mon + 1,
           t->tm_year + 1900);
}

void issueBook() {
    struct Node *newNode;
    struct Node *temp = head;

    int id;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Book ID: ");
    id = readInt();

    while (temp != NULL) {
        if (temp->data.bookID == id) {
            printf("Book ID already exists!\n");
            free(newNode);
            return;
        }

        temp = temp->next;
    }

    newNode->data.bookID = id;

    printf("Enter Student ID: ");
    newNode->data.studentID = readInt();

    printf("Enter Student Name: ");
    readText(newNode->data.studentName, 50);

    printf("Enter Book Name: ");
    readText(newNode->data.bookName, 50);

    newNode->data.status = 1;
    newNode->data.fine = 0;
    newNode->data.finePaid = 0;
    newNode->data.issueDate = time(NULL);
    newNode->data.returnDate = 0;

    newNode->next = head;
    head = newNode;

    printf("\nBook issued successfully!\n");

    printf("Issue Date: ");
    displayDate(newNode->data.issueDate);

    printf("\nDue Date: ");
    displayDate(getDueDate(newNode->data.issueDate));

    printf("\n");
}

void displayRecords() {
    struct Node *temp = head;

    if (temp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (temp != NULL) {
        printf("\n--------------------------\n");
        printf("Book ID: %d\n", temp->data.bookID);
        printf("Student ID: %d\n", temp->data.studentID);
        printf("Student Name: %s\n", temp->data.studentName);
        printf("Book Name: %s\n", temp->data.bookName);

        printf("Issue Date: ");
        displayDate(temp->data.issueDate);

        printf("\nDue Date: ");
        displayDate(getDueDate(temp->data.issueDate));

        printf("\nStatus: %s\n",
               temp->data.status ? "Issued" : "Returned");

        if (temp->data.status == 0) {
            printf("Return Date: ");
            displayDate(temp->data.returnDate);
            printf("\n");
        }

        printf("Total Fine: Rs. %d\n", temp->data.fine);
        printf("Fine Paid: Rs. %d\n", temp->data.finePaid);
        printf("Pending Fine: Rs. %d\n",
               temp->data.fine - temp->data.finePaid);

        temp = temp->next;
    }
}

struct Node *searchBook(int id) {
    struct Node *temp = head;

    while (temp != NULL) {
        if (temp->data.bookID == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void searchByBookID() {
    int id;

    printf("Enter Book ID: ");
    id = readInt();

    struct Node *temp = searchBook(id);

    if (temp == NULL) {
        printf("Book record not found!\n");
        return;
    }

    printf("Book Name: %s\n", temp->data.bookName);
    printf("Student Name: %s\n", temp->data.studentName);
    printf("Student ID: %d\n", temp->data.studentID);
    printf("Fine: Rs. %d\n", temp->data.fine);
}

void searchByStudentID() {
    int id, found = 0;

    struct Node *temp = head;

    printf("Enter Student ID: ");
    id = readInt();

    while (temp != NULL) {
        if (temp->data.studentID == id) {
            printf("\nBook ID: %d\n", temp->data.bookID);
            printf("Book Name: %s\n", temp->data.bookName);
            printf("Fine: Rs. %d\n", temp->data.fine);
            found = 1;
        }

        temp = temp->next;
    }

    if (!found)
        printf("Student record not found!\n");
}

void returnBook() {
    int id;

    printf("Enter Book ID: ");
    id = readInt();

    struct Node *temp = searchBook(id);

    if (temp == NULL) {
        printf("Book record not found!\n");
        return;
    }

    if (temp->data.status == 0) {
        printf("Book is already returned!\n");
        return;
    }

    temp->data.returnDate = time(NULL);

    time_t dueDate = getDueDate(temp->data.issueDate);

    int lateDays = calculateLateDays(
        dueDate,
        temp->data.returnDate
    );

    temp->data.fine = lateDays * FINE_PER_DAY;
    temp->data.status = 0;

    printf("\nBook returned successfully!\n");
    printf("Return Date: ");
    displayDate(temp->data.returnDate);

    printf("\nLate Days: %d\n", lateDays);
    printf("Total Fine: Rs. %d\n", temp->data.fine);
}

void payFine() {
    int id;

    printf("Enter Book ID: ");
    id = readInt();

    struct Node *temp = searchBook(id);

    if (temp == NULL) {
        printf("Book record not found!\n");
        return;
    }

    if (temp->data.status == 1) {
        printf("Return the book before paying fine!\n");
        return;
    }

    int pending = temp->data.fine - temp->data.finePaid;

    if (pending == 0) {
        printf("No pending fine!\n");
        return;
    }

    printf("Pending Fine: Rs. %d\n", pending);

    temp->data.finePaid = temp->data.fine;

    printf("Fine paid successfully!\n");
}

void sortByFine() {
    struct Node *i, *j;
    struct Record temp;

    if (head == NULL) {
        printf("No records found!\n");
        return;
    }

    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data.fine < j->data.fine) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    printf("Records sorted by fine successfully!\n");
}

void libraryStatistics() {
    struct Node *temp = head;

    int total = 0, issued = 0, returned = 0;
    int totalFine = 0, collected = 0;

    while (temp != NULL) {
        total++;

        if (temp->data.status == 1)
            issued++;
        else
            returned++;

        totalFine += temp->data.fine;
        collected += temp->data.finePaid;

        temp = temp->next;
    }

    printf("\nTotal Records: %d\n", total);
    printf("Books Issued: %d\n", issued);
    printf("Books Returned: %d\n", returned);
    printf("Total Fine: Rs. %d\n", totalFine);
    printf("Fine Collected: Rs. %d\n", collected);
    printf("Pending Fine: Rs. %d\n", totalFine - collected);
}

void freeMemory() {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Issue a Book\n");
        printf("2. Display All Records\n");
        printf("3. Search by Book ID\n");
        printf("4. Search by Student ID\n");
        printf("5. Return a Book\n");
        printf("6. Pay Fine\n");
        printf("7. Sort Records by Fine\n");
        printf("8. Library Statistics\n");
        printf("9. Exit\n");

        printf("Enter Choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                issueBook();
                break;

            case 2:
                displayRecords();
                break;

            case 3:
                searchByBookID();
                break;

            case 4:
                searchByStudentID();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                payFine();
                break;

            case 7:
                sortByFine();
                break;

            case 8:
                libraryStatistics();
                break;

            case 9:
                freeMemory();
                printf("Thank you!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
