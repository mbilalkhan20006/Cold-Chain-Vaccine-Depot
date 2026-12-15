#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace std;

// ------------------------- GLOBAL NAMED CONSTANTS -------------------------
const int MAX_USERS = 100;
const int MAX_BATCHES = 100;
const int MAX_REQUEST_LINES = 50;
const int MAX_UNDO = 5;
const int MAX_LOG_LINES = 15;
const int USERNAME_MIN = 3;
const int USERNAME_MAX = 12;
const int PASSWORD_MIN = 8;
const int PASSWORD_MAX = 14;
const int MAX_LOGIN_FAILURES = 5;
const int MAX_ACCOUNT_ATTEMPTS = 3;
const int CODE_LENGTH = 17;
const int SUPPLIER_LENGTH = 3;
const int VACCINE_COUNT = 5;
const int FRIDGE_COUNT = 6;
const int BHU_COUNT = 5;
const int TEMP_SLOTS = 12;
const int DEMAND_ROWS = 5;
const int DEMAND_COLS = 5;
const int DISTANCE_SIZE = 6;
const int MONTH_YEAR_MIN = 25;
const int MONTH_YEAR_MAX = 30;
const int MONTH_MIN = 1;
const int MONTH_MAX = 12;
const int RECEIVED_DAY_MIN = 1;
const int RECEIVED_DAY_MAX = 31;
const int HOLD_RECEIVED_DAY = 13;
const int CHECK_MODULUS = 26;
const int ALPHABET_SIZE = 26;
const int DIGIT_BASE = 10;
const int MAX_VIAL_COUNT = 1000000;
const int INTEGER_PARSE_LIMIT = 100000000;
const int BOX_SEARCH_INITIAL = 1000000;
const int LETTER_SHIFT = 3;
const int DIGIT_SHIFT = 3;
const int SERIAL_WIDTH = 4;
const int BOX_LARGE_SIZE = 50;
const int BOX_MEDIUM_SIZE = 30;
const int BOX_SMALL_SIZE = 5;
const int VAN_CAPACITY_VIALS = 90;
const int SAFE_TEMP_MIN_X10 = 20;
const int SAFE_TEMP_MAX_X10 = 80;
const int TEMP_COMPROMISE_X10 = 120;
const int TEMP_SENSOR_GLITCH_X100 = 125;
const int SENSOR_FAIL_LIMIT = 4;
const int OUT_OF_RANGE_STREAK_LIMIT = 3;
const int RESERVE_PERCENT = 10;
const int MIN_USERNAME_LENGTH = 3;
const int MAX_USERNAME_LENGTH = 12;
const int MIN_PASSWORD_LENGTH = 8;
const int MAX_PASSWORD_LENGTH = 14;
const double VAN_KMPH_Z = 50.0;
const double STOP_HOURS_Z = 0.25;
const double TRIP_HOUR_LIMIT_Z = 8.0;
const double TEMP_SAFE_MIN = 2.0;
const double TEMP_SAFE_MAX = 8.0;
const double TEMP_COMPROMISE_MAX = 12.0;
const double TEMP_GLITCH_MIN = 1.25;
const double MIN_PARTIAL_FRACTION = 0.20;
const string USERS_FILE = "users.txt";
const string INVENTORY_FILE = "inventory.txt";
const string REJECTED_FILE = "rejected.txt";
const string AUDIT_FILE = "audit_log.txt";
const string VACCINE_CODES[VACCINE_COUNT] = {"01", "02", "03", "04", "05"};
const string VACCINE_NAMES[VACCINE_COUNT] = {"BCG", "OPV", "Pentavalent", "Measles", "Tetanus Toxoid (TT)"};
const int VACCINE_DOSES[VACCINE_COUNT] = {20, 20, 10, 10, 10};
const string ROLE_NAMES[3] = {"Admin", "Storekeeper", "Viewer"};
const char ROLE_CODES[3] = {'A', 'S', 'V'};

// ------------------------- FUNCTION PROTOTYPES BY MODULE -------------------------

// Module 1: Login and access control
bool loadUsers(string usernames[], string passwords[], char roles[], int attempts[], int &userCount);
bool saveUsers(const string usernames[], const string passwords[], const char roles[], const int attempts[], int userCount);
string encodePassword(string password);
bool validPassword(const string &password, const string &username);
bool validUsername(const string &username, const string usernames[], int userCount);
int findUser(const string &username, const string usernames[], int userCount);
bool loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount,
               string &activeUser, char &activeRole, int &totalFailures, int &auditSerial);
bool changePassword(int userIndex, string usernames[], string passwords[], char roles[], int attempts[], int userCount,
                    const string &actor, int &auditSerial);
bool addUser(string usernames[], string passwords[], char roles[], int attempts[], int &userCount,
             const string &actor, int &auditSerial);
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount);
bool unlockUser(const string usernames[], char roles[], int attempts[], int userCount,
                const string &actor, int &auditSerial);
bool validMonth(const string &monthText);
void askMonth(string &currentMonth);

// Module 2: Batch decoder and validator
string decodeBatchQ(string code, char supplier[], int *vaccineIndex, int *expiryYear,
                    int *expiryMonth, int *fridge, char *expectedCheck);
char calculateCheckLetter(const string &code);
string vaccineName(int vaccineIndex);
int vaccineDoseCount(int vaccineIndex);

// Module 3: Inventory registry and dynamic parallel arrays
bool loadInventory(string *&codes, int *&vials, int *&received, int &count,
                   int &rejectedCount, int &auditSerial, const string &actor);
bool saveInventory(const string codes[], const int vials[], const int received[], int count);
void showInventory(const string codes[], const int vials[], const int received[], int count);
bool addBatch(string *&codes, int *&vials, int *&received, int &count,
              const string &actor, int &auditSerial);
bool editBatch(string codes[], int vials[], int received[], int count,
               const string &actor, int &auditSerial);
bool deleteBatch(string *&codes, int *&vials, int *&received, int &count,
                 const string &actor, int &auditSerial);
int findBatch(const string &code, const string codes[], int count);
bool resizeInventory(string *&codes, int *&vials, int *&received, int oldCount, int newCount);
int readInteger(const string &prompt, int minimum, int maximum);

// Module 4: Smart search (Stage 2)
bool wildcardMatchQ(const string &pattern, const string &value, int p, int v);
void searchInventory(const string codes[], const int vials[], const int received[], int count);

// Module 5: Fridge monitor (Stage 2)
void readTemperatures(double temperatures[FRIDGE_COUNT][TEMP_SLOTS], char fridgeStatus[FRIDGE_COUNT]);
string getFridgeStatus(int fridgeNumber, const char fridgeStatus[FRIDGE_COUNT]);
void showFridgeReport(double temperatures[FRIDGE_COUNT][TEMP_SLOTS], char fridgeStatus[FRIDGE_COUNT]);

// Module 6: Expiry and stock health (Stage 2)
int monthsUntilExpiry(const string &code, const string &currentMonth);
void showStockHealth(const string codes[], const int vials[], const int received[], int count,
                     const string &currentMonth, const char fridgeStatus[FRIDGE_COUNT]);

// Module 7: BHU registry and demand (Stage 2)
void loadBHUData(string names[BHU_COUNT], int population[BHU_COUNT], int days[BHU_COUNT],
                 int demand[BHU_COUNT][VACCINE_COUNT]);
void showBHUDemand(const string names[BHU_COUNT], const int population[BHU_COUNT],
                   const int days[BHU_COUNT], const int demand[BHU_COUNT][VACCINE_COUNT]);

// Module 8: Allocation engine (Stage 3)
void allocateStock(const string codes[], const int vials[], const int received[], int count);

// Module 9: Cold box packing (Stage 3)
void packFrostQ(int remainingVials, int largeCount, int mediumCount, int smallCount,
                int boxCount, int emptyPlaces, int *bestBoxCount, int *bestEmptyPlaces,
                int *bestLarge, int *bestMedium, int *bestSmall);
void calculateBoxes(int vialCount);

// Module 10: Trip and route planner (Stage 3)
void routePermutationQ(const int routeNodes[], int nodeCount, int depth, bool used[],
                       int currentRoute[], int bestRoute[], double currentDistance,
                       double *bestDistance, const int distances[DISTANCE_SIZE][DISTANCE_SIZE]);
void planTrips(const int distances[DISTANCE_SIZE][DISTANCE_SIZE]);

// Module 11: Audit trail and undo
void writeAudit(int &serial, const string &username, const string &action, const string &details);
int readAuditSerial();
void rememberStockChange(char undoType[], string undoCode[], int undoVials[], int undoDay[],
                         int undoPosition[], int &undoCount, char type, const string &code, int oldVials, int oldDay, int oldPosition);
bool undoStockChange(string *&codes, int *&vials, int *&received, int &count,
                     char undoType[], string undoCode[], int undoVials[], int undoDay[], int undoPosition[],
                     int &undoCount, const string &actor, int &auditSerial);
void showAuditLog();

// Module 12: Reports and rankings (Stage 3)
void generateMonthlyReport(const string codes[], const int vials[], const int received[], int count,
                           const string &currentMonth);

// Shared menu/input helpers
void showMenu(char role);
void runInventoryMenu(char role, string *&codes, int *&vials, int *&received, int &count,
                      char undoType[], string undoCode[], int undoVials[], int undoDay[], int undoPosition[],
                      int &undoCount, const string &actor, int &auditSerial, int choice);
string trimAndUpper(string value);
string lowerText(string value);
bool containsText(const string &text, const string &part);

// ------------------------- MODULE 1 IMPLEMENTATION -------------------------

// Encodes a password using the required Caesar shift for letters and digits; returns encoded text.
string encodePassword(string password) {
    for (int i = 0; i < (int)password.length(); i++) {
        char c = password[i];
        if (c >= 'A' && c <= 'Z') password[i] = char('A' + (c - 'A' + LETTER_SHIFT) % ALPHABET_SIZE);
        else if (c >= 'a' && c <= 'z') password[i] = char('a' + (c - 'a' + LETTER_SHIFT) % ALPHABET_SIZE);
        else if (c >= '0' && c <= '9') password[i] = char('0' + (c - '0' + DIGIT_SHIFT) % 10);
    }
    return password;
}

// Reads all user records into parallel arrays; returns false if users.txt cannot be opened.
bool loadUsers(string usernames[], string passwords[], char roles[], int attempts[], int &userCount) {
    ifstream fin(USERS_FILE.c_str());
    userCount = 0;
    if (!fin) return false;
    while (userCount < MAX_USERS && fin >> usernames[userCount] >> passwords[userCount]
           >> roles[userCount] >> attempts[userCount]) userCount++;
    fin.close();
    return true;
}

// Rewrites users.txt from the supplied parallel arrays; returns whether the file was saved.
bool saveUsers(const string usernames[], const string passwords[], const char roles[], const int attempts[], int userCount) {
    ofstream fout(USERS_FILE.c_str());
    if (!fout) return false;
    for (int i = 0; i < userCount; i++)
        fout << usernames[i] << " " << passwords[i] << " " << roles[i] << " " << attempts[i] << "\n";
    fout.close();
    return true;
}

// Checks every password-policy condition and username exclusion; returns true only for a valid password.
bool validPassword(const string &password, const string &username) {
    if ((int)password.length() < PASSWORD_MIN || (int)password.length() > PASSWORD_MAX) return false;
    bool upper = false, lower = false, digit = false, special = false;
    for (int i = 0; i < (int)password.length(); i++) {
        unsigned char c = (unsigned char)password[i];
        if (isupper(c)) upper = true;
        if (islower(c)) lower = true;
        if (isdigit(c)) digit = true;
        if (c == '@' || c == '#' || c == '$' || c == '%') special = true;
        if (isspace(c)) return false;
    }
    return upper && lower && digit && special &&
           !containsText(lowerText(password), lowerText(username));
}

// Finds a username in the user array; returns its index or -1.
int findUser(const string &username, const string usernames[], int userCount) {
    for (int i = 0; i < userCount; i++) if (usernames[i] == username) return i;
    return -1;
}

// Checks whether a proposed username meets length, spacing and uniqueness rules; returns validity.
bool validUsername(const string &username, const string usernames[], int userCount) {
    if ((int)username.length() < USERNAME_MIN || (int)username.length() > USERNAME_MAX) return false;
    for (int i = 0; i < (int)username.length(); i++) if (isspace((unsigned char)username[i])) return false;
    return findUser(username, usernames, userCount) == -1;
}

// Adds one audit entry and persists the next serial number; returns no value.
void writeAudit(int &serial, const string &username, const string &action, const string &details) {
    ofstream fout(AUDIT_FILE.c_str(), ios::app);
    if (!fout) {
        cout << "Warning: audit_log.txt could not be opened.\n";
        return;
    }
    fout << "T" << setw(SERIAL_WIDTH) << setfill('0') << serial << setfill(' ')
         << "|" << username << "|" << action << "|" << details << "\n";
    fout.close();
    serial++;
}

// Reads the last audit serial so numbering continues after restarting; returns the next serial.
int readAuditSerial() {
    ifstream fin(AUDIT_FILE.c_str());
    if (!fin) return 1;
    string line, last;
    while (getline(fin, line)) if (!line.empty()) last = line;
    fin.close();
    if (last.length() < SERIAL_WIDTH + 1) return 1;
    int number = 0;
    for (int i = 1; i <= SERIAL_WIDTH && i < (int)last.length(); i++) {
        if (last[i] < '0' || last[i] > '9') return 1;
        number = number * 10 + last[i] - '0';
    }
    return number + 1;
}

// Validates YYMM according to the project range; returns true for an accepted month.
bool validMonth(const string &monthText) {
    if (monthText.length() != 4) return false;
    for (int i = 0; i < 4; i++) if (!isdigit((unsigned char)monthText[i])) return false;
    int year = (monthText[0] - '0') * 10 + monthText[1] - '0';
    int month = (monthText[2] - '0') * 10 + monthText[3] - '0';
    return year >= MONTH_YEAR_MIN && year <= MONTH_YEAR_MAX && month >= MONTH_MIN && month <= MONTH_MAX;
}

// Repeatedly requests a valid current month; returns it through the reference parameter.
void askMonth(string &currentMonth) {
    do {
        cout << "Enter current month (YYMM): ";
        getline(cin, currentMonth);
        if (!validMonth(currentMonth)) cout << "Invalid month. Example of a valid month: 2612.\n";
    } while (!validMonth(currentMonth));
}

// Performs login, updates failed attempts and returns the active username and role on success.
bool loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount,
               string &activeUser, char &activeRole, int &totalFailures, int &auditSerial) {
    while (totalFailures < MAX_LOGIN_FAILURES) {
        string username, password;
        cout << "\nUsername: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        int index = findUser(username, usernames, userCount);
        if (index < 0) {
            totalFailures++;
            cout << "Unknown username. Failed tries: " << totalFailures << "/" << MAX_LOGIN_FAILURES << "\n";
            writeAudit(auditSerial, username, "LOGIN-FAIL", "unknown username");
        } else if (attempts[index] >= MAX_ACCOUNT_ATTEMPTS) {
            totalFailures++;
            cout << "Account locked.\n";
            writeAudit(auditSerial, username, "LOCKED", "login refused");
        } else if (encodePassword(password) != passwords[index]) {
            attempts[index]++;
            totalFailures++;
            saveUsers(usernames, passwords, roles, attempts, userCount);
            cout << "Incorrect password. Attempts remaining: " << (MAX_ACCOUNT_ATTEMPTS - attempts[index]) << "\n";
            writeAudit(auditSerial, username, "LOGIN-FAIL", "incorrect password");
            if (attempts[index] >= MAX_ACCOUNT_ATTEMPTS)
                writeAudit(auditSerial, username, "LOCKED", "three failed attempts");
        } else {
            attempts[index] = 0;
            saveUsers(usernames, passwords, roles, attempts, userCount);
            activeUser = usernames[index];
            activeRole = roles[index];
            cout << "ColdNet v2.3 " << activeUser << "\n";
            writeAudit(auditSerial, activeUser, "LOGIN", "successful login");
            if (!validPassword(password, activeUser)) {
                cout << "Your old password does not meet the current policy. Set a new password.\n";
                if (!changePassword(index, usernames, passwords, roles, attempts, userCount, activeUser, auditSerial))
                    return false;
            }
            return true;
        }
        if (totalFailures >= MAX_LOGIN_FAILURES) {
            cout << "Maximum failed login attempts reached. Program closing.\n";
            return false;
        }
    }
    return false;
}

// Forces or permits a password update after checking the complete policy; returns success.
bool changePassword(int userIndex, string usernames[], string passwords[], char roles[], int attempts[], int userCount,
                    const string &actor, int &auditSerial) {
    string first, second;
    do {
        cout << "New password: ";
        getline(cin, first);
        cout << "Confirm new password: ";
        getline(cin, second);
        if (first != second || !validPassword(first, usernames[userIndex]))
            cout << "Password rejected. Use 8-14 characters with upper, lower, digit and @ # $ %, without username.\n";
    } while (first != second || !validPassword(first, usernames[userIndex]));
    passwords[userIndex] = encodePassword(first);
    attempts[userIndex] = 0;
    if (!saveUsers(usernames, passwords, roles, attempts, userCount)) return false;
    writeAudit(auditSerial, actor, "PASSWORD-CHANGE", "password updated");
    return true;
}

// Adds a user after validating username, password and role; returns whether it was added.
bool addUser(string usernames[], string passwords[], char roles[], int attempts[], int &userCount,
             const string &actor, int &auditSerial) {
    if (userCount >= MAX_USERS) {
        cout << "User capacity reached.\n";
        return false;
    }
    string username, password, roleText;
    cout << "New username: ";
    getline(cin, username);
    if (!validUsername(username, usernames, userCount)) {
        cout << "Username refused: use 3-12 unique characters without spaces.\n";
        return false;
    }
    cout << "New password: ";
    getline(cin, password);
    if (!validPassword(password, username)) {
        cout << "Password does not meet policy.\n";
        return false;
    }
    cout << "Role (A/S/V): ";
    getline(cin, roleText);
    if (roleText.length() != 1 || (roleText[0] != 'A' && roleText[0] != 'S' && roleText[0] != 'V')) {
        cout << "Invalid role.\n";
        return false;
    }
    usernames[userCount] = username;
    passwords[userCount] = encodePassword(password);
    roles[userCount] = roleText[0];
    attempts[userCount] = 0;
    userCount++;
    if (!saveUsers(usernames, passwords, roles, attempts, userCount)) return false;
    writeAudit(auditSerial, actor, "USER-ADD", username);
    cout << "User added.\n";
    return true;
}

// Lists usernames, roles and attempts without exposing encoded or plain passwords; returns no value.
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount) {
    cout << left << setw(16) << "Username" << setw(14) << "Role" << "Attempts\n";
    for (int i = 0; i < userCount; i++) {
        string role = roles[i] == 'A' ? "Admin" : (roles[i] == 'S' ? "Storekeeper" : "Viewer");
        cout << left << setw(16) << usernames[i] << setw(14) << role << attempts[i] << "\n";
    }
}

// Unlocks a selected account and records the action; returns whether a valid account was unlocked.
bool unlockUser(const string usernames[], char roles[], int attempts[], int userCount,
                const string &actor, int &auditSerial) {
    string username;
    cout << "Username to unlock: ";
    getline(cin, username);
    int index = findUser(username, usernames, userCount);
    if (index < 0) {
        cout << "User not found.\n";
        return false;
    }
    attempts[index] = 0;
    writeAudit(auditSerial, actor, "UNLOCK", username);
    cout << "Account unlocked. Save users file from menu.\n";
    return true;
}

// ------------------------- MODULE 2 IMPLEMENTATION -------------------------

// Calculates the check character from all digits before the final check letter; returns A-Z.
char calculateCheckLetter(const string &code) {
    int sum = 0;
    for (int i = 0; i < (int)code.length() - 1; i++)
        if (isdigit((unsigned char)code[i])) sum += code[i] - '0';
    return char('A' + sum % CHECK_MODULUS);
}

// Decodes and validates a batch code, fills five output parts through pointers, and returns first error.
string decodeBatchQ(string code, char supplier[], int *vaccineIndex, int *expiryYear,
                    int *expiryMonth, int *fridge, char *expectedCheck) {
    code = trimAndUpper(code);
    *vaccineIndex = -1; *expiryYear = 0; *expiryMonth = 0; *fridge = 0; *expectedCheck = '?';
    for (int i = 0; i < 4; i++) supplier[i] = '\0';
    if ((int)code.length() != CODE_LENGTH || code[3] != '-' || code[7] != '-' ||
        code[12] != '-' || code[15] != '-') return "FORMAT";
    for (int i = 0; i < SUPPLIER_LENGTH; i++) {
        if (!isalpha((unsigned char)code[i])) return "SUPPLIER";
        supplier[i] = code[i];
    }
    supplier[3] = '\0';
    if (code[4] != 'V' || !isdigit((unsigned char)code[5]) || !isdigit((unsigned char)code[6]))
        return "VACCINE";
    int vaccine = (code[5] - '0') * 10 + code[6] - '0';
    if (vaccine < 1 || vaccine > VACCINE_COUNT) return "VACCINE";
    *vaccineIndex = vaccine - 1;
    for (int i = 8; i <= 11; i++) if (!isdigit((unsigned char)code[i])) return "MONTH";
    *expiryYear = (code[8] - '0') * 10 + code[9] - '0';
    *expiryMonth = (code[10] - '0') * 10 + code[11] - '0';
    if (*expiryMonth < MONTH_MIN || *expiryMonth > MONTH_MAX) return "MONTH";
    if (code[13] != 'F' || !isdigit((unsigned char)code[14])) return "FRIDGE";
    *fridge = code[14] - '0';
    if (*fridge < 1 || *fridge > FRIDGE_COUNT) return "FRIDGE";
    *expectedCheck = calculateCheckLetter(code);
    if (code[16] != *expectedCheck) return "CHECK";
    return "VALID";
}

// Returns the vaccine name for a zero-based vaccine index; returns UNKNOWN for invalid index.
string vaccineName(int vaccineIndex) {
    if (vaccineIndex < 0 || vaccineIndex >= VACCINE_COUNT) return "UNKNOWN";
    return VACCINE_NAMES[vaccineIndex];
}

// Returns doses per vial for a zero-based vaccine index; returns zero for invalid index.
int vaccineDoseCount(int vaccineIndex) {
    if (vaccineIndex < 0 || vaccineIndex >= VACCINE_COUNT) return 0;
    return VACCINE_DOSES[vaccineIndex];
}

// ------------------------- MODULE 3 IMPLEMENTATION -------------------------

// Trims surrounding whitespace and converts letters to uppercase; returns normalized text.
string trimAndUpper(string value) {
    int first = 0, last = (int)value.length() - 1;
    while (first <= last && isspace((unsigned char)value[first])) first++;
    while (last >= first && isspace((unsigned char)value[last])) last--;
    string result = "";
    for (int i = first; i <= last; i++) result += char(toupper((unsigned char)value[i]));
    return result;
}

// Converts text to lowercase for case-insensitive comparisons; returns lowercase text.
string lowerText(string value) {
    for (int i = 0; i < (int)value.length(); i++) value[i] = char(tolower((unsigned char)value[i]));
    return value;
}

// Checks whether one string contains another without using find(); returns true when found.
bool containsText(const string &text, const string &part) {
    if (part.length() == 0) return true;
    for (int i = 0; i + (int)part.length() <= (int)text.length(); i++) {
        bool same = true;
        for (int j = 0; j < (int)part.length(); j++)
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)part[j])) same = false;
        if (same) return true;
    }
    return false;
}

// Reads a bounded integer safely using a line; returns the accepted integer.
int readInteger(const string &prompt, int minimum, int maximum) {
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);
        int start = 0;
        while (start < (int)line.length() && isspace((unsigned char)line[start])) start++;
        int end = (int)line.length() - 1;
        while (end >= start && isspace((unsigned char)line[end])) end--;
        bool valid = start <= end;
        int sign = 1, value = 0;
        if (valid && (line[start] == '-' || line[start] == '+')) {
            if (line[start] == '-') sign = -1;
            start++;
            if (start > end) valid = false;
        }
        for (int i = start; valid && i <= end; i++) {
            if (!isdigit((unsigned char)line[i])) valid = false;
            else if (value <= INTEGER_PARSE_LIMIT) value = value * 10 + line[i] - '0';
            else valid = false;
        }
        value *= sign;
        if (valid && value >= minimum && value <= maximum) return value;
        cout << "Invalid number. Enter a value from " << minimum << " to " << maximum << ".\n";
    }
}

// Finds a normalized batch code; returns its index or -1 when absent.
int findBatch(const string &code, const string codes[], int count) {
    string wanted = trimAndUpper(code);
    for (int i = 0; i < count; i++) if (codes[i] == wanted) return i;
    return -1;
}

// Reallocates all three stock arrays to the requested size and copies retained records; returns success.
bool resizeInventory(string *&codes, int *&vials, int *&received, int oldCount, int newCount) {
    string *newCodes = new string[newCount];
    int *newVials = new int[newCount];
    int *newReceived = new int[newCount];
    int copyCount = oldCount < newCount ? oldCount : newCount;
    for (int i = 0; i < copyCount; i++) {
        newCodes[i] = codes[i];
        newVials[i] = vials[i];
        newReceived[i] = received[i];
    }
    delete[] codes; delete[] vials; delete[] received;
    codes = newCodes; vials = newVials; received = newReceived;
    return true;
}

// Saves the full inventory and count header; returns false if inventory.txt cannot be written.
bool saveInventory(const string codes[], const int vials[], const int received[], int count) {
    ofstream fout(INVENTORY_FILE.c_str());
    if (!fout) return false;
    fout << count << "\n";
    for (int i = 0; i < count; i++) fout << codes[i] << " " << vials[i] << " " << received[i] << "\n";
    fout.close();
    return true;
}

// Loads inventory into exact-sized dynamic parallel arrays, merging duplicate codes and rejecting invalid lines.
bool loadInventory(string *&codes, int *&vials, int *&received, int &count,
                   int &rejectedCount, int &auditSerial, const string &actor) {
    ifstream fin(INVENTORY_FILE.c_str());
    if (!fin) {
        cout << "Cannot open inventory.txt. Check that it is in the program folder.\n";
        return false;
    }
    int lineCount;
    if (!(fin >> lineCount) || lineCount < 0 || lineCount > MAX_BATCHES) {
        cout << "Invalid inventory header.\n";
        fin.close();
        return false;
    }
    delete[] codes; delete[] vials; delete[] received;
    codes = new string[lineCount];
    vials = new int[lineCount];
    received = new int[lineCount];
    count = 0; rejectedCount = 0;
    ofstream rejected(REJECTED_FILE.c_str());
    string code;
    int quantity, day;
    for (int line = 0; line < lineCount; line++) {
        if (!(fin >> code >> quantity >> day)) {
            rejectedCount++;
            if (rejected) rejected << "LINE-" << line + 1 << "|FORMAT\n";
            continue;
        }
        char supplier[4], expected;
        int vaccine, year, month, fridge;
        string error = decodeBatchQ(code, supplier, &vaccine, &year, &month, &fridge, &expected);
        code = trimAndUpper(code);
        if (error == "VALID" && quantity >= 0 && day >= RECEIVED_DAY_MIN && day <= RECEIVED_DAY_MAX) {
            int existing = findBatch(code, codes, count);
            if (existing >= 0) {
                codes[existing] = code;
                vials[existing] += quantity;
                if (day < received[existing]) received[existing] = day;
            } else {
                codes[count] = code; vials[count] = quantity; received[count] = day; count++;
            }
        } else {
            rejectedCount++;
            if (rejected) rejected << code << "|" << (error == "VALID" ? "DATA" : error) << "\n";
        }
    }
    fin.close();
    if (rejected) rejected.close();
    saveInventory(codes, vials, received, count);
    cout << "Inventory loaded: " << count << " batches; rejected lines: " << rejectedCount << ".\n";
    writeAudit(auditSerial, actor, "LOGIN", "inventory loaded");
    return true;
}

// Displays stock with vaccine, doses, received day and fridge; returns no value.
void showInventory(const string codes[], const int vials[], const int received[], int count) {
    cout << left << setw(22) << "Code" << setw(22) << "Vaccine" << right
         << setw(8) << "Vials" << setw(9) << "Doses" << setw(10) << "Received" << setw(8) << "Fridge" << "\n";
    cout << string(79, '-') << "\n";
    for (int i = 0; i < count; i++) {
        char supplier[4], expected;
        int vaccine, year, month, fridge;
        decodeBatchQ(codes[i], supplier, &vaccine, &year, &month, &fridge, &expected);
        cout << left << setw(22) << codes[i] << setw(22) << vaccineName(vaccine) << right
             << setw(8) << vials[i] << setw(9) << vials[i] * vaccineDoseCount(vaccine)
             << setw(10) << received[i] << setw(8) << fridge;
        if (vials[i] == 0) cout << " EMPTY";
        if (received[i] == HOLD_RECEIVED_DAY) cout << " HOLD";
        cout << "\n";
    }
}

// Adds a batch by growing each dynamic array; returns whether the batch was added.
bool addBatch(string *&codes, int *&vials, int *&received, int &count,
              const string &actor, int &auditSerial) {
    if (count >= MAX_BATCHES) { cout << "Batch capacity reached.\n"; return false; }
    string code;
    cout << "Batch code: ";
    getline(cin, code);
    char supplier[4], expected;
    int vaccine, year, month, fridge;
    string error = decodeBatchQ(code, supplier, &vaccine, &year, &month, &fridge, &expected);
    if (error != "VALID") {
        cout << "Rejected: " << error;
        if (error == "CHECK") cout << "; expected " << expected;
        cout << "\n";
        return false;
    }
    code = trimAndUpper(code);
    if (findBatch(code, codes, count) >= 0) { cout << "Batch already exists; use edit instead.\n"; return false; }
    int quantity = readInteger("Vials: ", 0, MAX_VIAL_COUNT);
    int day = readInteger("Received day (1-31): ", RECEIVED_DAY_MIN, RECEIVED_DAY_MAX);
    resizeInventory(codes, vials, received, count, count + 1);
    codes[count] = code; vials[count] = quantity; received[count] = day; count++;
    if (!saveInventory(codes, vials, received, count)) { cout << "Could not save inventory.\n"; return false; }
    cout << "Batch added.\n";
    writeAudit(auditSerial, actor, "ADD", code + " vials=" + to_string(quantity));
    return true;
}

// Changes the vial count for a selected batch and saves it; returns whether an edit occurred.
bool editBatch(string codes[], int vials[], int received[], int count,
               const string &actor, int &auditSerial) {
    string code;
    cout << "Code to edit: ";
    getline(cin, code);
    int index = findBatch(code, codes, count);
    if (index < 0) { cout << "Batch not found.\n"; return false; }
    int oldVials = vials[index];
    int newVials = readInteger("New vial count: ", 0, MAX_VIAL_COUNT);
    vials[index] = newVials;
    if (!saveInventory(codes, vials, received, count)) { vials[index] = oldVials; return false; }
    cout << "Batch updated from " << oldVials << " to " << newVials << " vials.\n";
    writeAudit(auditSerial, actor, "EDIT", codes[index] + " " + to_string(oldVials) + "->" + to_string(newVials));
    return true;
}

// Deletes a selected batch by shifting records left and shrinking arrays; returns whether deletion succeeded.
bool deleteBatch(string *&codes, int *&vials, int *&received, int &count,
                 const string &actor, int &auditSerial) {
    string code;
    cout << "Code to delete: ";
    getline(cin, code);
    int index = findBatch(code, codes, count);
    if (index < 0) { cout << "Batch not found.\n"; return false; }
    string removed = codes[index];
    for (int i = index; i < count - 1; i++) {
        codes[i] = codes[i + 1]; vials[i] = vials[i + 1]; received[i] = received[i + 1];
    }
    count--;
    resizeInventory(codes, vials, received, count + 1, count);
    if (!saveInventory(codes, vials, received, count)) return false;
    cout << "Batch deleted: " << removed << "\n";
    writeAudit(auditSerial, actor, "DELETE", removed);
    return true;
}

// ------------------------- MODULE 11 IMPLEMENTATION -------------------------

// Stores one stock change in a five-entry rolling undo history; returns no value.
void rememberStockChange(char undoType[], string undoCode[], int undoVials[], int undoDay[],
                         int undoPosition[], int &undoCount, char type, const string &code, int oldVials, int oldDay, int oldPosition) {
    if (undoCount == MAX_UNDO) {
        for (int i = 1; i < MAX_UNDO; i++) {
            undoType[i - 1] = undoType[i]; undoCode[i - 1] = undoCode[i];
            undoVials[i - 1] = undoVials[i]; undoDay[i - 1] = undoDay[i]; undoPosition[i - 1] = undoPosition[i];
        }
        undoCount--;
    }
    undoType[undoCount] = type; undoCode[undoCount] = code;
    undoVials[undoCount] = oldVials; undoDay[undoCount] = oldDay; undoPosition[undoCount] = oldPosition;
    undoCount++;
}

// Reverses the newest stock action, rewrites inventory and logs UNDO; returns success.
bool undoStockChange(string *&codes, int *&vials, int *&received, int &count,
                     char undoType[], string undoCode[], int undoVials[], int undoDay[], int undoPosition[],
                     int &undoCount, const string &actor, int &auditSerial) {
    if (undoCount == 0) { cout << "Nothing to undo in this session.\n"; return false; }
    int top = undoCount - 1;
    int index = findBatch(undoCode[top], codes, count);
    if (undoType[top] == 'A') {
        if (index >= 0) {
            for (int i = index; i < count - 1; i++) {
                codes[i] = codes[i + 1]; vials[i] = vials[i + 1]; received[i] = received[i + 1];
            }
            count--;
            resizeInventory(codes, vials, received, count + 1, count);
        }
    } else if (undoType[top] == 'E') {
        if (index >= 0) { vials[index] = undoVials[top]; received[index] = undoDay[top]; }
    } else if (undoType[top] == 'D') {
        if (count >= MAX_BATCHES) { cout << "Cannot restore: capacity reached.\n"; return false; }
        resizeInventory(codes, vials, received, count, count + 1);
        int position = undoPosition[top];
        if (position < 0) position = 0;
        if (position > count) position = count;
        for (int i = count; i > position; i--) { codes[i] = codes[i - 1]; vials[i] = vials[i - 1]; received[i] = received[i - 1]; }
        codes[position] = undoCode[top]; vials[position] = undoVials[top]; received[position] = undoDay[top]; count++;
    }
    if (!saveInventory(codes, vials, received, count)) return false;
    cout << "Undo completed: " << undoCode[top] << "\n";
    writeAudit(auditSerial, actor, "UNDO", undoCode[top]);
    undoCount--;
    return true;
}

// Displays at most the last fifteen audit entries in their original order; returns no value.
void showAuditLog() {
    ifstream fin(AUDIT_FILE.c_str());
    if (!fin) { cout << "No audit log is available.\n"; return; }
    string lines[MAX_LOG_LINES], line;
    int count = 0;
    while (getline(fin, line)) {
        if (count < MAX_LOG_LINES) lines[count++] = line;
        else {
            for (int i = 1; i < MAX_LOG_LINES; i++) lines[i - 1] = lines[i];
            lines[MAX_LOG_LINES - 1] = line;
        }
    }
    fin.close();
    for (int i = 0; i < count; i++) cout << lines[i] << "\n";
}

// ------------------------- MODULES 4 TO 10 AND 12 -------------------------

// Recursively matches a complete code against ? and * wildcards, ignoring case.
bool wildcardMatchQ(const string &pattern, const string &value, int p, int v) {
    if (p == (int)pattern.length()) return v == (int)value.length();
    if (pattern[p] == '*')
        return wildcardMatchQ(pattern, value, p + 1, v) ||
               (v < (int)value.length() && wildcardMatchQ(pattern, value, p, v + 1));
    if (v >= (int)value.length()) return false;
    if (pattern[p] == '?' || tolower((unsigned char)pattern[p]) == tolower((unsigned char)value[v]))
        return wildcardMatchQ(pattern, value, p + 1, v + 1);
    return false;
}

// Searches the inventory by substring, wildcard pattern, vaccine or batch status.
void searchInventory(const string codes[], const int vials[], const int received[], int count) {
    cout << "Search type: 1=code part, 2=pattern, 3=vaccine name, 4=status\n";
    int type = readInteger("Choice: ", 1, 4);
    string term;
    cout << "Search text: ";
    getline(cin, term);
    string wanted = lowerText(term);
    int matches = 0;
    for (int i = 0; i < count; i++) {
        bool match = false;
        char supplier[4], expected;
        int vaccine, year, month, fridge;
        decodeBatchQ(codes[i], supplier, &vaccine, &year, &month, &fridge, &expected);
        if (type == 1) {
            string code = lowerText(codes[i]);
            string part = lowerText(term);
            if (part.empty()) match = true;
            for (int a = 0; !match && a + (int)part.length() <= (int)code.length(); a++) {
                int b = 0;
                while (b < (int)part.length() && code[a + b] == part[b]) b++;
                if (b == (int)part.length()) match = true;
            }
        } else if (type == 2) match = wildcardMatchQ(wanted, lowerText(codes[i]), 0, 0);
        else if (type == 3) match = containsText(lowerText(VACCINE_NAMES[vaccine]), wanted);
        else {
            int months = monthsUntilExpiry(codes[i], "2612");
            string status = vials[i] == 0 ? "EMPTY" : (months <= 0 ? "EXPIRED" : (months <= 2 ? "NEAR-EXPIRY" : "OK"));
            match = lowerText(status) == wanted;
        }
        if (match) {
            showInventory(codes + i, vials + i, received + i, 1);
            matches++;
        }
    }
    cout << "Matches: " << matches << "\n";
}

// Loads, repairs and classifies all 72 fridge readings from temp_log.txt.
void readTemperatures(double temperatures[FRIDGE_COUNT][TEMP_SLOTS], char fridgeStatus[FRIDGE_COUNT]) {
    ifstream fin("temp_log.txt");
    if (!fin) {
        cout << "Cannot open temp_log.txt. Fridges treated as SENSOR-FAIL.\n";
        for (int r = 0; r < FRIDGE_COUNT; r++) {
            fridgeStatus[r] = 'F';
            for (int c = 0; c < TEMP_SLOTS; c++) temperatures[r][c] = 0.0;
        }
        return;
    }
    for (int r = 0; r < FRIDGE_COUNT; r++) {
        for (int c = 0; c < TEMP_SLOTS; c++) {
            if (!(fin >> temperatures[r][c])) temperatures[r][c] = -99.0;
        }
    }
    fin.close();
    for (int r = 0; r < FRIDGE_COUNT; r++) {
        bool repaired[TEMP_SLOTS];
        int failed = 0;
        for (int c = 0; c < TEMP_SLOTS; c++) {
            repaired[c] = temperatures[r][c] == -99.0 || temperatures[r][c] < TEMP_GLITCH_MIN;
            if (repaired[c]) failed++;
        }
        for (int c = 0; c < TEMP_SLOTS; c++) if (repaired[c]) {
            int before = c - 1, after = c + 1;
            while (before >= 0 && repaired[before]) before--;
            while (after < TEMP_SLOTS && repaired[after]) after++;
            if (before >= 0 && after < TEMP_SLOTS)
                temperatures[r][c] = (temperatures[r][before] + temperatures[r][after]) / 2.0;
            else if (before >= 0) temperatures[r][c] = temperatures[r][before];
            else if (after < TEMP_SLOTS) temperatures[r][c] = temperatures[r][after];
            else temperatures[r][c] = 5.0;
        }
        int streak = 0;
        bool compromised = false, warning = false;
        for (int c = 0; c < TEMP_SLOTS; c++) {
            if (temperatures[r][c] < TEMP_SAFE_MIN || temperatures[r][c] > TEMP_SAFE_MAX) {
                streak++;
                warning = true;
                if (streak >= OUT_OF_RANGE_STREAK_LIMIT) compromised = true;
            } else streak = 0;
            if (temperatures[r][c] > TEMP_COMPROMISE_MAX) compromised = true;
        }
        fridgeStatus[r] = failed >= SENSOR_FAIL_LIMIT ? 'F' : (compromised ? 'C' : (warning ? 'W' : 'O'));
    }
}

// Returns a fridge's status by one-based fridge number.
string getFridgeStatus(int fridgeNumber, const char fridgeStatus[FRIDGE_COUNT]) {
    if (fridgeNumber < 1 || fridgeNumber > FRIDGE_COUNT) return "UNKNOWN";
    char s = fridgeStatus[fridgeNumber - 1];
    if (s == 'C') return "COMPROMISED";
    if (s == 'F') return "SENSOR-FAIL";
    if (s == 'W') return "WARNING";
    return "OK";
}

// Prints repaired readings, daily summary and hottest time slot.
void showFridgeReport(double temperatures[FRIDGE_COUNT][TEMP_SLOTS], char fridgeStatus[FRIDGE_COUNT]) {
    double slotTotals[TEMP_SLOTS] = {};
    cout << left << setw(8) << "Fridge" << setw(9) << "Min" << setw(9) << "Max"
         << setw(9) << "Avg" << setw(14) << "Status" << "Day line\n";
    for (int r = 0; r < FRIDGE_COUNT; r++) {
        double minimum = temperatures[r][0], maximum = temperatures[r][0], total = 0.0;
        string line;
        for (int c = 0; c < TEMP_SLOTS; c++) {
            double x = temperatures[r][c];
            if (x < minimum) minimum = x;
            if (x > maximum) maximum = x;
            total += x;
            slotTotals[c] += x;
            char symbol = '.';
            if (x > TEMP_COMPROMISE_MAX) symbol = '!';
            else if (x > TEMP_SAFE_MAX) symbol = '+';
            else if (x < TEMP_SAFE_MIN) symbol = '-';
            line += symbol;
        }
        cout << left << setw(8) << r + 1 << fixed << setprecision(2)
             << setw(9) << minimum << setw(9) << maximum << setw(9) << total / TEMP_SLOTS
             << setw(14) << getFridgeStatus(r + 1, fridgeStatus) << line << "\n";
    }
    int hottest = 0;
    for (int c = 1; c < TEMP_SLOTS; c++) if (slotTotals[c] > slotTotals[hottest]) hottest = c;
    cout << "Hottest time: " << setfill('0') << setw(2) << hottest * 2 << ":00"
         << setfill(' ') << ", average " << fixed << setprecision(2)
         << slotTotals[hottest] / FRIDGE_COUNT << "\n";
}

// Calculates the month difference between a batch expiry and the selected month.
int monthsUntilExpiry(const string &code, const string &currentMonth) {
    char supplier[4], expected;
    int vaccine, year, month, fridge;
    if (decodeBatchQ(code, supplier, &vaccine, &year, &month, &fridge, &expected) != "VALID") return -999;
    int cy = (currentMonth[0] - '0') * 10 + currentMonth[1] - '0';
    int cm = (currentMonth[2] - '0') * 10 + currentMonth[3] - '0';
    return (year * 12 + month) - (cy * 12 + cm);
}

// Displays expiry, fridge condition, quarantine reason and usable/quarantined totals.
void showStockHealth(const string codes[], const int vials[], const int received[], int count,
                     const string &currentMonth, const char fridgeStatus[FRIDGE_COUNT]) {
    int usable[VACCINE_COUNT] = {}, quarantined[VACCINE_COUNT] = {};
    cout << left << setw(22) << "Code" << setw(8) << "Vials" << setw(8) << "Months"
         << setw(16) << "Expiry" << setw(16) << "Fridge" << "Result / reason\n";
    for (int i = 0; i < count; i++) {
        char supplier[4], expected;
        int v, y, m, f;
        decodeBatchQ(codes[i], supplier, &v, &y, &m, &f, &expected);
        int leftMonths = monthsUntilExpiry(codes[i], currentMonth);
        string expiry = leftMonths <= 0 ? "EXPIRED" : (leftMonths <= 2 ? "NEAR-EXPIRY" : "OK");
        string fridge = getFridgeStatus(f, fridgeStatus);
        string reason = "USABLE";
        if (leftMonths <= 0) reason = "EXPIRED";
        else if (fridge == "COMPROMISED") reason = "COMPROMISED FRIDGE";
        else if (fridge == "SENSOR-FAIL") reason = "SENSOR-FAIL";
        else if (vials[i] == 0) reason = "EMPTY";
        if (reason == "USABLE") usable[v] += vials[i];
        else quarantined[v] += vials[i];
        cout << left << setw(22) << codes[i] << setw(8) << vials[i] << setw(8) << leftMonths
             << setw(16) << expiry << setw(16) << fridge << reason << "\n";
    }
    cout << "\nVaccine summary\n";
    for (int v = 0; v < VACCINE_COUNT; v++)
        cout << VACCINE_NAMES[v] << ": usable " << usable[v] << " (" << usable[v] * VACCINE_DOSES[v]
             << " doses), quarantined " << quarantined[v] << " (" << quarantined[v] * VACCINE_DOSES[v] << " doses)\n";
}

// Reads BHU records and aggregates repeated requests in a fixed 5x5 demand array.
void loadBHUData(string names[BHU_COUNT], int population[BHU_COUNT], int days[BHU_COUNT],
                 int demand[BHU_COUNT][VACCINE_COUNT]) {
    for (int i = 0; i < BHU_COUNT; i++) {
        names[i] = ""; population[i] = 0; days[i] = 0;
        for (int j = 0; j < VACCINE_COUNT; j++) demand[i][j] = 0;
    }
    ifstream bhus("bhus.txt");
    int index;
    while (bhus >> index && index >= 1 && index <= BHU_COUNT)
        bhus >> names[index - 1] >> population[index - 1] >> days[index - 1];
    bhus.close();
    ifstream requests("requests.txt");
    int bhu, vaccine, doses;
    while (requests >> bhu >> vaccine >> doses)
        if (bhu >= 1 && bhu <= BHU_COUNT && vaccine >= 1 && vaccine <= VACCINE_COUNT && doses > 0)
            demand[bhu - 1][vaccine - 1] += doses;
    requests.close();
}

// Displays BHU priority scores and the dose demand table.
void showBHUDemand(const string names[BHU_COUNT], const int population[BHU_COUNT],
                   const int days[BHU_COUNT], const int demand[BHU_COUNT][VACCINE_COUNT]) {
    int order[BHU_COUNT], score[BHU_COUNT];
    for (int i = 0; i < BHU_COUNT; i++) {
        order[i] = i;
        score[i] = population[i] / 1000 + 2 * days[i];
    }
    for (int i = 0; i < BHU_COUNT; i++) for (int j = i + 1; j < BHU_COUNT; j++)
        if (score[order[j]] > score[order[i]] ||
            (score[order[j]] == score[order[i]] && order[j] < order[i])) {
            int t = order[i]; order[i] = order[j]; order[j] = t;
        }
    cout << "Serving order:\n";
    for (int i = 0; i < BHU_COUNT; i++)
        cout << i + 1 << ". " << names[order[i]] << " (" << score[order[i]] << ")\n";
    cout << "\nDemand in doses\n";
    for (int i = 0; i < BHU_COUNT; i++) {
        int total = 0;
        cout << left << setw(14) << names[i];
        for (int v = 0; v < VACCINE_COUNT; v++) { cout << setw(8) << demand[i][v]; total += demand[i][v]; }
        cout << total << "\n";
    }
}

// Creates the monthly allocation file using reserves, priorities and vaccine availability.
void allocateStock(const string codes[], const int vials[], const int received[], int count) {
    string month;
    cout << "Enter month for allocation (YYMM): ";
    getline(cin, month);
    if (!validMonth(month)) { cout << "Invalid month.\n"; return; }
    string filename = "allocation_" + month + ".txt";
    ifstream existing(filename.c_str());
    if (existing) { cout << "Allocation already exists:\n"; string line; while (getline(existing, line)) cout << line << "\n"; return; }
    existing.close();
    string names[BHU_COUNT]; int population[BHU_COUNT], days[BHU_COUNT];
    int demand[BHU_COUNT][VACCINE_COUNT];
    loadBHUData(names, population, days, demand);
    double temps[FRIDGE_COUNT][TEMP_SLOTS]; char fridgeStatus[FRIDGE_COUNT];
    readTemperatures(temps, fridgeStatus);
    int available[VACCINE_COUNT] = {}, reserve[VACCINE_COUNT] = {};
    int batchVaccine[MAX_BATCHES], batchFridge[MAX_BATCHES], batchExpiry[MAX_BATCHES];
    for (int i = 0; i < count; i++) {
        char supplier[4], expected; int v, y, m, f;
        decodeBatchQ(codes[i], supplier, &v, &y, &m, &f, &expected);
        batchVaccine[i] = v; batchFridge[i] = f;
        batchExpiry[i] = y * 12 + m;
        int months = monthsUntilExpiry(codes[i], month);
        string fs = getFridgeStatus(f, fridgeStatus);
        if (months > 0 && fs != "COMPROMISED" && fs != "SENSOR-FAIL" && received[i] != HOLD_RECEIVED_DAY)
            available[v] += vials[i];
    }
    for (int v = 0; v < VACCINE_COUNT; v++) reserve[v] = available[v] * RESERVE_PERCENT / 100;
    int score[BHU_COUNT], order[BHU_COUNT];
    for (int b = 0; b < BHU_COUNT; b++) { score[b] = population[b] / 1000 + 2 * days[b]; order[b] = b; }
    for (int i = 0; i < BHU_COUNT; i++) for (int j = i + 1; j < BHU_COUNT; j++)
        if (score[order[j]] > score[order[i]] || (score[order[j]] == score[order[i]] && order[j] < order[i])) {
            int t = order[i]; order[i] = order[j]; order[j] = t;
        }
    ofstream out(filename.c_str());
    if (!out) { cout << "Cannot create allocation file.\n"; return; }
    for (int v = 0; v < VACCINE_COUNT; v++) out << "RESERVE " << VACCINE_NAMES[v] << " " << reserve[v] << "\n";
    for (int oi = 0; oi < BHU_COUNT; oi++) {
        int b = order[oi];
        for (int v = 0; v < VACCINE_COUNT; v++) if (demand[b][v] > 0) {
            int needed = (demand[b][v] + VACCINE_DOSES[v] - 1) / VACCINE_DOSES[v];
            int canGive = available[v] - reserve[v];
            int given = 0; string status;
            if (canGive >= needed) { given = needed; status = "FULL"; }
            else if (canGive <= 0) status = "STOCK-OUT";
            else if (canGive < needed / 5) status = "DEFERRED";
            else { given = canGive; status = "PARTIAL"; }
            if (given > 0) available[v] -= given;
            out << "REQUEST " << b + 1 << " " << v + 1 << " " << demand[b][v] << " "
                << needed << " " << given << " " << status << "\n";
            cout << names[b] << " | " << VACCINE_NAMES[v] << " | doses " << demand[b][v]
                 << " | needed " << needed << " | given " << given << " | " << status << "\n";
        }
    }
    out.close();
    cout << "Allocation saved to " << filename << ".\n";
}

// Recursive search tries all box-size combinations and records the minimum box count.
void packFrostQ(int remainingVials, int largeCount, int mediumCount, int smallCount,
                int boxCount, int emptyPlaces, int *bestBoxCount, int *bestEmptyPlaces,
                int *bestLarge, int *bestMedium, int *bestSmall) {
    if (remainingVials <= 0) {
        int unused = -remainingVials;
        int totalEmpty = emptyPlaces + unused;
        if (boxCount < *bestBoxCount || (boxCount == *bestBoxCount && totalEmpty < *bestEmptyPlaces)) {
            *bestBoxCount = boxCount; *bestEmptyPlaces = totalEmpty;
            *bestLarge = largeCount; *bestMedium = mediumCount; *bestSmall = smallCount;
        }
        return;
    }
    if (boxCount >= *bestBoxCount) return;
    packFrostQ(remainingVials - BOX_LARGE_SIZE, largeCount + 1, mediumCount, smallCount,
               boxCount + 1, emptyPlaces, bestBoxCount, bestEmptyPlaces, bestLarge, bestMedium, bestSmall);
    packFrostQ(remainingVials - BOX_MEDIUM_SIZE, largeCount, mediumCount + 1, smallCount,
               boxCount + 1, emptyPlaces, bestBoxCount, bestEmptyPlaces, bestLarge, bestMedium, bestSmall);
    packFrostQ(remainingVials - BOX_SMALL_SIZE, largeCount, mediumCount, smallCount + 1,
               boxCount + 1, emptyPlaces, bestBoxCount, bestEmptyPlaces, bestLarge, bestMedium, bestSmall);
}

// Calculates the fewest boxes and minimum empty places for a requested vial count.
void calculateBoxes(int vialCount) {
    if (vialCount == 0) { cout << "No boxes needed.\n"; return; }
    int bestBoxCount = BOX_SEARCH_INITIAL, bestEmptyPlaces = BOX_SEARCH_INITIAL;
    int bestLarge = 0, bestMedium = 0, bestSmall = 0;
    packFrostQ(vialCount, 0, 0, 0, 0, 0, &bestBoxCount, &bestEmptyPlaces,
               &bestLarge, &bestMedium, &bestSmall);
    cout << "Boxes: " << bestBoxCount << " (Large " << bestLarge << ", Medium " << bestMedium
         << ", Small " << bestSmall << "), empty places " << bestEmptyPlaces << "\n";
}

// Recursively checks every stop order and selects the shortest round trip.
void routePermutationQ(const int routeNodes[], int nodeCount, int depth, bool used[],
                       int currentRoute[], int bestRoute[], double currentDistance,
                       double *bestDistance, const int distances[DISTANCE_SIZE][DISTANCE_SIZE]) {
    if (depth == nodeCount) {
        double total = currentDistance + distances[currentRoute[nodeCount - 1]][0];
        if (total < *bestDistance) {
            *bestDistance = total;
            for (int i = 0; i < nodeCount; i++) bestRoute[i] = currentRoute[i];
        }
        return;
    }
    for (int i = 0; i < nodeCount; i++) if (!used[i]) {
        int previous = depth == 0 ? 0 : currentRoute[depth - 1];
        used[i] = true; currentRoute[depth] = routeNodes[i];
        routePermutationQ(routeNodes, nodeCount, depth + 1, used, currentRoute, bestRoute,
                          currentDistance + distances[previous][routeNodes[i]], bestDistance, distances);
        used[i] = false;
    }
}

// Plans shortest routes for the BHUs listed in the current allocation file.
void planTrips(const int distances[DISTANCE_SIZE][DISTANCE_SIZE]) {
    cout << "Enter allocation month (YYMM): ";
    string month; getline(cin, month);
    if (!validMonth(month)) { cout << "Invalid month.\n"; return; }
    ifstream allocation(("allocation_" + month + ".txt").c_str());
    if (!allocation) { cout << "Run allocation first.\n"; return; }
    string line; int nodes[BHU_COUNT], nodeCount = 0, totalVials[BHU_COUNT] = {};
    while (getline(allocation, line)) {
        if (line.length() >= 8 && line.substr(0, 8) == "REQUEST ") {
            int b, v, doses, needed, given; string status;
            // Parse the fixed request record without stringstream.
            int values[5] = {}, found = 0, pos = 8;
            while (pos < (int)line.length() && found < 5) {
                while (pos < (int)line.length() && line[pos] == ' ') pos++;
                int value = 0;
                while (pos < (int)line.length() && isdigit((unsigned char)line[pos])) value = value * 10 + line[pos++] - '0';
                values[found++] = value;
            }
            b = values[0]; given = values[4];
            if (b >= 1 && b <= BHU_COUNT) totalVials[b - 1] += given;
        }
    }
    allocation.close();
    int distancesLocal[DISTANCE_SIZE][DISTANCE_SIZE];
    for (int r = 0; r < DISTANCE_SIZE; r++) for (int c = 0; c < DISTANCE_SIZE; c++) distancesLocal[r][c] = distances[r][c];
    string names[BHU_COUNT]; int pop[BHU_COUNT], days[BHU_COUNT], demand[BHU_COUNT][VACCINE_COUNT];
    loadBHUData(names, pop, days, demand);
    for (int b = 0; b < BHU_COUNT; b++) if (totalVials[b] > 0) nodes[nodeCount++] = b + 1;
    ofstream out(("dispatch_" + month + ".txt").c_str());
    int start = 0, trip = 1, grandKm = 0;
    while (start < nodeCount) {
        int group[BHU_COUNT], n = 0, load = 0;
        while (start < nodeCount && load + totalVials[nodes[start] - 1] <= VAN_CAPACITY_VIALS) {
            group[n++] = nodes[start];
            load += totalVials[nodes[start] - 1];
            start++;
        }
        if (n == 0) { group[n++] = nodes[start]; load = totalVials[nodes[start] - 1]; start++; }
        bool used[BHU_COUNT] = {}; int current[BHU_COUNT] = {}, best[BHU_COUNT] = {};
        double bestDistance = 1.0e12;
        routePermutationQ(group, n, 0, used, current, best, 0.0, &bestDistance, distancesLocal);
        double hours = bestDistance / VAN_KMPH_Z + STOP_HOURS_Z * n;
        cout << "Trip " << trip << ": ";
        for (int i = 0; i < n; i++) { if (i) cout << " -> "; cout << names[best[i] - 1]; }
        cout << " -> Depot | vials " << load << " | km " << bestDistance << " | hours " << fixed << setprecision(2) << hours;
        if (n == 1 && hours > TRIP_HOUR_LIMIT_Z) cout << " | SPECIAL VAN";
        cout << "\n";
        if (out) out << "TRIP " << trip << " VIALS " << load << " KM " << bestDistance << " HOURS " << hours << "\n";
        grandKm += (int)bestDistance;
        trip++;
    }
    out.close();
    cout << "Dispatch route plan saved. Confirm dispatch? (Y/N): ";
    string answer; getline(cin, answer);
    if (answer == "Y" || answer == "y") cout << "Route confirmed. Check inventory before physical dispatch.\n";
    else cout << "Dispatch not confirmed.\n";
}

// Generates monthly stock and BHU rankings without changing original inventory order.
void generateMonthlyReport(const string codes[], const int vials[], const int received[], int count,
                           const string &currentMonth) {
    string filename = "report_" + currentMonth + ".txt";
    ofstream out(filename.c_str());
    if (!out) { cout << "Cannot create report file.\n"; return; }
    double temps[FRIDGE_COUNT][TEMP_SLOTS]; char statuses[FRIDGE_COUNT];
    readTemperatures(temps, statuses);
    int namesCount = count;
    int *ranked = new int[namesCount > 0 ? namesCount : 1];
    for (int i = 0; i < namesCount; i++) ranked[i] = i;
    for (int i = 0; i < namesCount; i++) for (int j = i + 1; j < namesCount; j++)
        if (vials[ranked[j]] > vials[ranked[i]]) { int t = ranked[i]; ranked[i] = ranked[j]; ranked[j] = t; }
    cout << "MONTHLY REPORT " << currentMonth << "\n";
    out << "MONTHLY REPORT " << currentMonth << "\n";
    out << "Fridge status\n";
    for (int f = 1; f <= FRIDGE_COUNT; f++) out << f << " " << getFridgeStatus(f, statuses) << "\n";
    out << "Batches ranked by doses held\n";
    for (int i = 0; i < namesCount; i++) {
        int k = ranked[i]; char supplier[4], expected; int v, y, m, f;
        decodeBatchQ(codes[k], supplier, &v, &y, &m, &f, &expected);
        out << codes[k] << " " << vials[k] * VACCINE_DOSES[v] << "\n";
    }
    out << "Report sealed: QCS-7\n";
    out.close();
    for (int i = 0; i < namesCount; i++) {
        int k = ranked[i]; char supplier[4], expected; int v, y, m, f;
        decodeBatchQ(codes[k], supplier, &v, &y, &m, &f, &expected);
        cout << codes[k] << " " << vials[k] * VACCINE_DOSES[v] << " doses\n";
    }
    delete[] ranked;
    cout << "Report saved to " << filename << ".\n";
}

// ------------------------- MENUS AND MAIN -------------------------

// Displays only menu choices permitted for the supplied role; returns no value.
void showMenu(char role) {
    cout << "\n========== COLD CHAIN DEPOT ==========\n";
    if (role == 'V') {
        cout << "8. Search inventory\n16. Generate report\n0. Logout\n";
        return;
    }
    cout << "1. View inventory\n";
    if (role == 'A' || role == 'S') {
        cout << "2. Add batch\n3. Edit batch\n4. Delete batch\n5. Undo stock change\n";
    }
    cout << "6. Decode a batch code\n";
    if (role == 'A' || role == 'S') cout << "7. Load/reload inventory\n";
    cout << "8. Search inventory\n9. Fridge report\n10. Stock health\n11. BHU demand\n";
    if (role == 'A') cout << "12. Add user\n13. Unlock user\n14. List users\n15. View audit log\n";
    cout << "16. Generate report\n17. Box calculator\n18. Allocate stock\n19. Plan trips\n0. Logout\n";
}

// Runs inventory actions and records before-images for undo; returns no value.
void runInventoryMenu(char role, string *&codes, int *&vials, int *&received, int &count,
                      char undoType[], string undoCode[], int undoVials[], int undoDay[], int undoPosition[],
                      int &undoCount, const string &actor, int &auditSerial, int choice) {
    if (choice == 1) showInventory(codes, vials, received, count);
    else if (choice == 2 && (role == 'A' || role == 'S')) {
        string code; cout << "Code to add: "; getline(cin, code);
        char supplier[4], expected; int vaccine, year, month, fridge;
        string error = decodeBatchQ(code, supplier, &vaccine, &year, &month, &fridge, &expected);
        if (error != "VALID") { cout << "Rejected: " << error << "\n"; return; }
        code = trimAndUpper(code);
        if (findBatch(code, codes, count) >= 0 || count >= MAX_BATCHES) { cout << "Duplicate or capacity reached.\n"; return; }
        int quantity = readInteger("Vials: ", 0, MAX_VIAL_COUNT);
        int day = readInteger("Received day: ", RECEIVED_DAY_MIN, RECEIVED_DAY_MAX);
        resizeInventory(codes, vials, received, count, count + 1);
        codes[count] = code; vials[count] = quantity; received[count] = day; count++;
        saveInventory(codes, vials, received, count);
        rememberStockChange(undoType, undoCode, undoVials, undoDay, undoPosition, undoCount, 'A', code, 0, 0, -1);
        writeAudit(auditSerial, actor, "ADD", code);
        cout << "Batch added.\n";
    } else if (choice == 3 && (role == 'A' || role == 'S')) {
        string code; cout << "Code to edit: "; getline(cin, code);
        int index = findBatch(code, codes, count);
        if (index < 0) { cout << "Batch not found.\n"; return; }
        int old = vials[index], day = received[index];
        int quantity = readInteger("New vial count: ", 0, MAX_VIAL_COUNT);
        vials[index] = quantity;
        saveInventory(codes, vials, received, count);
        rememberStockChange(undoType, undoCode, undoVials, undoDay, undoPosition, undoCount, 'E', codes[index], old, day, index);
        writeAudit(auditSerial, actor, "EDIT", codes[index]);
        cout << "Batch edited.\n";
    } else if (choice == 4 && (role == 'A' || role == 'S')) {
        string code; cout << "Code to delete: "; getline(cin, code);
        int index = findBatch(code, codes, count);
        if (index < 0) { cout << "Batch not found.\n"; return; }
        string oldCode = codes[index]; int old = vials[index], day = received[index];
        for (int i = index; i < count - 1; i++) { codes[i] = codes[i + 1]; vials[i] = vials[i + 1]; received[i] = received[i + 1]; }
        count--; resizeInventory(codes, vials, received, count + 1, count);
        saveInventory(codes, vials, received, count);
        rememberStockChange(undoType, undoCode, undoVials, undoDay, undoPosition, undoCount, 'D', oldCode, old, day, index);
        writeAudit(auditSerial, actor, "DELETE", oldCode);
        cout << "Batch deleted.\n";
    } else if (choice == 5 && (role == 'A' || role == 'S')) {
        undoStockChange(codes, vials, received, count, undoType, undoCode, undoVials, undoDay, undoPosition,
                        undoCount, actor, auditSerial);
    } else cout << "That action is not allowed for this role.\n";
}

// Starts the login loop, then role-controlled menu; main contains no business logic.
int main() {
    string usernames[MAX_USERS], passwords[MAX_USERS];
    char roles[MAX_USERS];
    int attempts[MAX_USERS], userCount = 0;
    string *codes = nullptr;
    int *vials = nullptr, *received = nullptr;
    int count = 0, rejectedCount = 0;
    char undoType[MAX_UNDO];
    string undoCode[MAX_UNDO];
    int undoVials[MAX_UNDO], undoDay[MAX_UNDO], undoPosition[MAX_UNDO], undoCount = 0;
    int auditSerial = readAuditSerial();

    if (!loadUsers(usernames, passwords, roles, attempts, userCount)) {
        cout << "Cannot open users.txt. Put users.txt beside the executable.\n";
        return 1;
    }

    bool running = true;
    while (running) {
        int totalFailures = 0;
        string activeUser, currentMonth;
        char activeRole = 'V';
        if (!loginUser(usernames, passwords, roles, attempts, userCount,
                       activeUser, activeRole, totalFailures, auditSerial)) break;
        askMonth(currentMonth);
        if (codes == nullptr) {
            if (!loadInventory(codes, vials, received, count, rejectedCount, auditSerial, activeUser))
                cout << "Inventory is not loaded; you may still use login options.\n";
        }

        bool loggedIn = true;
        while (loggedIn) {
            showMenu(activeRole);
            int choice = readInteger("Select option: ", 0, 19);
            if (choice == 0) {
                writeAudit(auditSerial, activeUser, "LOGIN", "logout");
                loggedIn = false;
            } else if (choice == 1) {
                if (codes) showInventory(codes, vials, received, count);
                else cout << "Inventory is unavailable.\n";
            } else if (choice >= 2 && choice <= 5) {
                if (activeRole == 'A' || activeRole == 'S')
                    runInventoryMenu(activeRole, codes, vials, received, count, undoType, undoCode,
                                     undoVials, undoDay, undoPosition, undoCount, activeUser, auditSerial, choice);
                else cout << "Access denied.\n";
            } else if (choice == 6) {
                string code; cout << "Batch code: "; getline(cin, code);
                char supplier[4], expected; int vaccine, year, month, fridge;
                string status = decodeBatchQ(code, supplier, &vaccine, &year, &month, &fridge, &expected);
                if (status == "VALID")
                    cout << "Valid: Supplier " << supplier << ", " << vaccineName(vaccine)
                         << ", expires " << setw(2) << setfill('0') << month << "/" << year
                         << ", Fridge " << fridge << "\n" << setfill(' ');
                else {
                    cout << status;
                    if (status == "CHECK") cout << "; expected check letter " << expected;
                    cout << "\n";
                }
            } else if (choice == 7 && (activeRole == 'A' || activeRole == 'S')) {
                loadInventory(codes, vials, received, count, rejectedCount, auditSerial, activeUser);
            } else if (choice == 8) {
                searchInventory(codes, vials, received, count);
            } else if (choice == 9) {
                double temperatures[FRIDGE_COUNT][TEMP_SLOTS]; char fridgeStatus[FRIDGE_COUNT];
                readTemperatures(temperatures, fridgeStatus);
                showFridgeReport(temperatures, fridgeStatus);
            } else if (choice == 10) {
                char fridgeStatus[FRIDGE_COUNT];
                for (int i = 0; i < FRIDGE_COUNT; i++) fridgeStatus[i] = 'O';
                showStockHealth(codes, vials, received, count, currentMonth, fridgeStatus);
            } else if (choice == 11) {
                string names[BHU_COUNT]; int population[BHU_COUNT], days[BHU_COUNT];
                int demand[BHU_COUNT][VACCINE_COUNT];
                loadBHUData(names, population, days, demand);
                showBHUDemand(names, population, days, demand);
            } else if (choice == 12 && activeRole == 'A') {
                addUser(usernames, passwords, roles, attempts, userCount, activeUser, auditSerial);
            } else if (choice == 13 && activeRole == 'A') {
                unlockUser(usernames, roles, attempts, userCount, activeUser, auditSerial);
                saveUsers(usernames, passwords, roles, attempts, userCount);
            } else if (choice == 14 && activeRole == 'A') {
                listUsers(usernames, roles, attempts, userCount);
            } else if (choice == 15 && activeRole == 'A') {
                showAuditLog();
            } else if (choice == 16) {
                generateMonthlyReport(codes, vials, received, count, currentMonth);
            } else if (choice == 17) {
                int n = readInteger("Number of vials: ", 0, MAX_VIAL_COUNT);
                calculateBoxes(n);
            } else if (choice == 18 && (activeRole == 'A' || activeRole == 'S')) {
                allocateStock(codes, vials, received, count);
            } else if (choice == 19 && (activeRole == 'A' || activeRole == 'S')) {
                int distances[DISTANCE_SIZE][DISTANCE_SIZE];
                ifstream df("distances.txt");
                bool good = (bool)df;
                for (int r = 0; r < DISTANCE_SIZE && good; r++)
                    for (int c = 0; c < DISTANCE_SIZE; c++) if (!(df >> distances[r][c])) good = false;
                df.close();
                if (good) planTrips(distances);
                else cout << "Cannot read distances.txt.\n";
            } else cout << "Invalid option or access denied.\n";
        }
    }

    delete[] codes;
    delete[] vials;
    delete[] received;
    return 0;
}
