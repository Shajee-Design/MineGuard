// MODULE 7 CONSTANTS
const string Sections_File = "sections.txt";
const string Crew_Requests_File = "crew_requests.txt";
const int M7_Num_Sections = 5;
const int M7_Num_Skills = 5;
const int Depth_Divisor = 100;
const int Depth_Weight = 3;
const int Tonnes_Divisor = 20;

// MODULE 7 PROTOTYPES
bool loadSections(int secIds[], string secNames[], int secDepths[], int secTonnes[], int secScores[]);
bool loadCrewDemand(int demand[][M7_Num_Skills]);
void computePriorityOrder(const int secDepths[], const int secScores[], int priorityOrder[]);
void displayPriorityOrder(const int secIds[], const string secNames[], const int secDepths[], const int secTonnes[], const int secScores[], const int priorityOrder[]);
void displayDemandTable(const string secNames[], const int demand[][M7_Num_Skills]);
void runModule7Menu(int secIds[], string secNames[], int secDepths[], int secTonnes[], int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool& sectionsLoaded);

// Loads section data from sections.txt and computes each section's integer priority score (R7.1, R7.2).
// Parameters: parallel arrays for secIds, secNames, secDepths, secTonnes, and secScores.
// Returns: true if all sections were loaded successfully, false otherwise.
bool loadSections(int secIds[], string secNames[], int secDepths[], int secTonnes[], int secScores[]) {
    ifstream inFile(Sections_File);
    if (!inFile) {
        cout << "Error: Could not open " << Sections_File << "..." << endl;
        return false;
    }

    int id = 0, depth = 0, tonnes = 0;
    string name = "";
    int loaded = 0;

    while (inFile >> id >> name >> depth >> tonnes) {
        if (id >= 1 && id <= M7_Num_Sections) {
            int idx = id - 1;
            secIds[idx] = id;
            secNames[idx] = name;
            secDepths[idx] = depth;
            secTonnes[idx] = tonnes;
            secScores[idx] = (depth / Depth_Divisor) * Depth_Weight + (tonnes / Tonnes_Divisor);
            loaded++;
        }
    }
    inFile.close();

    if (loaded < M7_Num_Sections) {
        cout << "Error: Incomplete data in " << Sections_File << "..." << endl;
        return false;
    }
    return true;
}

// Loads crew_requests.txt into a 2D array (rows=sections, cols=skills), summing duplicate requests (R7.3, R7.4).
// Parameters: 2D demand array of size [M7_Num_Sections][M7_Num_Skills].
// Returns: true if file opened and read successfully, false otherwise.
bool loadCrewDemand(int demand[][M7_Num_Skills]) {
    for (int r = 0; r < M7_Num_Sections; r++) {
        for (int c = 0; c < M7_Num_Skills; c++) {
            demand[r][c] = 0;
        }
    }

    ifstream inFile(Crew_Requests_File);
    if (!inFile) {
        cout << "Error: Could not open " << Crew_Requests_File << "..." << endl;
        return false;
    }

    int secIdx = 0, skillLvl = 0, qty = 0;
    while (inFile >> secIdx >> skillLvl >> qty) {
        if (secIdx >= 1 && secIdx <= M7_Num_Sections && skillLvl >= Min_Skill && skillLvl <= Max_Skill && qty > 0) {
            demand[secIdx - 1][skillLvl - 1] += qty;
        }
    }
    inFile.close();
    return true;
}

// Sorts 0-based section indexes into priorityOrder[] (highest score first; deeper section breaks ties) (R7.2).
// Parameters: secDepths[], secScores[], and output array priorityOrder[].
// Returns: void (original section arrays remain unchanged).
void computePriorityOrder(const int secDepths[], const int secScores[], int priorityOrder[]) {
    for (int i = 0; i < M7_Num_Sections; i++) {
        priorityOrder[i] = i;
    }

    for (int i = 0; i < M7_Num_Sections - 1; i++) {
        int best = i;
        for (int j = i + 1; j < M7_Num_Sections; j++) {
            int idxA = priorityOrder[j];
            int idxB = priorityOrder[best];
            if (secScores[idxA] > secScores[idxB] ||
                (secScores[idxA] == secScores[idxB] && secDepths[idxA] > secDepths[idxB])) {
                best = j;
            }
        }
        if (best != i) {
            int temp = priorityOrder[i];
            priorityOrder[i] = priorityOrder[best];
            priorityOrder[best] = temp;
        }
    }
}

// Displays all sections in priority order with their depth, pending tonnes, and priority score (R7.5).
// Parameters: section parallel arrays and priorityOrder[] array.
// Returns: void.
void displayPriorityOrder(const int secIds[], const string secNames[], const int secDepths[], const int secTonnes[], const int secScores[], const int priorityOrder[]) {
    cout << endl << "=== MODULE 7: SECTION PRIORITY ORDER ===" << endl;
    cout << left
         << setw(6) << "Rank"
         << setw(6) << "ID"
         << setw(18) << "Section"
         << setw(12) << "Depth (m)"
         << setw(12) << "Tonnes"
         << setw(10) << "Score" << endl;
    cout << setfill('-') << setw(64) << "" << setfill(' ') << endl;

    for (int i = 0; i < M7_Num_Sections; i++) {
        int idx = priorityOrder[i];
        cout << left
             << setw(6) << (i + 1)
             << setw(6) << secIds[idx]
             << setw(18) << secNames[idx]
             << setw(12) << secDepths[idx]
             << setw(12) << secTonnes[idx]
             << setw(10) << secScores[idx] << endl;
    }
}

// Displays the 2D crew demand table with Module 2 skill headings, row totals, and column totals (R7.5).
// Parameters: secNames[] array and 2D demand array.
// Returns: void.
void displayDemandTable(const string secNames[], const int demand[][M7_Num_Skills]) {
    int colTotals[M7_Num_Skills] = {0, 0, 0, 0, 0};
    int grandTotal = 0;

    cout << endl << "=== CREW DEMAND TABLE ===" << endl;
    cout << left << setw(18) << "Section";
    for (int c = 0; c < M7_Num_Skills; c++) {
        cout << setw(10) << Skill_Level[c];
    }
    cout << setw(10) << "Total" << endl;
    cout << setfill('-') << setw(78) << "" << setfill(' ') << endl;

    for (int r = 0; r < M7_Num_Sections; r++) {
        int rowTotal = 0;
        cout << left << setw(18) << secNames[r];
        for (int c = 0; c < M7_Num_Skills; c++) {
            cout << setw(10) << demand[r][c];
            rowTotal += demand[r][c];
            colTotals[c] += demand[r][c];
        }
        grandTotal += rowTotal;
        cout << setw(10) << rowTotal << endl;
    }

    cout << setfill('-') << setw(78) << "" << setfill(' ') << endl;
    cout << left << setw(18) << "Total";
    for (int c = 0; c < M7_Num_Skills; c++) {
        cout << setw(10) << colTotals[c];
    }
    cout << setw(10) << grandTotal << endl;
}

// Menu interface for Module 7 with safe numeric input handling.
// Parameters: section parallel arrays, priorityOrder[], 2D demand array, and sectionsLoaded flag.
// Returns: void.
void runModule7Menu(int secIds[], string secNames[], int secDepths[], int secTonnes[], int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool& sectionsLoaded) {
    int choice = -1;
    do {
        cout << endl << "=== MODULE 7: SECTION REGISTRY & CREW DEMAND ===" << endl;
        cout << "1. Load / Reload Sections & Crew Requests" << endl;
        cout << "2. Display Priority Order & Demand Table" << endl;
        cout << "0. Back" << endl;
        cout << "Enter Choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1) {
            bool okSec = loadSections(secIds, secNames, secDepths, secTonnes, secScores);
            bool okDem = loadCrewDemand(demand);
            if (okSec && okDem) {
                computePriorityOrder(secDepths, secScores, priorityOrder);
                sectionsLoaded = true;
                cout << "Sections and crew requests loaded successfully." << endl;
            }
        } else if (choice == 2) {
            if (!sectionsLoaded) {
                bool okSec = loadSections(secIds, secNames, secDepths, secTonnes, secScores);
                bool okDem = loadCrewDemand(demand);
                if (okSec && okDem) {
                    computePriorityOrder(secDepths, secScores, priorityOrder);
                    sectionsLoaded = true;
                }
            }
            if (sectionsLoaded) {
                displayPriorityOrder(secIds, secNames, secDepths, secTonnes, secScores, priorityOrder);
                displayDemandTable(secNames, demand);
            }
        } else if (choice != 0) {
            cout << "Invalid Choice..." << endl;
        }
    } while (choice != 0);
}
