# Git Workflow

Golden rules:
- **Nobody commits directly to `main`.** `main` always compiles and runs.
- Every member works **only on their own branch** and opens a **Pull Request (PR)** to `main`.
- **Mostafa Mohamed reviews and merges every PR.** For Mostafa's own PRs, one other member reviews first
  (recommended), then Mostafa merges.
- The only direct commit to `main` is Mostafa's first one (Step 0), which creates `main`.

## Branches and file ownership (final)

| # | Member | Branch | Files this member changes (nobody else does) |
|---|---|---|---|
| 1 | Mostafa Mohamed (Leader) | `feature/leader-invoices` | `src/invoice_manager.cpp` (Part A), `tests/integration_tests.cpp`, `src/main.cpp`, `include/models.h`, the **public** sections of every header, `README.md`, `docs/`, `.gitignore`, `.github/` |
| 2 | Wadaa Mahmoud | `feature/stack-sorting` | `src/stack.cpp`, the **private** section of `include/stack.h`, `tests/stack_tests.cpp`, `src/sorting.cpp`, `tests/sorting_tests.cpp` |
| 3 | Mohamed Adel | `feature/queue` | `src/queue.cpp`, the **private** section of `include/queue.h`, `tests/queue_tests.cpp` |
| 4 | Dmianah Amgad | `feature/linkedlist` | `src/linkedlist.cpp`, the **private** section of `include/linkedlist.h`, `tests/linkedlist_tests.cpp` |
| 5 | Mohra Adel | `feature/bst` | `src/bst.cpp`, the **private** section of `include/bst.h`, `tests/bst_tests.cpp` |
| 6 | Hala Mohamed | `feature/manager-services` | `src/invoice_manager_services.cpp` (Part B), `tests/manager_services_tests.cpp` |

- **Private section** of your own header (helpers, node struct, member variables): you may change it. Mention it in the PR.
- **Public sections, `models.h`, and `include/invoice_manager.h`**: need team agreement; only Mostafa changes them, in a separate PR.
  (Hala owns no header: a new Part B helper is declared by Mostafa on request.)
- `tests/TEST_CASES.md` is shared: each member edits **only the table of their own module**.
- Because every other file has exactly one owner, two members never edit the same lines.

## Step 0: Leader, one time only

```bash
# create an EMPTY repo on GitHub named GarmentFactorySystem (no README), then:
cd GarmentFactorySystem
git init
git add .
git commit -m "Project skeleton: headers, stubs, main menu, tests, docs"
git branch -M main
git remote add origin https://github.com/<leader-username>/GarmentFactorySystem.git
git push -u origin main
```

Then on GitHub:

1. **Settings → Collaborators** → invite the 5 members (each must accept the invite).
2. **Settings → Branches → Add rule** for `main` → enable *Require a pull request before merging*. On a private repo with a free account GitHub may not enforce this; then "no direct commits to main" stays a team rule.
   **Visibility (approved):** keep the repository **private during development**. Before submission, check
   it for secrets and sensitive data, then make it **public**: the official guide requires the instructor to
   open it **without requesting access**. It must stay public until marking is over (see `docs/SUBMISSION.md`).
3. Send the team the message "ابدأوا" with the repo link.

## Step 1: every member, one time

```bash
git clone https://github.com/<leader-username>/GarmentFactorySystem.git
cd GarmentFactorySystem
git checkout -b feature/stack-sorting  # use YOUR branch name from the table
```

## Step 2: daily work

```bash
# work, compile, test... then save your progress:
git status                             # check you only changed YOUR files
git add include/stack.h src/stack.cpp tests/stack_tests.cpp
git commit -m "Stack: implement push and pop with empty-stack check"
git push -u origin feature/stack-sorting   # -u only the first time
```

Commit message format: `<Module>: <what you did>`. Small and frequent commits are better than one large commit.

## Step 3: before opening a Pull Request

Get the latest `main` into your branch first, so conflicts appear on your side and not during the merge:

```bash
git checkout main
git pull origin main
git checkout feature/stack-sorting
git merge main                          # fix conflicts if any, then:
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o invoice_desk   # whole project must compile
git push
```

## Step 4: open the Pull Request

On GitHub: **Pull requests → New → base: `main` ← compare: `feature/<your-branch>`**.
Fill in the PR template (it appears automatically) and paste your test output.

## Step 5: review and merge (Mostafa)

1. Read the code. If something is unclear, ask the author to explain it. No unexplained code is merged.
2. Pull the branch and check that it compiles and that its tests pass:
   `git fetch origin && git checkout feature/<their-branch>`
3. Check that no public signature changed and that no STL container or library sort was used:
   `grep -rnE "std::(vector|list|map|set|stack|queue|deque|sort|stable_sort)|#include <(vector|list|map|set|stack|queue|deque|algorithm)>" include src tests`
4. Merge with **"Create a merge commit"** and **keep the branch**: every member keeps using the same
   branch name for the whole project, so do not squash and do not delete it.
5. Run the whole program once on `main` after the merge.
6. Tell the team "merged", so everyone runs `git pull origin main` (and `git merge main` into their own branch).

## Step 6: after your PR is merged

```bash
git checkout main
git pull origin main
git checkout feature/stack-sorting      # back to YOUR branch
git merge main                          # bring it up to date, then keep working
```

## Merge conflicts

Never pick one side at random. Read both versions, talk to the other author, and agree on the result.
After fixing a conflict, compile and run the tests before you commit.
