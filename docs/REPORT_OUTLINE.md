# Project Report Outline

Final file: `docs/project_report.pdf` (PDF or DOCX), inside the shared repository.
The official guide (section 09) requires **these ten sections, in this order**, each describing our
actual implementation.

1. **Cover Page:** university and college name; course code and title (CS212 – Data Structures);
   project title (#66 Invoice Processing Desk – Children's Garment Factory); registered practical
   section number; full names and university IDs of all six members.
2. **Problem Definition:** the real-world problem (tracking purchase/sales invoices, balances and
   payments in a garment factory); intended users (factory accounting clerk); scope: what is included
   (invoices, suppliers, payments, undo, reports) and what is excluded (inventory, production orders,
   GUI, saving to files).
3. **Project Objectives:** main objectives, expected functions and outcomes.
4. **Data Structures Used:** Stack, Queue, Linked List and BST: the actual role of each and why it
   suits that role (rubric: 10 of 30 marks — include alternatives considered and why they were rejected).
5. **System Features:** main menu, operations, principal functions, the end-to-end workflow, and the
   two demo examples in the README (add and search; pay in cash and undo).
6. **Implementation Explanation:** important C++ functions and key decisions (atomic payment,
   R-QUEUE sync, undo integrity, BST delete with two children, Merge Sort), with captioned code
   screenshots.
7. **Testing:** normal, invalid, empty and boundary cases, from `tests/TEST_CASES.md`
   (input, expected, actual, outcome), with screenshots.
8. **Complexity Analysis:** Big-O of the data-structure operations **and** of Merge Sort, related to
   the actual code (including the fact that a normal BST can become a chain and take O(n) time).
9. **Team Contributions:** each member's name, university ID, practical section, assigned
   responsibilities and actual contributions (with links to their pull requests as evidence).
10. **Conclusion:** objectives achieved, main outcomes, current limitations (README → Limitations),
    realistic improvements (AVL tree, saving to files, payment history).

Also required somewhere in the report (official sections 05 and 13): the separate searching/sorting
algorithm and why we chose it, and annotated execution screenshots. Follow the instructor's current
directions for acknowledgements; do not include an acknowledgement section the instructor has
explicitly instructed the team to omit.
