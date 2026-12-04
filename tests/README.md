# Invoice Processing Desk — Children's Garment Factory

## Project Overview

The **Invoice Processing Desk** is a C++ console-based application developed for a children's garment factory. It manages purchase and sales invoices, tracks payments, organizes suppliers, and generates financial reports.

The project demonstrates the practical implementation of fundamental data structures and algorithms covered in the CS212 Data Structures course.

## Team Members

| Member | University ID | Responsibility |
|---|---|---|
| Mostafa Mohamed | 200071986 | Team Leader, Invoice Management, Integration, Main Menu |
| Wadaa Mahmoud | 200072058 | Stack and Merge Sort |
| Mohamed Adel | 200077520 | Queue |
| Dmianah Amgad | 200072057 | Supplier Linked List |
| Mohra Adel | 200068618 | Invoice Binary Search Tree |
| Hala Mohamed | 200069184 | Payments, Suppliers, and Reports |

## Data Structures and Algorithms

The project implements the required data structures manually:

- **Stack:** Stores invoice history and supports Undo operations.
- **Queue:** Manages pending invoice processing.
- **Linked List:** Stores and manages supplier records.
- **Binary Search Tree (BST):** Organizes invoices using invoice IDs as keys.
- **Merge Sort:** Sorts invoices by remaining balance.

The project uses manual implementations of the required data structures and does not use STL containers.

## Main Features

- Create, view, edit, and delete invoices.
- Support both purchase and sales invoices.
- Validate invoice information and invoice IDs.
- Maintain unique invoice IDs across purchase and sales invoices.
- Undo supported invoice operations using a Stack.
- Track pending invoices using a Queue.
- Manage supplier records using a Linked List.
- Search for invoices using a Binary Search Tree.
- Sort invoices by remaining balance using Merge Sort.
- Record payments and track invoice balances.
- Generate financial and management reports.
- Display monetary values with exactly two decimal places.

### Invoice ID Format

Invoice IDs follow this format:

`INV-001` to `INV-999`

Each invoice ID must be unique across both PURCHASE and SALES invoices.

## Project Structure

```text
GarmentFactorySystem/
│
├── include/
│   ├── models.h
│   ├── invoice_manager.h
│   ├── stack.h
│   ├── queue.h
│   ├── linkedlist.h
│   ├── bst.h
│   └── sorting.h
│
├── src/
│   ├── main.cpp
│   ├── invoice_manager.cpp
│   ├── invoice_manager_services.cpp
│   ├── stack.cpp
│   ├── queue.cpp
│   ├── linkedlist.cpp
│   ├── bst.cpp
│   └── sorting.cpp
│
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
│
├── docs/
│
└── README.md
```

## Requirements

- C++11 compatible compiler.
- GCC or another compiler supporting the C++11 standard.

## Build and Run

Compile the application from the project root directory:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o invoice_desk
```

Run on Linux/macOS:

```bash
./invoice_desk
```

Run on Windows:

```powershell
.\invoice_desk.exe
```

## Testing

The project includes seven automated test suites covering the implemented data structures, algorithms, integration, and manager services.

### Latest Test Results

**Last verified run: 4 December 2026**

| Test Suite | Test Cases | CHECKs |
|---|---:|---:|
| Stack | 7 | 28 |
| Merge Sort | 10 | 14 |
| Queue | 8 | 27 |
| Linked List | 11 | 77 |
| Binary Search Tree | 15 | 54 |
| Integration Tests | 28 | 116 |
| Manager Services | 27 | 133 |
| **Total** | **106** | **449** |

**Result: 449 passed, 0 failed.**

The test suites were compiled using strict compiler options:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Werror -Iinclude
```

### Manual Testing

Manual console verification is tracked separately in `tests/TEST_CASES.md`.

The following UI test cases remain pending final manual verification:

- UI-06
- UI-07
- UI-09

Automated test results and manual UI verification are reported separately.

For detailed test descriptions and results, see:

- `tests/README.md`
- `tests/TEST_CASES.md`

## Course Information

- **Course:** CS212 — Data Structures
- **Project:** Project #66
- **Faculty:** Faculty of Information Technology
- **University:** MUST
- **Practical Section / CRN:** 7205

## Submission

This project is submitted as part of the CS212 Data Structures course requirements.

The final submission includes the source code, project documentation, GitHub repository link, and live project demonstration.