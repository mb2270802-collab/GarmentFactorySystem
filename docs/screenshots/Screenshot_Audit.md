# Screenshot Audit: CS212 Project #66 (Invoice Processing Desk)

Audit date: 2026-12-07.
Repository: `mb2270802-collab/GarmentFactorySystem`.
Screenshots taken from commit: `03fb95580f50edcad7bd22100a9d6e11e6d832c8`.

Commits after `03fb955` changed only documentation (the README, the report, the test-case tables and the UI
input files in `tests/ui/`). The program code (`src/`, `include/`), the code shown in `code/` and the test
programs (`tests/*.cpp`) are the same, so the screenshots still match the final project (checked again on
8 Dec 2026).

## 0. What is in this folder

| Folder | Contents | Count |
|--------|----------|-------|
| `app/` | Cropped screenshots of the program and of the build and test run | 21 |
| `code/` | Cropped screenshots of selected code, shown in a read-only code editor (Vim) | 7 |

Only the cropped images are stored here. The full, uncropped captures are kept outside the repository, in the
screenshot package (`GarmentFactorySystem_Final_Screenshots.zip`).

## 1. How the screenshots were checked

| Check | Result |
|-------|--------|
| Real captures of the program | Every app screenshot was compared with a run of the program built from `03fb955` with the same inputs. The text on every screen matches that run line by line. |
| Code screenshots | Every code screenshot was compared with the file at `03fb955`. The text and the line numbers match exactly. Nothing important is cut off. |
| Crops | Each crop is an exact pixel copy of part of its original capture (no scaling, no recompression). All visible text of the original is inside the crop. The app crops have a 10 px strip of the console background colour (RGB 12,12,12) on the left side only, added as a margin. |
| Build and tests (`13_Build_and_Tests.png`) | The numbers match a new run of all 7 test programs at `03fb955`: 30 + 27 + 41 + 56 + 13 + 100 + 101 = 368 checks, 0 failed. |
| Duplicates | No two images have the same SHA-256 hash or the same pixels. Images that overlap are listed in section 5. |
| Readability | All images were opened and read. The text is clear, and no other window covers the program. |

The app screenshots were taken on Windows 11 in a console window. The code screenshots were taken in Vim 9.2, opened
read-only on a clean `git archive` export of `03fb955`.

## 2. Application and test screenshots (`app/`)

| File | What it shows |
|------|---------------|
| `02_Add_Invoice.png` | Adds INV-101 (PURCHASE, SUP-01, total 15000, paid 5000): `[OK] Invoice INV-101 added (pending, remaining 10000.00 EGP).` |
| `03_Search_Invoice.png` | Finds INV-101 by ID and shows every field. |
| `04_Edit_Invoice.png` | Corrects INV-102 (Total 8000 → 9500). Shows the change, asks for confirmation, then `corrected (remaining 7500.00 EGP)`. |
| `05_Undo.png` | `Undo: invoice INV-102 restored (remaining 6000.00 EGP)`. A search right after shows Total 8000.00 again. |
| `06_Supplier_Management.png` | Adds SUP-01 and SUP-02, then displays all suppliers. |
| `07_Pending_Invoices.png` | Pending invoices, oldest first (`Next to process: INV-101`). |
| `08_Payment_Processing_Receipt.png` | INV-101 is paid 10000 in CASH and becomes fully paid. The receipt shows status `PAID (removed from queue)`. |
| `09a_Reports_Summary.png` | Report 1: counts for every structure, totals, receivables and payables. |
| `09b_Reports_Sorted_and_Traversals.png` | Report 2 (BST inorder, sorted by ID) and Report 3 (preorder and postorder). See note 1. |
| `09c_Reports_Outstanding_Balances.png` | Report 4: invoices ranked by remaining balance (Merge Sort). |
| `10_Delete_Invoice.png` | Deleting unpaid INV-103 is refused (`not fully paid, so it cannot be deleted`) without a confirmation prompt. Paid INV-101 is confirmed with `y` and deleted. |
| `11_Undo_Delete.png` | `Undo: invoice INV-101 restored (remaining 0.00 EGP)`. A search finds it again. See note 2. |
| `12_Input_Validation.png` | Rejects menu choice `abc`, type `X`, amount `12abc`, date `2026-02-29`, and paid 4000 > total 3000. After each error the program asks again or returns to the menu. |
| `13_Build_and_Tests.png` | Strict C++11 build OK, then all 7 test programs: 368 checks, 0 failed. Commit `03fb955` is shown. |
| `14_Empty_State.png` | Empty system: `No pending invoices.`, and Report 1 shows `No invoices / Queue is empty / No suppliers / Nothing to undo`. |
| `15_Duplicate_and_Missing_ID.png` | `[FAILED] Invoice ID INV-101 already exists.` and `Invoice INV-999 not found.` See note 3. |
| `16_Supplier_Search_and_Display.png` | Searches SUP-02 (found) and SUP-99 (`not found`), then displays SUP-01, SUP-02 and SUP-03. |
| `17_Supplier_Remove.png` | Removing SUP-01 is refused (`a purchase invoice uses this supplier`). SUP-03 is removed, and the list shows SUP-01 and SUP-02. |
| `18_Electronic_Partial_Payment.png` | INV-101 is paid 4000 ELECTRONIC and becomes partially paid. The receipt shows balance 10000 → 6000 and status `PARTIALLY PAID (moved to rear of queue)`. |
| `19_Undo_Payment.png` | `Undo: invoice INV-101 restored (remaining 10000.00 EGP)`. The pending view shows INV-102, INV-103, INV-101 (INV-101 at the rear). |
| `20_Exit.png` | The main menu with options 1–9 and 0 Exit, then `Choice: 0` and the program's exit message `Goodbye!`. |

## 3. Code screenshots (`code/`)

| File | Code at `03fb955` | Why it was chosen |
|------|-------------------|-------------------|
| `C01_Stack_push_pop.png` | `src/stack.cpp` lines 13–35: `push`, `pop` | Linked-node Stack (LIFO) that stores full invoice copies for Undo. |
| `C02_Queue_enqueue_dequeue.png` | `src/queue.cpp` lines 13–43: `enqueue`, `dequeue` | FIFO Queue with head and tail, including the empty-queue case. |
| `C03_LinkedList_remove.png` | `src/linkedlist.cpp` lines 72–111: `SupplierList::remove` | Removing the head, a middle node or the tail. |
| `C04a_BST_remove_part1.png` | `src/bst.cpp` lines 57–87 | `InvoiceBST::remove`, part 1: find the node, then the two-children case (in-order successor). |
| `C04b_BST_remove_part2.png` | `src/bst.cpp` lines 84–106 | Part 2: the zero/one-child case and relinking the parent or root. |
| `C05_MergeSort.png` | `src/sorting.cpp` lines 3–39: `merge`, `mergeSort` | Merge Sort written by hand (R6). |
| `C06_Undo_restore.png` | `src/invoice_manager.cpp` lines 150–185: `undoLastCorrection` | Undo: Stack pop, BST restore, then the Queue position restore (R9). |

## 4. Requirement checklist

**Evidence:** **App** = file in `app/`; **Code** = file in `code/`; **Test** = automated test case ID in
`tests/TEST_CASES.md`.

| # | Requirement | Evidence |
|---|-------------|----------|
| 1 | Startup, main menu and safe Exit (R7) | App 20 |
| 2 | Add a new invoice | App 02 |
| 3 | Display invoices | App 07, 09b |
| 4 | Search an existing invoice | App 03 (also 05, 11) |
| 5 | Search a nonexistent invoice | App 15; Test BS-01, IM-17 |
| 6 | Edit an invoice | App 04 |
| 7 | Delete an invoice | App 10 |
| 8 | Unpaid invoices cannot be deleted | App 10; Test IM-13 |
| 9 | Undo after edit, delete and payment | App 05 (edit), 11 (delete), 19 (payment) |
| 10 | Duplicate invoice ID rejected | App 15; Test BS-02 |
| 11 | Invalid input handling | App 12; Test IM-03, IM-05, IM-07 |
| 12 | Empty-state messages | App 14; Test IM-17, IM-18, IM-34 |
| 13 | Count and size information | App 09a |
| 14 | Stack (R2) | App 04→05, 10→11, 18→19, 14 (empty); Code C01; Test ST-01…ST-08 |
| 15 | Queue (R3) | App 02, 07, 08, 18, 19, 14 (empty); Code C02; Test QU-01…QU-08 |
| 16 | Linked List insert, delete, search, display (R4) | App 06, 16, 17; Code C03; Test LL-02…LL-10 |
| 17 | Duplicate supplier ID | Test LL-03, IM-32 (no screenshot) |
| 18 | BST insert, search, delete, traversals (R5) | App 02, 03, 10, 09b; Code C04a, C04b; Test BS-03…BS-06, BS-10, BS-15 |
| 19 | Sorting algorithm and its output (R6) | App 09c; Code C05; Test SO-01…SO-10, IM-35 |
| 20 | Integration of the structures (R9) | App 02 → 03 → 07 → 08 → 09a–09c, and 18 → 19; Code C06 |
| 21 | Supplier management, removal blocked while in use | App 06, 16, 17 |
| 22 | Payment by CASH, and by ELECTRONIC with a partial payment | App 08, 18 |
| 23 | Electronic overpayment rejected; cash overpayment returns change | Test IM-21, IM-46, IM-39, IM-45 (no screenshot) |
| 24 | Payment receipt | App 08, 18 |
| 25 | Reports and outstanding balances | App 09a, 09b, 09c, 14 |
| 26 | Strict C++11 build without errors, and all automated tests | App 13: 368 checks, 0 failed |

## 5. Overlapping images kept on purpose

The console keeps earlier output, so the top of some images repeats the end of the previous step. These pairs overlap,
but each image shows its own main result, so both are kept:

- `09b` and `09c`: the Report 3 tables appear in both. `09b` is the evidence for Reports 2 and 3; `09c` is the only
  image of Report 4 (Merge Sort).
- `02` and `06`: the supplier list at the top of `02` is the end of `06`. `02` is the evidence for adding an invoice.
- `07` and `08`: the pending table at the top of `08` is the end of `07`. `08` is the evidence for the payment and receipt.
- `C04a` and `C04b`: lines 84–87 of `src/bst.cpp` appear in both, so that `InvoiceBST::remove` can be read as one
  function across the two images.

The screenshot `01_Main_Menu.png` from the package is **not** included. Its content is the same as the top of
`20_Exit.png` (identical pixels), and `20_Exit.png` also shows `Choice: 0` and `Goodbye!`.

## 6. Notes

1. **The preorder in `09b` starts with INV-103, and that is correct.** Edit, Undo and Payment update an invoice by
   removing it from the BST and inserting it again (`src/invoice_manager.cpp` lines 118–119 and 159–160,
   `src/invoice_manager_services.cpp` lines 81–82). After the payment on INV-101 (the old root), INV-103 becomes the
   root. A run with the same inputs gives the same output, and the inorder report stays sorted by ID.
2. **About `11`.** The search that printed `Invoice INV-101 not found.` between the delete and the Undo scrolled off
   this screen. A run with the same inputs confirms it was printed.
3. **About `15`.** The successful add of INV-101 just before this screen scrolled off. The `already exists` message
   shows that it was stored.

## 7. Scripted UI tests

`tests/TEST_CASES.md` lists UI-01 to UI-11 as console UI tests. They were run locally on 7 Dec 2026 on commit
`443346331ada48a80065ad011b15753767d671ec`, with the input given by a script (redirected input), and **all 11 passed**
their expected-output assertions. Their results are recorded in `tests/TEST_CASES.md`. They are not part of the 368
automated checks in `13_Build_and_Tests.png`.

Some screenshots show the same kind of behaviour as these UI tests. The evidence for each PASS is the scripted run
recorded in `tests/TEST_CASES.md`, not the screenshot:

| Screenshot | Related UI test | Status in `tests/TEST_CASES.md` |
|------------|-----------------|---------------------------------|
| `12_Input_Validation.png` | UI-01 (menu input `abc`), UI-05 (amount `12abc`, then a valid number) | PASS |
| `10_Delete_Invoice.png` | UI-11 (deleting an unpaid invoice is refused without a confirmation prompt) | PASS |
| `20_Exit.png`, `09a_Reports_Summary.png` | UI-08 (main menu with 9 options + Exit; Reports submenu with 4 reports) | PASS |

`14_Empty_State.png` is not related to any UI test. Its test evidence is the automated cases IM-17, IM-18 and IM-34.

## 8. Still to do

- Put the screenshots and their captions in the final report.
