// MODULE 10 CONSTANTS
const string Tunnels_File = "tunnels.txt";
const int Num_Junctions = 6;
const int Exit_Junction = 0;
const int No_Tunnel = 0;
const double Walking_Speed = 40.0;
const double Junction_Delay = 2.0;
const double Max_Escape_Time = 30.0;

// MODULE 10 PROTOTYPES
bool loadTunnelMap(int tunnels[][Num_Junctions]);
string formatPathString(const int path[], int pathLen, const string sectionNames[]);
void findEscapePathsRecursive(int current, const int tunnels[][Num_Junctions],
                              const double gasReadings[][Num_Gas_Slots], const int failedCounts[],
                              bool visited[], int currentPath[], int pathLen, int currentDist,
                              int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen);
void planAllEscapeRoutes(const int tunnels[][Num_Junctions], const double gasReadings[][Num_Gas_Slots],
                         const int failedCounts[], const string sectionNames[],
                         string bestPathStr[], int bestDists[], double bestTimes[],
                         int pathCounts[], string escapeFlags[]);
void displayAndSaveEscapeReport(const string sectionNames[], const double gasReadings[][Num_Gas_Slots],
                                const int failedCounts[], const string bestPathStr[],
                                const int bestDists[], const double bestTimes[],
                                const int pathCounts[], const string escapeFlags[],
                                const string& sessionDate);

void runModule10Menu(int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                     double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                     int failedCounts[], bool& gasLoaded, const string sectionNames[],
                     string bestPathStr[], int bestDists[], double bestTimes[],
                     int pathCounts[], string escapeFlags[], const string& sessionDate);







bool loadTunnelMap(int tunnels[][Num_Junctions]) {
    ifstream inFile(Tunnels_File);
    if (!inFile) {
        cout << "Error: Could not open " << Tunnels_File << "..." << endl;
        return false;
    }

    for (int r = 0; r < Num_Junctions; r++) {
        for (int c = 0; c < Num_Junctions; c++) {
            if (!(inFile >> tunnels[r][c])) {
                inFile.close();
                cout << "Error: Incomplete data in " << Tunnels_File << "..." << endl;
                return false;
            }
        }
    }
    inFile.close();
    return true;
}

// Converts an array of junction numbers into a readable path string ending in EXIT.
// Parameters: path[] junction indexes, pathLen, and sectionNames[] array.
// Returns: formatted string like "Deep_Seam -> North_Gallery -> EXIT".
string formatPathString(const int path[], int pathLen, const string sectionNames[]) {
    if (pathLen <= 0) return "NONE";
    string result = "";
    for (int i = 0; i < pathLen; i++) {
        if (i > 0) result += " -> ";
        if (path[i] == Exit_Junction) result += "EXIT";
        else result += sectionNames[path[i] - 1];
    }
    return result;
}

// Recursively explores all valid escape paths from current junction to EXIT (0).
// Parameters: current junction, tunnels 2D array, gas arrays, visited[], currentPath[],
//             pathLen, currentDist, and pointer outputs for pathCount, bestTime, bestDist, bestPath, bestLen.
// Returns: void (updates best path and pathCount via pointers).
void findEscapePathsRecursive(int current, const int tunnels[][Num_Junctions],
                              const double gasReadings[][Num_Gas_Slots], const int failedCounts[],
                              bool visited[], int currentPath[], int pathLen, int currentDist,
                              int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen) {
    if (current == Exit_Junction) {
        int midJunctions = (pathLen > 2) ? (pathLen - 2) : 0;
        double timeMins = (double)currentDist / Walking_Speed + (midJunctions * Junction_Delay);
        (*pathCount)++;

        if (*pathCount == 1 || timeMins < *bestTime || (timeMins == *bestTime && currentDist < *bestDist)) {
            *bestTime = timeMins;
            *bestDist = currentDist;
            *bestLen = pathLen;
            for (int i = 0; i < pathLen; i++) {
                bestPath[i] = currentPath[i];
            }
        }
        return;
    }

    for (int next = 0; next < Num_Junctions; next++) {
        if (tunnels[current][next] > No_Tunnel && !visited[next]) {
            if (next != Exit_Junction) {
                string status = getSectionGasStatus(next, gasReadings, failedCounts);
                if (status == "CLOSED" || status == "SENSOR-FAIL") {
                    continue;
                }
            }
            visited[next] = true;
            currentPath[pathLen] = next;
            findEscapePathsRecursive(next, tunnels, gasReadings, failedCounts, visited,
                                     currentPath, pathLen + 1, currentDist + tunnels[current][next],
                                     pathCount, bestTime, bestDist, bestPath, bestLen);
            visited[next] = false;
        }
    }
}

// Computes best escape route, time, distance, path count, and flag for all 5 sections.
// Parameters: tunnels, gas arrays, sectionNames, and output parallel arrays for Module 8 & 12.
// Returns: void.
void planAllEscapeRoutes(const int tunnels[][Num_Junctions], const double gasReadings[][Num_Gas_Slots],
                         const int failedCounts[], const string sectionNames[],
                         string bestPathStr[], int bestDists[], double bestTimes[],
                         int pathCounts[], string escapeFlags[]) {
    for (int s = 1; s <= Num_Sections; s++) {
        int idx = s - 1;
        string gasStatus = getSectionGasStatus(s, gasReadings, failedCounts);

        if (gasStatus == "CLOSED" || gasStatus == "SENSOR-FAIL") {
            bestPathStr[idx] = "NONE";
            bestDists[idx] = 0;
            bestTimes[idx] = 0.0;
            pathCounts[idx] = 0;
            escapeFlags[idx] = gasStatus;
            continue;
        }

        bool visited[Num_Junctions] = {false, false, false, false, false, false};
        int currentPath[Num_Junctions];
        int bestPath[Num_Junctions];
        int pCount = 0, bDist = 0, bLen = 0;
        double bTime = 0.0;

        visited[s] = true;
        currentPath[0] = s;
        findEscapePathsRecursive(s, tunnels, gasReadings, failedCounts, visited,
                                 currentPath, 1, 0, &pCount, &bTime, &bDist, bestPath, &bLen);

        pathCounts[idx] = pCount;
        bestDists[idx] = bDist;
        bestTimes[idx] = bTime;
        bestPathStr[idx] = formatPathString(bestPath, bLen, sectionNames);

        if (pCount == 0) escapeFlags[idx] = "NO-ESCAPE";
        else if (bTime > Max_Escape_Time) escapeFlags[idx] = "LONG-ESCAPE";
        else escapeFlags[idx] = "OK";
    }
}

// Displays the escape route table for open/restricted sections and saves it to escape_DDMM.txt.
// Parameters: sectionNames, gas arrays, escape output arrays, and sessionDate (DDMM).
// Returns: void.
void displayAndSaveEscapeReport(const string sectionNames[], const double gasReadings[][Num_Gas_Slots],
                                const int failedCounts[], const string bestPathStr[],
                                const int bestDists[], const double bestTimes[],
                                const int pathCounts[], const string escapeFlags[],
                                const string& sessionDate) {
    string fileName = "escape_" + sessionDate + ".txt";
    ofstream outFile(fileName);

    cout << endl << "=== MODULE 10: ESCAPE ROUTE PLANNER ===" << endl;
    cout << left << setw(16) << "Section" << setw(42) << "Best Path"
         << setw(9) << "Metres" << setw(10) << "Minutes" << setw(8) << "Paths" << setw(12) << "Flag" << endl;
    cout << setfill('-') << setw(97) << "" << setfill(' ') << endl;

    if (outFile) {
        outFile << "=== ESCAPE ROUTE PLANNER (" << sessionDate << ") ===" << endl;
        outFile << left << setw(16) << "Section" << setw(42) << "Best Path"
                << setw(9) << "Metres" << setw(10) << "Minutes" << setw(8) << "Paths" << setw(12) << "Flag" << endl;
        outFile << setfill('-') << setw(97) << "" << setfill(' ') << endl;
    }

    for (int r = 0; r < Num_Sections; r++) {
        string gasStatus = getSectionGasStatus(r + 1, gasReadings, failedCounts);
        if (gasStatus == "CLOSED" || gasStatus == "SENSOR-FAIL") continue;

        cout << left << setw(16) << sectionNames[r] << setw(42) << bestPathStr[r]
             << setw(9) << bestDists[r] << setw(10) << fixed << setprecision(2) << bestTimes[r]
             << setw(8) << pathCounts[r] << setw(12) << escapeFlags[r] << endl;

        if (outFile) {
            outFile << left << setw(16) << sectionNames[r] << setw(42) << bestPathStr[r]
                    << setw(9) << bestDists[r] << setw(10) << fixed << setprecision(2) << bestTimes[r]
                    << setw(8) << pathCounts[r] << setw(12) << escapeFlags[r] << endl;
        }
    }

    if (outFile) {
        outFile.close();
        cout << "Escape routes saved to " << fileName << endl;
    }
}

// Menu interface for Module 10 with safe numeric input handling.
// Parameters: tunnel map, loaded flag, gas arrays, sectionNames, escape arrays, sessionDate.
// Returns: void.
void runModule10Menu(int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                     double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                     int failedCounts[], bool& gasLoaded, const string sectionNames[],
                     string bestPathStr[], int bestDists[], double bestTimes[],
                     int pathCounts[], string escapeFlags[], const string& sessionDate) {
    int choice = -1;
    do {
        cout << endl << "=== MODULE 10: ESCAPE ROUTE MENU ===" << endl;
        cout << "1. Load / Reload Tunnel Map" << endl;
        cout << "2. Plan & Display Escape Routes" << endl;
        cout << "0. Back" << endl;
        cout << "Enter Choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1) {
            tunnelsLoaded = loadTunnelMap(tunnels);
            if (tunnelsLoaded) cout << "Tunnel map loaded successfully." << endl;
        } else if (choice == 2) {
            if (!tunnelsLoaded) tunnelsLoaded = loadTunnelMap(tunnels);
            if (!gasLoaded) gasLoaded = loadAndRepairGasLog(gasReadings, wasFailed, failedCounts);
            if (tunnelsLoaded && gasLoaded) {
                planAllEscapeRoutes(tunnels, gasReadings, failedCounts, sectionNames,
                                    bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags);
                displayAndSaveEscapeReport(sectionNames, gasReadings, failedCounts,
                                           bestPathStr, bestDists, bestTimes, pathCounts,
                                           escapeFlags, sessionDate);
            }
        } else if (choice != 0) {
            cout << "Invalid Choice..." << endl;
        }
    } while (choice != 0);
}
