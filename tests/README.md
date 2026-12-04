# Invoice Processing Desk - Children's Garment Factory

## Project Overview

The **Invoice Processing Desk** is a C++ console application developed for a children's garment factory as part of the CS212 (Data Structures) course. It manages purchase and sales invoices, tracks payments, organizes suppliers, and generates financial reports.

## Team Members

| Member          | University ID | Responsibility                                          |
| --------------- | ------------- | ------------------------------------------------------- |
| Mostafa Mohamed | 200071986     | Team Leader, Invoice Management, Integration, Main Menu |
| Wadaa Mahmoud   | 200072058     | Stack and Merge Sort                                    |
| Mohamed Adel    | 200077520     | Queue                                                   |
| Dmianah Amgad   | 200072057     | Supplier Linked List                                    |
| Mohra Adel      | 200068618     | Invoice Binary Search Tree                              |
| Hala Mohamed    | 200069184     | Payments, Suppliers, and Reports                        |

## Data Structures and Algorithms

All required data structures are implemented manually without using STL containers:

- **Stack:** Stores invoice snapshots to support Undo operations.
- **Queue:** Manages pending invoices in FIFO order.
- **Linked List:** Stores and manages supplier records.
- **Binary Search Tree (BST):** Stores, searches, and removes invoices using invoice IDs as keys.
- **Merge Sort:** Sorts invoices by remaining balance in descending order.

## Main Features

- Create, search, edit, and delete invoices.
- Support both purchase (`PURCHASE`) and sales (`SALES`) invoices.
- Validate invoice details, dates, amounts, and IDs.
- Undo supported invoice edits, deletions, and payment operations using a Stack.
- Track pending invoices using a Queue.
- Add, search, display, and remove suppliers using a Linked List.
- Sort invoices by remaining balance using Merge Sort.
- Process cash and electronic payments with change calculation and receipts.
- Generate four management and financial reports with two decimal places.

### Invoice ID Format

- Invoice IDs follow the format `INV-001` to `INV-999`.
- Each ID is unique across both PURCHASE and SALES invoices.

## Project Structure
```
GarmentFactorySystem/
├── include/
│   ├── models.h
│   ├── invoice_manager.h
│   ├── stack.h
│   ├── queue.h
│   ├── linkedlist.h
│   ├── bst.h
│   └── sorting.h
├── src/
│   ├── main.cpp
│   ├── invoice_manager.cpp
│   ├── invoice_manager_services.cpp
│   ├── stack.cpp
│   ├── queue.cpp
│   ├── linkedlist.cpp
│   ├── bst.cpp
│   └── sorting.cpp
├── tests/
│   ├── stack_tests.cpp
│   ├── sorting_tests.cpp
│   ├── queue_tests.cpp
│   ├── linkedlist_tests.cpp
│   ├── bst_tests.cpp
│   ├── integration_tests.cpp
│   ├── manager_services_tests.cpp
│   ├── test_utils.h
│   ├── README.md
│   └── TEST_CASES.md
├── docs/
└── README.md
```

## Requirements

- C++11 compatible compiler (such as GCC / MinGW `g++`).

## Build and Run

Compile the application from the project root directory:
```
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o invoice_desk
```

Run on Linux/macOS:
```
./invoice_desk
```

Run on Windows:
```
.\invoice_desk.exe
```

## Testing

The project includes 7 test suites covering all data structures, sorting, integration, and manager services.

### Test Results

| Test Suite         | Test Cases | Checks  |
| ------------------ | ---------- | ------- |
| Stack              | 7          | 28      |
| Merge Sort         | 10         | 14      |
| Queue              | 8          | 27      |
| Linked List        | 11         | 77      |
| Binary Search Tree | 15         | 54      |
| Integration Tests  | 28         | 116     |
| Manager Services   | 27         | 133     |
| **Total**          | **106**    | **449** |

**Result:** 449 passed, 0 failed.



**Last recorded test run:** 4 December 2026.

### Compiler Flags

The test suites were compiled with the following flags:
```
-std=c++11 -Wall -Wextra -pedantic -Werror -Iinclude
```

### Manual UI Testing

Manual console verification is tracked in `tests/TEST_CASES.md`. The following UI cases are pending final manual check:

- UI-06
- UI-07
- UI-09

## Course Information

- **Course:** CS212 - Data Structures
- **Project:** Project #66
- **Faculty:** Faculty of Information Technology
- **University:** Misr University for Science and Technology (MUST)
- **Practical Section / CRN:** 7205

## Submission

This project is submitted for the CS212 Data Structures course requirements, including source code, documentation, GitHub repository, and live demonstration.