/*
============================================================
  EXAMINATION SEATING SYSTEM
  MADE BY:
  1. SYED HADI ALI (BAIF25M007)
  2. TALHA RASHEED (BAIF25M003)
  3. SHAHWAIZ (BAIF25M011)
============================================================
  FEATURES:
    (TALHA RASHEED + SHAHWAIZ)
  - Admin Login 
  - Invigilator Login
  - Room & Capacity Management
  - Student Roll-Number Range Input
    (SYED HADI ALI)
  - Invigilator Allocation
  - Anti-Cheating Shuffle (A-B-A-B interleaving)
  - File-based persistence
============================================================
*/

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  CONSTANTS
// ─────────────────────────────────────────────
const int MAX_ROOMS        = 20;
const int MAX_CAPACITY     = 60;
const int MAX_CLASSES      = 20;
const int MAX_INVIGILATORS = 30;
const int MAX_NAME_LEN     = 50;
const int MAX_USER_LEN     = 30;
const int MAX_PASS_LEN     = 30;
const int MAX_ROLL_LEN     = 20;
const int MAX_STUDENTS     = 200; // per class (roll range span)

// Admin fixed login detailes 
const char ADMIN_USER[] = "admin";
const char ADMIN_PASS[] = "admin123";



struct Room {
    int  roomNumber;
    int  capacity;       // total seats
    int  availableSeats; // used in exams
};

struct ClassInfo {
    char className[MAX_NAME_LEN];    // like 'BAIF25'
    char rollPrefix[MAX_NAME_LEN];   // "BAIF23M0"
    int  startRoll;                 
    int  endRoll;              
    int  studentCount;               // endRoll - startRoll + 1
};

struct Invigilator {
    char name[MAX_NAME_LEN];
    char username[MAX_USER_LEN];
    char password[MAX_PASS_LEN];
    int  assignedRoom;   // -1 = not assigned
};

// Seating plan: one cell = is one roll number otherwase its is empty
struct SeatingPlan {
    int  roomNumber;
    char seats[MAX_CAPACITY][MAX_ROLL_LEN]; // roll numbers placed
    int  filledSeats;
    int  capacity;
};

Room        rooms[MAX_ROOMS];
int         roomCount = 0;

ClassInfo   classes[MAX_CLASSES];
int         classCount = 0;

Invigilator invigilators[MAX_INVIGILATORS];
int         invigCount = 0;

SeatingPlan plans[MAX_ROOMS];
int         planCount = 0;

void clearScreen() {
    cout << "\n\n";
}

void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

void printHeader(const char* title) {
    printLine('=', 60);
    cout << "  " << title << "\n";
    printLine('=', 60);
}

// Safe string copy with size limit, string copy without error or mistake
void safeCopy(char* dest, const char* src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// converting integer to String
void intToStr(int num, char* buf) {
 
    string str = to_string(num);
    strcpy(buf, str.c_str());

}

// Build a roll number string like "BSEF23F001"
void buildRollNumber(const char* prefix, int num, char* out) {
    char numStr[10];
    intToStr(num, numStr);
    // Zero-pad to 3 digits
    char padded[10];
    int len = 0;
    while (numStr[len]) 
    {
        len++;
    }
    int p = 0;
    for (int i = len; i < 3; i++) 
    {
    padded[p++] = '0';
    }
    for (int i = 0; i < len; i++){
         padded[p++] = numStr[i];
    }
    padded[p] = '\0';

    // Concatenate prefix + padded
    int i = 0;
    while (prefix[i]) { 
        out[i] = prefix[i]; i++;
     }
    int j = 0;
    while (padded[j]) 
    {
     out[i++] = padded[j++]; 
    
    }
    out[i] = '\0';
}

// ─────────────────────────────────────────────
//  FILE HANDLING
// ─────────────────────────────────────────────

void saveRooms() {
    ofstream f("rooms.txt");
    if (!f) { cout << "  [!] Cannot save rooms.txt\n"; return; }
    f << roomCount << "\n";
    for (int i = 0; i < roomCount; i++) {
        f << rooms[i].roomNumber << " "
          << rooms[i].capacity   << " "
          << rooms[i].availableSeats << "\n";
    }
    f.close();
}

void loadRooms() {
    ifstream f("rooms.txt");
    if (!f) return;
    f >> roomCount;
    for (int i = 0; i < roomCount; i++) {
        f >> rooms[i].roomNumber
          >> rooms[i].capacity
          >> rooms[i].availableSeats;

    }
    f.close();
}

void saveClasses() {
    ofstream f("classes.txt");
    if (!f) { cout << "  [!] Cannot save classes.txt\n"; return; }
    f << classCount << "\n";
    for (int i = 0; i < classCount; i++) {
        f << classes[i].className  << "\n"
          << classes[i].rollPrefix << "\n"
          << classes[i].startRoll  << " "
          << classes[i].endRoll    << " "
          << classes[i].studentCount << "\n";
    }
    f.close();
}

void loadClasses() {
    ifstream f("classes.txt");
    if (!f) return;
    f >> classCount;
    f.ignore();
    for (int i = 0; i < classCount; i++) {
        f.getline(classes[i].className,  MAX_NAME_LEN);
        f.getline(classes[i].rollPrefix, MAX_NAME_LEN);
        f >> classes[i].startRoll
          >> classes[i].endRoll
          >> classes[i].studentCount;
        f.ignore();
    }
    f.close();
}

void saveInvigilators() {
    ofstream f("invigilators.txt");
    if (!f) { cout << "  [!] Cannot save invigilators.txt\n"; return; }
    f << invigCount << "\n";
    for (int i = 0; i < invigCount; i++) {
        f << invigilators[i].name         << "\n"
          << invigilators[i].username     << "\n"
          << invigilators[i].password     << "\n"
          << invigilators[i].assignedRoom << "\n";
    }
    f.close();
}

void loadInvigilators() {
    ifstream f("invigilators.txt");
    if (!f) return;
    f >> invigCount;
    f.ignore();
    for (int i = 0; i < invigCount; i++) {
        f.getline(invigilators[i].name,     MAX_NAME_LEN);
        f.getline(invigilators[i].username, MAX_USER_LEN);
        f.getline(invigilators[i].password, MAX_PASS_LEN);
        f >> invigilators[i].assignedRoom;
        f.ignore();
    }
    f.close();
}

void saveSeatingPlans() {
    ofstream f("seating.txt");
    if (!f) { cout << "  [!] Cannot save seating.txt\n"; return; }
    f << planCount << "\n";
    for (int i = 0; i < planCount; i++) {
        f << plans[i].roomNumber  << " "
          << plans[i].capacity    << " "
          << plans[i].filledSeats << "\n";
        for (int s = 0; s < plans[i].capacity; s++) {
            f << plans[i].seats[s] << "\n";
        }
    }
    f.close();
}

void loadSeatingPlans() {
    ifstream f("seating.txt");
    if (!f) return;
    f >> planCount;
    f.ignore();
    for (int i = 0; i < planCount; i++) {
        f >> plans[i].roomNumber
          >> plans[i].capacity
          >> plans[i].filledSeats;
        f.ignore();
        for (int s = 0; s < plans[i].capacity; s++) {
            f.getline(plans[i].seats[s], MAX_ROLL_LEN);
        }
    }
    f.close();
}

void loadAllData() {
    loadRooms();
    loadClasses();
    loadInvigilators();
    loadSeatingPlans();
}

// ─────────────────────────────────────────────
//  ANTI-CHEATING SHUFFLE ALGORITHM
//  A-B-A-B interleaving
// ─────────────────────────────────────────────
/*
  ─────────────────────
  We have N classes. Each class has a queue of student roll numbers.
  We pick one student from each class in round-robin fashion:
    Class 0 → Class 1 → Class 2 → ... → Class 0 → Class 1 → ...
  until all rooms are filled.

  This ensures students from the SAME section are NEVER seated
  next to each other (anti-cheating).

  For 2 classes (BSEF & BCSF):
    Seat 1: BSEF001   Seat 2: BCSF001
    Seat 3: BSEF002   Seat 4: BCSF002  ... (A-B-A-B pattern)
*/

void generateSeatingPlan() {
    if (roomCount == 0) {
        cout << "  [!] No rooms added yet.\n"; return;
    }
    if (classCount == 0) {
        cout << "  [!] No classes added yet.\n"; return;
    }

    // Build per-class roll-number queues using 2D array
    // queue[class][student_index] = roll number string
    char queues[MAX_CLASSES][MAX_STUDENTS][MAX_ROLL_LEN];
    int  qHead[MAX_CLASSES]; // front pointer of each queue
    int  qSize[MAX_CLASSES]; // total students in each queue

    for (int c = 0; c < classCount; c++) {
        qHead[c] = 0;
        qSize[c] = classes[c].studentCount;
        for (int s = 0; s < classes[c].studentCount; s++) {
            int rollNum = classes[c].startRoll + s;
            buildRollNumber(classes[c].rollPrefix, rollNum, queues[c][s]);
        }
    }

    // Fill rooms using round-robin (pointer = current class index)
    planCount = 0;
    int currentClass = 0; // round-robin pointer

    for (int r = 0; r < roomCount && planCount < MAX_ROOMS; r++) {
        SeatingPlan* plan = &plans[planCount];
        plan->roomNumber  = rooms[r].roomNumber;
        plan->capacity    = rooms[r].availableSeats;
        plan->filledSeats = 0;

        // Mark all seats as EMPTY initially
        for (int s = 0; s < plan->capacity; s++) {
            safeCopy(plan->seats[s], "---EMPTY---", MAX_ROLL_LEN);
        }

        // Fill seats using round-robin across class queues
        for (int seat = 0; seat < plan->capacity; seat++) {
            // Find next class that still has students
            int tries = 0;
            while (tries < classCount) {
                if (qHead[currentClass] < qSize[currentClass]) {
                    // Take one student from this class
                    safeCopy(plan->seats[seat],
                             queues[currentClass][qHead[currentClass]],
                             MAX_ROLL_LEN);
                    qHead[currentClass]++;
                    plan->filledSeats++;
                    // Move to next class
                    currentClass = (currentClass + 1) % classCount;
                    break;
                } else {
                    // This class is exhausted, try next
                    currentClass = (currentClass + 1) % classCount;
                    tries++;
                }
            }
            if (tries == classCount) break; // all students seated
        }

        planCount++;
    }

    saveSeatingPlans();
    cout << "\n  [✓] Seating plan generated for "
         << planCount << " room(s)!\n";
}

// ─────────────────────────────────────────────
//  DISPLAY FUNCTIONS
// ─────────────────────────────────────────────

void displaySeatingPlanForRoom(int roomNum) {
    for (int i = 0; i < planCount; i++) {
        if (plans[i].roomNumber == roomNum) {
            printHeader("SEATING PLAN");
            cout << "  Room No : " << plans[i].roomNumber << "\n";
            cout << "  Capacity: " << plans[i].capacity   << "\n";
            cout << "  Filled  : " << plans[i].filledSeats << "\n";
            printLine('-', 60);
            cout << "  Seat No.   Roll Number\n";
            printLine('-', 60);
            for (int s = 0; s < plans[i].capacity; s++) {
                cout << "   Seat " ;
                if (s + 1 < 10) cout << " ";
                cout << (s + 1) << "    " << plans[i].seats[s] << "\n";
            }
            printLine('=', 60);

            // Find invigilator for this room
            cout << "  Invigilator: ";
            bool found = false;
            for (int j = 0; j < invigCount; j++) {
                if (invigilators[j].assignedRoom == roomNum) {
                    cout << invigilators[j].name << "\n";
                    found = true; break;
                }
            }
            if (!found) cout << "Not Assigned\n";
            return;
        }
    }
    cout << "  [!] No seating plan found for Room " << roomNum << "\n";
}

void exportSeatingToFile() {
    ofstream f("SeatingPlan_Report.txt");
    if (!f) { cout << "  [!] Cannot create report file.\n"; return; }

    f << "========================================\n";
    f << "   EXAMINATION SEATING PLAN REPORT\n";
    f << "========================================\n\n";

    for (int i = 0; i < planCount; i++) {
        f << "Room No : " << plans[i].roomNumber << "\n";
        f << "Capacity: " << plans[i].capacity   << "\n";
        f << "Filled  : " << plans[i].filledSeats << "\n";

        // Invigilator
        f << "Invigilator: ";
        bool found = false;
        for (int j = 0; j < invigCount; j++) {
            if (invigilators[j].assignedRoom == plans[i].roomNumber) {
                f << invigilators[j].name; found = true; break;
            }
        }
        if (!found) f << "Not Assigned";
        f << "\n";
        f << "----------------------------------------\n";
        f << "Seat No.   Roll Number\n";
        f << "----------------------------------------\n";
        for (int s = 0; s < plans[i].capacity; s++) {
            f << " Seat ";
            if (s + 1 < 10) f << " ";
            f << (s + 1) << "    " << plans[i].seats[s] << "\n";
        }
        f << "\n========================================\n\n";
    }
    f.close();
    cout << "  [✓] Report saved to SeatingPlan_Report.txt\n";
}

// ─────────────────────────────────────────────
//  ADMIN FUNCTIONS
// ─────────────────────────────────────────────

void adminAddRooms() {
    printHeader("ADD ROOMS");
    cout << "  How many rooms to add? ";
    int n;
    cin >> n;
    if (roomCount + n > MAX_ROOMS) {
        cout << "  [!] Exceeds max rooms (" << MAX_ROOMS << ").\n";
        n = MAX_ROOMS - roomCount;
    }
    for (int i = 0; i < n; i++) {
        cout << "\n  --- Room " << (i + 1) << " ---\n";
        cout << "  Room Number    : "; cin >> rooms[roomCount].roomNumber;
        cout << "  Total Capacity : "; cin >> rooms[roomCount].capacity;
        cout << "  Available Seats: "; cin >> rooms[roomCount].availableSeats;
        roomCount++;
    }
    saveRooms();
    cout << "\n  [✓] " << n << " room(s) added.\n";
}

void adminViewRooms() {
    printHeader("ROOM LIST");
    if (roomCount == 0) { cout << "  No rooms added.\n"; return; }
    cout << "  #   Room No   Capacity   Available\n";
    printLine('-', 42);
    for (int i = 0; i < roomCount; i++) {
        cout << "  " << (i + 1)
             << "   " << rooms[i].roomNumber
             << "        " << rooms[i].capacity
             << "          " << rooms[i].availableSeats << "\n";
    }
}

void adminAddClasses() {
    printHeader("ADD CLASSES & STUDENT RANGES");
    cout << "  How many classes to add? ";
    int n; cin >> n;
    cin.ignore();
    if (classCount + n > MAX_CLASSES) {
        cout << "  [!] Exceeds max classes (" << MAX_CLASSES << ").\n";
        n = MAX_CLASSES - classCount;
    }
    for (int i = 0; i < n; i++) {
        cout << "\n  --- Class " << (i + 1) << " ---\n";
        cout << "  Class Name (e.g. BSEF23M): ";
        cin.getline(classes[classCount].className, MAX_NAME_LEN);
        cout << "  Roll Prefix  (e.g. BSEF23F): ";
        cin.getline(classes[classCount].rollPrefix, MAX_NAME_LEN);
        cout << "  Start Roll No: "; cin >> classes[classCount].startRoll;
        cout << "  End Roll No  : "; cin >> classes[classCount].endRoll;
        classes[classCount].studentCount =
            classes[classCount].endRoll - classes[classCount].startRoll + 1;
        cout << "  => " << classes[classCount].studentCount
             << " students registered.\n";
        classCount++;
        cin.ignore();
    }
    saveClasses();
    cout << "\n  [✓] Classes added.\n";
}

void adminViewClasses() {
    printHeader("CLASS LIST");
    if (classCount == 0) { cout << "  No classes added.\n"; return; }
    cout << "  #   Class Name     Prefix      Roll Range     Students\n";
    printLine('-', 60);
    for (int i = 0; i < classCount; i++) {
        cout << "  " << (i + 1)
             << "   " << classes[i].className
             << "        " << classes[i].rollPrefix
             << "   " << classes[i].startRoll << "-" << classes[i].endRoll
             << "       " << classes[i].studentCount << "\n";
    }
}

void adminAddInvigilators() {
    printHeader("ADD INVIGILATORS");
    cout << "  How many invigilators to add? ";
    int n; cin >> n;
    cin.ignore();
    if (invigCount + n > MAX_INVIGILATORS) {
        cout << "  [!] Exceeds max (" << MAX_INVIGILATORS << ").\n";
        n = MAX_INVIGILATORS - invigCount;
    }
    for (int i = 0; i < n; i++) {
        cout << "\n  --- Invigilator " << (i + 1) << " ---\n";
        cout << "  Full Name : ";
        cin.getline(invigilators[invigCount].name, MAX_NAME_LEN);
        cout << "  Username  : ";
        cin.getline(invigilators[invigCount].username, MAX_USER_LEN);
        cout << "  Password  : ";
        cin.getline(invigilators[invigCount].password, MAX_PASS_LEN);
        invigilators[invigCount].assignedRoom = -1;
        invigCount++;
    }
    saveInvigilators();
    cout << "\n  [✓] Invigilators added.\n";
}

void adminAssignInvigilators() {
    printHeader("ASSIGN INVIGILATORS TO ROOMS");
    if (invigCount == 0) { cout << "  No invigilators added.\n"; return; }
    if (roomCount == 0)  { cout << "  No rooms added.\n"; return; }

    cout << "  Invigilators:\n";
    for (int i = 0; i < invigCount; i++) {
        cout << "  [" << i << "] " << invigilators[i].name;
        if (invigilators[i].assignedRoom != -1)
            cout << " (Room " << invigilators[i].assignedRoom << ")";
        cout << "\n";
    }
    cout << "\n  Rooms: ";
    for (int i = 0; i < roomCount; i++)
        cout << rooms[i].roomNumber << " ";
    cout << "\n";

    cout << "\n  Enter Invigilator Index: ";
    int idx; cin >> idx;
    if (idx < 0 || idx >= invigCount) {
        cout << "  [!] Invalid index.\n"; return;
    }
    cout << "  Assign to Room Number : ";
    int roomNum; cin >> roomNum;

    // Validate room exists
    bool valid = false;
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNum) { valid = true; break; }
    }
    if (!valid) { cout << "  [!] Room not found.\n"; return; }

    invigilators[idx].assignedRoom = roomNum;
    saveInvigilators();
    cout << "  [✓] " << invigilators[idx].name
         << " assigned to Room " << roomNum << "\n";
}

void adminViewInvigilators() {
    printHeader("INVIGILATOR LIST");
    if (invigCount == 0) { cout << "  No invigilators.\n"; return; }
    cout << "  #   Name                  Username     Room\n";
    printLine('-', 55);
    for (int i = 0; i < invigCount; i++) {
        cout << "  " << (i + 1)
             << "   " << invigilators[i].name
             << "     " << invigilators[i].username << "     ";
        if (invigilators[i].assignedRoom == -1) cout << "Not Assigned";
        else cout << invigilators[i].assignedRoom;
        cout << "\n";
    }
}

void clearAllData() {
    printHeader("CLEAR ALL DATA");
    cout << "  !! WARNING: This will permanently delete ALL data !!\n";
    cout << "  Rooms, Classes, Invigilators, and Seating Plans\n";
    cout << "  will be erased from memory AND all saved files.\n";
    printLine('-', 60);
    cout << "  Type  YES  to confirm: ";
    char confirm[10];
    cin >> confirm;
    cin.ignore();

    if (strcmp(confirm, "YES") != 0) {
        cout << "\n  [x] Cancelled. No data was deleted.\n";
        return;
    }

    // Reset all counters
    roomCount  = 0;
    classCount = 0;
    invigCount = 0;
    planCount  = 0;

    // Overwrite each file with empty/zero data
    ofstream f1("rooms.txt");        if (f1) { f1 << "0\n"; f1.close(); }
    ofstream f2("classes.txt");      if (f2) { f2 << "0\n"; f2.close(); }
    ofstream f3("invigilators.txt"); if (f3) { f3 << "0\n"; f3.close(); }
    ofstream f4("seating.txt");      if (f4) { f4 << "0\n"; f4.close(); }

    // Also remove the report file if it exists
    ofstream f5("SeatingPlan_Report.txt");
    if (f5) { f5 << ""; f5.close(); }

    cout << "\n  [✓] All data has been cleared successfully.\n";
}

void adminMenu() {
    int choice;
    do {
        clearScreen();
        printHeader("ADMIN PANEL");
        cout << "  [1] Add / View Rooms\n";
        cout << "  [2] Add / View Classes & Students\n";
        cout << "  [3] Add Invigilators\n";
        cout << "  [4] Assign Invigilators to Rooms\n";
        cout << "  [5] View Invigilators\n";
        cout << "  [6] Generate Seating Plan (Anti-Cheat Shuffle)\n";
        cout << "  [7] View Seating Plan (by room)\n";
        cout << "  [8] Export Seating Plan to File\n";
        cout << "  [9] Clear All Data\n";
        cout << "  [0] Logout\n";
        printLine('-', 60);
        cout << "  Choice: ";
        cin >> choice;
        cin.ignore();
        clearScreen();

        switch (choice) {
            case 1:
                adminAddRooms();
                adminViewRooms();
                break;
            case 2:
                adminAddClasses();
                adminViewClasses();
                break;
            case 3:
                adminAddInvigilators();
                break;
            case 4:
                adminAssignInvigilators();
                break;
            case 5:
                adminViewInvigilators();
                break;
            case 6:
                generateSeatingPlan();
                break;
            case 7: {
                if (planCount == 0) {
                    cout << "  [!] No seating plan generated yet.\n";
                    break;
                }
                cout << "  Enter Room Number: ";
                int rn; cin >> rn;
                displaySeatingPlanForRoom(rn);
                break;
            }
            case 8:
                exportSeatingToFile();
                break;
            case 9:
                clearAllData();
                break;
            case 0:
                cout << "  Logged out from Admin.\n";
                break;
            default:
                cout << "  [!] Invalid choice.\n";
        }

        if (choice != 0) {
            cout << "\n  Press ENTER to continue...";
            cin.get();
        }

    } while (choice != 0);
}

// ─────────────────────────────────────────────
//  INVIGILATOR FUNCTIONS
// ─────────────────────────────────────────────

void invigilatorMenu(int idx) {
    int choice;
    do {
        clearScreen();
        printHeader("INVIGILATOR PORTAL");
        cout << "  Welcome, " << invigilators[idx].name << "\n";
        printLine('-', 60);
        cout << "  [1] View My Duty (Room & Seating Plan)\n";
        cout << "  [0] Logout\n";
        printLine('-', 60);
        cout << "  Choice: ";
        cin >> choice;
        cin.ignore();
        clearScreen();

        switch (choice) {
            case 1: {
                int roomNum = invigilators[idx].assignedRoom;
                if (roomNum == -1) {
                    cout << "  You have NOT been assigned to any room yet.\n";
                    cout << "  Please contact the Admin.\n";
                } else {
                    cout << "  Your assigned room: " << roomNum << "\n\n";
                    displaySeatingPlanForRoom(roomNum);
                }
                break;
            }
            case 0:
                cout << "  Logged out.\n";
                break;
            default:
                cout << "  [!] Invalid choice.\n";
        }

        if (choice != 0) {
            cout << "\n  Press ENTER to continue...";
            cin.get();
        }

    } while (choice != 0);
}

// ─────────────────────────────────────────────
//  LOGIN SYSTEM
// ─────────────────────────────────────────────

bool adminLogin() {
    char user[MAX_USER_LEN], pass[MAX_PASS_LEN];
    printHeader("ADMIN LOGIN");
    cout << "  Username: "; cin >> user;
    cout << "  Password: "; cin >> pass;
    cin.ignore();

    if (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0) {
        cout << "\n  [✓] Admin login successful!\n";
        return true;
    }
    cout << "\n  [✗] Invalid admin credentials.\n";
    return false;
}

int invigilatorLogin() {
    char user[MAX_USER_LEN], pass[MAX_PASS_LEN];
    printHeader("INVIGILATOR LOGIN");
    cout << "  Username: "; cin >> user;
    cout << "  Password: "; cin >> pass;
    cin.ignore();

    for (int i = 0; i < invigCount; i++) {
        if (strcmp(invigilators[i].username, user) == 0 &&
            strcmp(invigilators[i].password, pass) == 0) {
            cout << "\n  [✓] Login successful! Welcome, "
                 << invigilators[i].name << "\n";
            return i; // return index
        }
    }
    cout << "\n  [✗] Invalid invigilator credentials.\n";
    return -1;
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────

int main() {
    // Load all previously saved data on startup
    loadAllData();

    int choice;
    do {
        clearScreen();
        printLine('=', 60);
        cout << "     EXAMINATION SEATING MANAGEMENT SYSTEM\n";
        cout << "     Programming Fundamentals Final Project\n";
        printLine('=', 60);
        cout << "  [1] Admin Login\n";
        cout << "  [2] Invigilator Login\n";
        cout << "  [0] Exit\n";
        printLine('-', 60);
        cout << "  Choice: ";
        cin >> choice;
        cin.ignore();
        clearScreen();

        switch (choice) {
            case 1:
                if (adminLogin()) {
                    cout << "\n  Press ENTER to enter Admin Panel...";
                    cin.get();
                    adminMenu();
                } else {
                    cout << "\n  Press ENTER to try again...";
                    cin.get();
                }
                break;

            case 2: {
                int idx = invigilatorLogin();
                if (idx != -1) {
                    cout << "\n  Press ENTER to enter Invigilator Portal...";
                    cin.get();
                    invigilatorMenu(idx);
                } else {
                    cout << "\n  Press ENTER to try again...";
                    cin.get();
                }
                break;
            }

            case 0:
                printLine('=', 60);
                cout << "  Thank you! Exiting system.\n";
                printLine('=', 60);
                break;

            default:
                cout << "  [!] Invalid choice. Press ENTER...\n";
                cin.get();
        }

    } while (choice != 0);

    return 0;
}
