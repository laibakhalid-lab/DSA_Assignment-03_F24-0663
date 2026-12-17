# DSA Assignment 3 — Food Delivery Order Management

**Student Name:** Laiba Khalid  
**Roll Number:** F24-0663  
**Course:** Data Structures and Algorithms  

---

## Overview

This assignment implements a **Food Delivery Order Management System** in C++ without using any STL containers for the required data structures. All structures are built from scratch using linked lists.

---

## Repository Structure

```
DSA-Assignment-3-F24-0663/
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
├── Screenshots/
│   ├── Part1_Queue/
│   ├── Part2_PriorityQueue/
│   ├── Part3_Deque/
│   ├── Part4_Search/
│   └── Part5_Diagram/
└── Report/
    └── Assignment3_Report.pdf
```

---

## Parts Covered

| Part | Topic | Description |
|------|-------|-------------|
| 1 | Queue (Linked List) | Enqueue/dequeue food orders using a singly linked list |
| 2 | Priority Queue (Sorted Linked List) | Orders served by priority (1 = highest) |
| 3 | Deque (Doubly Linked List) | Insert/delete from both front and rear |
| 4 | Searching | Linear search and binary search on order IDs |
| 5 | Diagram | Structural diagrams of all data structures |

---

## How to Compile & Run

```bash
g++ Source_Code/Assignment3.cpp -o Assignment3
./Assignment3
```

Or on Windows:
```powershell
g++ Source_Code\Assignment3.cpp -o Assignment3.exe
.\Assignment3.exe
```

---

## Parameters (Roll Number F24-0663)

| Variable | Value | Meaning |
|----------|-------|---------|
| RR | 63 | Last two digits of roll number |
| T | 6 | Tens digit |
| U | 3 | Units digit |
| N | 11 | Number of records (8 + RR % 5) |
| VIP_ID | 6399 | VIP order ID |
| SEARCH_ID | 6309 | Target ID for search demonstration |
| MISSING_ID | 6300 | ID absent from dataset |

---

## Notes

- No STL containers (`queue`, `priority_queue`, `deque`) are used.
- All dynamic memory is managed manually with `new` / `delete`.
- The program includes an interactive menu to run each part individually or all at once.
