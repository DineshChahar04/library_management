# library_management
# Library Fine & Book Return Management System

## Project Overview
The **Library Fine & Book Return Management System** is a console-based application developed in the C programming language. It helps manage library book records, student details, book issuing, book returns, and fine payments.

The system automatically calculates fines based on the number of days a book is returned late.

## Technologies Used
- **Programming Language:** C
- **Compiler:** GCC
- **IDE:** Visual Studio Code
- **Data Structure:** Singly Linked List
- **Searching:** Linear Search
- **Sorting:** Bubble Sort
- **Date and Time:** C `time.h` library

## Features

1. **Issue a Book** – Add a new book issue record with student details and issue date.
2. **Display All Records** – Display all book and student records.
3. **Search by Book ID** – Find a book record using its unique Book ID.
4. **Search by Student ID** – Find book records associated with a Student ID.
5. **Return a Book** – Return an issued book and automatically calculate the fine.
6. **Pay Fine** – Record the payment of the pending fine.
7. **Sort Records by Fine** – Arrange records in descending order of fine.
8. **Library Statistics** – Display total records, issued books, returned books, total fine, collected fine, and pending fine.

## Fine Calculation System

- Book return period: **7 days**
- Fine per late day: **₹5**
- Fine is calculated automatically when a book is returned.

**Formula:**

`Fine = Number of Late Days × ₹5`

**Example:**

If a student returns a book 3 days after the due date:

`Fine = 3 × 5 = ₹15`

If the book is returned within the allowed 7 days, no fine is charged.

## Data Structures and Algorithms

| Concept | Application |
|---|---|
| Singly Linked List | Store and manage book records |
| Linear Search | Search records by Book ID and Student ID |
| Bubble Sort | Sort records by fine |
| Dynamic Memory Allocation | Create records using `malloc()` |
| Date and Time | Calculate issue date, due date, and return date |

## How to Run the Project

### Step 1: Open the Project
Open the project folder in Visual Studio Code.

### Step 2: Open Terminal
Open the VS Code terminal.

### Step 3: Compile the Program

```bash
gcc library_management.c -o library.exe
```

### Step 4: Run the Program

```bash
./library.exe
```

For Windows PowerShell, use:

```powershell
.\library.exe
```

## Project Limitations
- Records are stored temporarily in memory.
- All records are lost when the program exits.
- Only one fine rate and one return period are configured.
- Fine payment currently supports full payment only.

## Future Improvements
- Permanent data storage using file handling.
- Partial fine payment facility.
- Admin login system.
- Book availability management.
- Student-wise fine reports.

## Conclusion

The Library Fine & Book Return Management System demonstrates the practical use of linked lists, searching, sorting, dynamic memory allocation, and date-time functions in C. It provides a simple way to manage book issuing, returning, and automatic fine calculation.

---

**Project Name:** Library Fine & Book Return Management System  
**Language:** C  
**Project Type:** Data Structures and Algorithms (DSA)
