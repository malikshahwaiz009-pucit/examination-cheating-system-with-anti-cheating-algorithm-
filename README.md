# 🪑 Examination Seating Management System

A C++ CLI application designed to automate hall allocation, manage invigilator duties, and prevent academic dishonesty using an **Anti-Cheating Interleaving Shuffle Algorithm**. Developed as a Programming Fundamentals Final Project.

---

## 👥 Authors & Roles

| Team Member | Roll Number | Primary Responsibilities |
| :--- | :--- | :--- |
| **Syed Hadi Ali** | `BAIF25M007` | Invigilator Allocation, Anti-Cheating Shuffle Algorithm, File Persistence |
| **Talha Rasheed** | `BAIF25M003` | Admin/Invigilator Login, Room & Capacity Management |
| **Shahwaiz** | `BAIF25M011` | Admin/Invigilator Login, Student Roll-Number Range Input |

---

## ✨ Key Features

* **Role-Based Authentication:**
  * **Admin Panel:** Full access to manage rooms, classes, invigilators, and generate seating plans.
  * **Invigilator Portal:** Dedicated view for assigned invigilators to check duty rooms and view real-time seating charts.
* **🛡️ Anti-Cheating Shuffle (A-B-A-B Interleaving):**
  * Round-robin seating algorithm that guarantees students from the same section/class are never seated adjacent to each other.
* **Smart Roll-Number Generator:**
  * Automatically builds roll-number sequences from string prefixes and ranges (e.g., `BAIF23M001` to `BAIF23M060`).
* **File-Based Data Persistence:**
  * Automatically saves and loads state across execution sessions (`rooms.txt`, `classes.txt`, `invigilators.txt`, `seating.txt`).
* **Report Exporting:**
  * Generates clean, human-readable text reports (`SeatingPlan_Report.txt`) for printable physical distribution.

---

## 🧮 How the Anti-Cheating Algorithm Works

```text
Class A (BSEF) ──┐
Class B (BCSF) ──┼──> [Round-Robin Engine] ──> Seat 1: BSEF001 | Seat 2: BCSF001 | Seat 3: BSEF002 ...
Class C (BAIF) ──┘
Queue Construction: Reads all registered class ranges and constructs per-class roll number queues.Round-Robin Allocation: Iterates through available rooms seat-by-seat, popping one student from each class queue sequentially ($A \rightarrow B \rightarrow C \rightarrow A$).Fail-Safe Padding: Fills unused capacity with ---EMPTY--- tags if room capacity exceeds total student headcount.🛠️ Tech Stack & ConstraintsLanguage: C++ (Standard C++11 or higher)Storage: Native File I/O (std::ifstream / std::ofstream)Data Structures: Fixed-size structures, 2D arrays, and pointers (No STL containers used for raw memory operations).🚀 Getting StartedPrerequisitesAny C++ Compiler (g++, clang++, or MSVC) or IDE (Code::Blocks, Visual Studio, Dev-C++).Compilation & ExecutionClone or Download the Code:Save the code as main.cpp.Compile via Terminal:Bashg++ -o seating_system main.cpp
Run the Binary:Bash./seating_system
🔑 Default CredentialsUsername: adminPassword: admin123(Note: Invigilator accounts are created dynamically by the Admin).
