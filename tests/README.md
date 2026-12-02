# Tests

Each test file has **one owner**. The skeleton already exists: every required case is listed as a `TODO` with an
ID (e.g. `ST-01`) and its expected result. The same IDs are in [`TEST_CASES.md`](TEST_CASES.md), the official
testing table (input, expected, actual, outcome). Replace each TODO with real checks using
`CHECK(condition, "name")` from `test_utils.h`, then record the actual result and outcome in **your own table**
in `TEST_CASES.md`.

| File | Owner | Module | Case IDs | Must cover |
|---|---|---|---|---|
| `stack_tests.cpp` | Wadaa Mahmoud | Stack | ST-01 … ST-07 | empty pop/peek, one element, LIFO order, full independent copy, reuse after becoming empty, 999-item LIFO stress |
| `sorting_tests.cpp` | Wadaa Mahmoud | Merge Sort | SO-01 … SO-10 | n = 0 / 1, descending order, already sorted, reversed, stability on ties, odd / even sizes, full records move together, 12-item and 999-item stability |
| `queue_tests.cpp` | Mohamed Adel | Queue | QU-01 … QU-07 | empty dequeue/front, one element, FIFO order, refill after empty, rotation, wrap/grow (array version) |
| `linkedlist_tests.cpp` | Dmianah Amgad | SupplierList | LL-01 … LL-08 | empty list, size/isEmpty, duplicate ID, missing ID, remove head / middle / tail / only element |
| `bst_tests.cpp` | Mohra Adel | InvoiceBST | BS-01 … BS-11 | missing / duplicate ID, root-only tree, remove leaf / one child / two children / root, toArray, inorder / preorder / postorder, sequential-ID chain |
| `integration_tests.cpp` | Mostafa Mohamed | InvoiceManager Part A | IM-01…17, IM-28, IM-36…38 (21) | add validation and ID format, find, edit and paidAmount correction, delete, Undo, queue sync after these |
| `manager_services_tests.cpp` | Hala Mohamed | InvoiceManager Part B | IM-18…27, IM-29…35, IM-39…41 (20) | cash and electronic payments, receipts, atomic rollback, supplier operations vs Undo history, pending view, the four reports |
| `TEST_CASES.md` → UI | Mostafa Mohamed | main.cpp | UI-01 … UI-09 | manual console tests |

Every IM case is in exactly one file. See `TEST_CASES.md` → "Ownership of the IM cases" for the cases that need
**both** manager parts before they can pass.

Example check:

```cpp
Stack s;
Invoice x;
CHECK(s.pop(x) == false, "ST-01 pop on empty stack returns false");
```

## Compile and run (from the project root folder)

Each test file compiles on its own. The two manager test files link **both** manager parts, because
`InvoiceManager` is one class defined across two `.cpp` files.

```bash
g++ -std=c++11 -Wall -Wextra tests/stack_tests.cpp      src/stack.cpp      -o stack_tests      && ./stack_tests
g++ -std=c++11 -Wall -Wextra tests/sorting_tests.cpp    src/sorting.cpp    -o sorting_tests    && ./sorting_tests
g++ -std=c++11 -Wall -Wextra tests/queue_tests.cpp      src/queue.cpp      -o queue_tests      && ./queue_tests
g++ -std=c++11 -Wall -Wextra tests/linkedlist_tests.cpp src/linkedlist.cpp -o linkedlist_tests && ./linkedlist_tests
g++ -std=c++11 -Wall -Wextra tests/bst_tests.cpp        src/bst.cpp        -o bst_tests        && ./bst_tests

MANAGER="src/invoice_manager.cpp src/invoice_manager_services.cpp src/sorting.cpp src/stack.cpp src/queue.cpp src/linkedlist.cpp src/bst.cpp"
g++ -std=c++11 -Wall -Wextra tests/integration_tests.cpp      $MANAGER -o integration_tests      && ./integration_tests
g++ -std=c++11 -Wall -Wextra tests/manager_services_tests.cpp $MANAGER -o manager_services_tests && ./manager_services_tests
```

On Windows (cmd), write the file list out instead of using `$MANAGER`, and run `stack_tests.exe` instead of
`./stack_tests`. A test program returns exit code 0 only if every CHECK passed. A skeleton prints
`0 passed, 0 failed.`: that means **not tested yet**, not "passing".
