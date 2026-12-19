// MODULE 4 CONSTANTS
const char Wildcard_Digit = '#';
const char Wildcard_Any = '?';
const char Wildcard_Multi = '*';

// MODULE 4 PROTOTYPES
string toUpperStr(const string& text);
bool containsNamePart(const string& workerName, const string& query);
bool matchTagPatternRecursive(const string& tag, const string& pattern, int tIdx, int pIdx);
void printWorkerTableHeaderM4();
void printWorkerRowM4(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate);
void searchByNamePart(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount);
void searchByTagPattern(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount);
void searchBySkillName(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount);
void searchByFitnessStatus(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount, const string& sessionDate);
void runModule4Menu(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount, const string& sessionDate);

// Converts a string to uppercase using a manual loop.
// Parameters: text string.
// Returns: uppercase copy of text.
string toUpperStr(const string& text) {
    string res = text;
    for (int i = 0; res[i] != '\0'; i++) {
        res[i] = toupper(res[i]);
    }
    return res;
}

// Checks if workerName contains query (case-insensitive, space equals underscore) without find().
// Parameters: workerName from registry, query typed by user.
// Returns: true if query is found inside workerName, false otherwise.
bool containsNamePart(const string& workerName, const string& query) {
    string normName = toUpperStr(workerName);
    string normQuery = toUpperStr(query);

    for (int i = 0; normName[i] != '\0'; i++) {
        if (normName[i] == '_') normName[i] = ' ';
    }
    for (int i = 0; normQuery[i] != '\0'; i++) {
        if (normQuery[i] == '_') normQuery[i] = ' ';
    }

    int nLen = (int)normName.length();
    int qLen = (int)normQuery.length();
    if (qLen == 0 || qLen > nLen) return false;

    for (int i = 0; i <= nLen - qLen; i++) {
        bool match = true;
        for (int j = 0; j < qLen; j++) {
            if (normName[i + j] != normQuery[j]) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

// Recursively matches a full tag against a wildcard pattern (#=digit, ?=any char, *=any sequence).
// Parameters: uppercase tag, uppercase pattern, current tag index tIdx, current pattern index pIdx.
// Returns: true if the entire tag matches the pattern, false otherwise.
bool matchTagPatternRecursive(const string& tag, const string& pattern, int tIdx, int pIdx) {
    int tLen = (int)tag.length();
    int pLen = (int)pattern.length();

    if (pIdx == pLen) {
        return (tIdx == tLen);
    }
    if (pattern[pIdx] == Wildcard_Multi) {
        if (matchTagPatternRecursive(tag, pattern, tIdx, pIdx + 1)) {
            return true;
        }
        if (tIdx < tLen && matchTagPatternRecursive(tag, pattern, tIdx + 1, pIdx)) {
            return true;
        }
        return false;
    }
    if (tIdx == tLen) {
        return false;
    }
    if (pattern[pIdx] == Wildcard_Digit) {
        if (isdigit(tag[tIdx])) {
            return matchTagPatternRecursive(tag, pattern, tIdx + 1, pIdx + 1);
        }
        return false;
    }
    if (pattern[pIdx] == Wildcard_Any || pattern[pIdx] == tag[tIdx]) {
        return matchTagPatternRecursive(tag, pattern, tIdx + 1, pIdx + 1);
    }
    return false;
}

// Prints the aligned Module 3-style table header for search results.
// Parameters: none.
// Returns: void.
void printWorkerTableHeaderM4() {
    cout << left
         << setw(16) << "Tag"
         << setw(22) << "Name"
         << setw(8) << "Shift"
         << setw(16) << "Skill"
         << setw(8) << "Hours"
         << setw(14) << "Last Medical" << endl;
    cout << setfill('-') << setw(84) << "" << setfill(' ') << endl;
}

// Prints a single worker row in Module 3 table format.
// Parameters: tag, name, shift, skill, hours, medDate.
// Returns: void.
void printWorkerRowM4(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate) {
    string cleanName = name;
    for (int j = 0; cleanName[j] != '\0'; j++) {
        if (cleanName[j] == '_') cleanName[j] = ' ';
    }
    string skillText = (skill >= Min_Skill && skill <= Max_Skill) ? Skill_Level[skill - 1] : "Unknown";
    string formattedDate = (medDate.length() == Date_Length) ? (medDate.substr(0, 2) + "/" + medDate.substr(2, 2)) : medDate;

    cout << left
         << setw(16) << tag
         << setw(22) << cleanName
         << setw(8) << shift
         << setw(16) << skillText
         << setw(8) << hours
         << setw(14) << formattedDate << endl;
}

// Searches workers by partial name (R4.1).
// Parameters: worker parallel arrays and workerCount.
// Returns: void.
void searchByNamePart(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount) {
    string query;
    cout << "Enter part of worker name: ";
    getline(cin >> ws, query);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (containsNamePart(names[i], query)) {
            if (matches == 0) printWorkerTableHeaderM4();
            printWorkerRowM4(tags[i], names[i], shifts[i], skills[i], hours[i], medDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No matching workers found." << endl;
    else cout << "Total matches: " << matches << endl;
}

// Searches workers by recursive wildcard tag pattern (R4.2, R4.3).
// Parameters: worker parallel arrays and workerCount.
// Returns: void.
void searchByTagPattern(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount) {
    string pattern;
    cout << "Enter tag pattern (#=digit, ?=any char, *=any chars): ";
    getline(cin >> ws, pattern);
    pattern = toUpperStr(pattern);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (matchTagPatternRecursive(toUpperStr(tags[i]), pattern, 0, 0)) {
            if (matches == 0) printWorkerTableHeaderM4();
            printWorkerRowM4(tags[i], names[i], shifts[i], skills[i], hours[i], medDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No matching workers found." << endl;
    else cout << "Total matches: " << matches << endl;
}

// Searches workers by skill name (R4.4).
// Parameters: worker parallel arrays and workerCount.
// Returns: void.
void searchBySkillName(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount) {
    string targetSkill;
    cout << "Enter skill name (Helper, Loader, Driller, Blaster, Foreman): ";
    getline(cin >> ws, targetSkill);
    targetSkill = toUpperStr(targetSkill);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (skills[i] >= Min_Skill && skills[i] <= Max_Skill) {
            if (toUpperStr(Skill_Level[skills[i] - 1]) == targetSkill) {
                if (matches == 0) printWorkerTableHeaderM4();
                printWorkerRowM4(tags[i], names[i], shifts[i], skills[i], hours[i], medDates[i]);
                matches++;
            }
        }
    }
    if (matches == 0) cout << "No matching workers found." << endl;
    else cout << "Total matches: " << matches << endl;
}

// Searches workers by fitness status using Module 6 functions (R4.5).
// Parameters: worker parallel arrays, workerCount, and sessionDate (DDMM).
// Returns: void.
void searchByFitnessStatus(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount, const string& sessionDate) {
    string targetStatus;
    cout << "Enter fitness status (FIT, MEDICAL-SOON, MEDICAL-DUE, REST): ";
    getline(cin >> ws, targetStatus);
    targetStatus = toUpperStr(targetStatus);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        int medDays = getDaysSinceMedical(medDates[i], sessionDate);
        if (getFitnessStatus(medDays, hours[i]) == targetStatus) {
            if (matches == 0) printWorkerTableHeaderM4();
            printWorkerRowM4(tags[i], names[i], shifts[i], skills[i], hours[i], medDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No matching workers found." << endl;
    else cout << "Total matches: " << matches << endl;
}

// Displays and runs the Module 4 Worker Search menu with safe numeric input handling.
// Parameters: worker parallel arrays, workerCount, and sessionDate.
// Returns: void.
void runModule4Menu(const string* tags, const string* names, const char* shifts, const int* skills, const int* hours, const string* medDates, int workerCount, const string& sessionDate) {
    if (workerCount <= 0) {
        cout << "No workers registered..." << endl;
        return;
    }

    int choice = -1;
    do {
        cout << endl << "=== MODULE 4: WORKER SEARCH MENU ===" << endl;
        cout << "1. Search by Name Part" << endl;
        cout << "2. Search by Tag Pattern" << endl;
        cout << "3. Search by Skill Name" << endl;
        cout << "4. Search by Fitness Status" << endl;
        cout << "0. Back" << endl;
        cout << "Enter Choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1) searchByNamePart(tags, names, shifts, skills, hours, medDates, workerCount);
        else if (choice == 2) searchByTagPattern(tags, names, shifts, skills, hours, medDates, workerCount);
        else if (choice == 3) searchBySkillName(tags, names, shifts, skills, hours, medDates, workerCount);
        else if (choice == 4) searchByFitnessStatus(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate);
        else if (choice != 0) cout << "Invalid Choice..." << endl;
    } while (choice != 0);
}
