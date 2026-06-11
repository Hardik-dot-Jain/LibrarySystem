# 📚 Institutional Library Management System

A centralized library catalog and user registry written entirely in C. This system utilizes custom low-level data structures to optimize operational efficiency, memory management, and deterministic query execution without relying on external libraries.

## 🚀 Core Architecture & Data Structures
* **Catalog Management (AVL Tree):** Implements a self-balancing AVL tree for the book inventory, guaranteeing $\mathcal{O}(\log n)$ time complexity for insertions, deletions, and title-based text-search queries.
* **Student Registry (Hash Map):** Uses a custom DJB2-hashed map with separate chaining to store student records, ensuring $\mathcal{O}(1)$ average-time complexity for high-frequency student ID lookups.
* **Waitlist Queue (Min-Heap):** Manages book holds using a generic flat-array Min-Heap. Priority is deterministically calculated using custom comparators factoring in institutional constraints (academic year seniority and CGPA rank).
* **Fine Tracking (Max-Heap):** Tracks delinquent accounts and overdue fines using a Max-Heap, providing administrators with instant $\mathcal{O}(1)$ access to top offenders.

## 🛠️ Tech Stack
* **Language:** C
* **Concepts:** Dynamic Memory Allocation (`malloc`/`free`), Pointers, Self-Balancing Trees, Hash Functions, Priority Queues.

## ⚙️ Compilation & Execution

**1. Clone the repository**
```bash
git clone (https://github.com/Hardik-Dot-Jain/LibrarySystem.git)
cd LibrarySystem