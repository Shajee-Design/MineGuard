// MODULE 8 CONSTANTS
const string Crew_File_Prefix = "crew_";
const string Crew_File_Ext = ".txt";
const int Restricted_Max_Workers = 4;
const int Foreman_Skill = 5;

// MODULE 8 PROTOTYPES
string getCrewFileName(const string& sessionDate, char currentShift);
bool showExistingCrewFile(const string& fileName);
string formatCleanWorkerName(const string& rawName);
void selectRescueStandby(const string* names, const int* empNos, const char* shifts,
                         const int* skills, const int* hours, const string* medDates,
                         int workerCount, const string& sessionDate, char currentShift,
                         bool workerUsed[], int standbyIdx[]);
int findBestWorkerForSkill(const int* empNos, const char* shifts, const int* skills,
                           const int* hours, const string* medDates, int workerCount,
                           const string& sessionDate, char currentShift,
                           int targetSkill, const bool workerUsed[]);
string getSectionSkipStatus(int secIdx, int secId, const double gasReadings[][Num_Gas_Slots],
                            const int failedCounts[], const string escapeFlags[],
                            const int demand[][M7_Num_Skills]);
string evaluateSkillStatus(int asked, int given, const string& gasStatus, bool hitCap);
void assignSectionRequests(int secIdx, const string& gasStatus, const int demand[][M7_Num_Skills],
                           const string* names, const int* empNos, const char* shifts,
                           const int* skills, const int* hours, const string* medDates,
                           int workerCount, const string& sessionDate, char currentShift,
                           bool workerUsed[], string& secStatus, int givenArr[],
                           string reqStatusArr[], string assignedNamesArr[]);
void writeAndPrintStandby(ofstream& outFile, const string* names, const int* empNos,
                          const int* hours, const int standbyIdx[]);
void writeAndPrintSectionBlock(ofstream& outFile, const string& secName, const string& secStatus,
                               const int demandRow[], const int givenRow[],
                               const string reqStatusRow[], const string assignedNamesRow[]);
void runCrewAssignment(const string* names, const int* empNos, const char* shifts,
                       const int* skills, const int* hours, const string* medDates,
                       int workerCount, const string& sessionDate, const string& currentUsername,
                       char currentShift, double gasReadings[][Num_Gas_Slots],
                       bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded,
                       int secIds[], string secNames[], int secDepths[], int secTonnes[],
                       int secScores[], int priorityOrder[], int demand[][M7_Num_Skills],
                       bool& sectionsLoaded, int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                       const string sectionNames[], string bestPathStr[], int bestDists[],
                       double bestTimes[], int pathCounts[], string escapeFlags[]);
void runModule8Menu(const string* names, const int* empNos, const char* shifts,
                    const int* skills, const int* hours, const string* medDates,
                    int workerCount, const string& sessionDate, const string& currentUsername,
                    char currentShift, double gasReadings[][Num_Gas_Slots],
                    bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded,
                    int secIds[], string secNames[], int secDepths[], int secTonnes[],
                    int secScores[], int priorityOrder[], int demand[][M7_Num_Skills],
                    bool& sectionsLoaded, int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                    const string sectionNames[], string bestPathStr[], int bestDists[],
                    double bestTimes[], int pathCounts[], string escapeFlags[]);

// Builds the output filename crew_DDMM_S.txt (R8.1).
// Parameters: sessionDate (DDMM), currentShift ('A', 'B', or 'C').
// Returns: filename string.
string getCrewFileName(const string& sessionDate, char currentShift) {
    string shiftStr(1, currentShift);
    return Crew_File_Prefix + sessionDate + "_" + shiftStr + Crew_File_Ext;
}

// Checks if crew_DDMM_S.txt already exists; if so, refuses re-run and prints the file (R8.1).
// Parameters: fileName string.
// Returns: true if file already existed and was shown, false otherwise.
bool showExistingCrewFile(const string& fileName) {
    ifstream inFile(fileName);
    if (!inFile) {
        return false;
    }
    cout << endl << "Assignment already exists in " << fileName << ". Showing saved plan:" << endl;
    string line = "";
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();
    return true;
}

// Replaces underscores with spaces in a worker's stored name for display.
// Parameters: rawName string.
// Returns: formatted name string.
string formatCleanWorkerName(const string& rawName) {
    string clean = rawName;
    for (int i = 0; clean[i] != '\0'; i++) {
        if (clean[i] == '_') clean[i] = ' ';
    }
    return clean;
}

// Selects one rescue standby worker per skill (highest hours, tie-break higher empNo) (R8.2, R8.3).
// Parameters: worker arrays, workerCount, sessionDate, currentShift, workerUsed[], standbyIdx[].
// Returns: void.
void selectRescueStandby(const string* names, const int* empNos, const char* shifts,
                         const int* skills, const int* hours, const string* medDates,
                         int workerCount, const string& sessionDate, char currentShift,
                         bool workerUsed[], int standbyIdx[]) {
    for (int s = 1; s <= Max_Skill; s++) {
        int bestIdx = NOT_FOUND;
        for (int i = 0; i < workerCount; i++) {
            if (shifts[i] != currentShift || skills[i] != s) continue;
            int medDays = getDaysSinceMedical(medDates[i], sessionDate);
            if (!isWorkerEligible(getFitnessStatus(medDays, hours[i]))) continue;

            if (bestIdx == NOT_FOUND || hours[i] > hours[bestIdx] ||
                (hours[i] == hours[bestIdx] && empNos[i] > empNos[bestIdx])) {
                bestIdx = i;
            }
        }
        standbyIdx[s - 1] = bestIdx;
        if (bestIdx != NOT_FOUND) workerUsed[bestIdx] = true;
    }
}

// Finds the best available eligible worker for a skill (fewest hours, tie-break lower empNo) (R8.2, R8.7).
// Parameters: worker arrays, workerCount, sessionDate, currentShift, targetSkill, workerUsed[].
// Returns: worker index or NOT_FOUND (-1).
int findBestWorkerForSkill(const int* empNos, const char* shifts, const int* skills,
                           const int* hours, const string* medDates, int workerCount,
                           const string& sessionDate, char currentShift,
                           int targetSkill, const bool workerUsed[]) {
    int bestIdx = NOT_FOUND;
    for (int i = 0; i < workerCount; i++) {
        if (workerUsed[i] || shifts[i] != currentShift || skills[i] != targetSkill) continue;
        int medDays = getDaysSinceMedical(medDates[i], sessionDate);
        if (!isWorkerEligible(getFitnessStatus(medDays, hours[i]))) continue;

        if (bestIdx == NOT_FOUND || hours[i] < hours[bestIdx] ||
            (hours[i] == hours[bestIdx] && empNos[i] < empNos[bestIdx])) {
            bestIdx = i;
        }
    }
    return bestIdx;
}

// Determines if a section must be skipped before staffing (R8.4).
// Parameters: 0-based secIdx, 1-based secId, gas arrays, escapeFlags[], demand[][].
// Returns: skip reason ("CLOSED", "SENSOR-FAIL", "NO-ESCAPE", "LONG-ESCAPE", "NO-FOREMAN") or "STAFF".
string getSectionSkipStatus(int secIdx, int secId, const double gasReadings[][Num_Gas_Slots],
                            const int failedCounts[], const string escapeFlags[],
                            const int demand[][M7_Num_Skills]) {
    string gasStatus = getSectionGasStatus(secId, gasReadings, failedCounts);
    if (gasStatus == "CLOSED" || gasStatus == "SENSOR-FAIL") return gasStatus;
    if (escapeFlags[secIdx] == "NO-ESCAPE" || escapeFlags[secIdx] == "LONG-ESCAPE") {
        return escapeFlags[secIdx];
    }
    if (demand[secIdx][Foreman_Skill - 1] <= 0) return "NO-FOREMAN";
    return "STAFF";
}

// Classifies a skill request's fulfillment status (R8.8).
// Parameters: asked count, given count, section gasStatus, and whether RESTRICTED cap blocked assignment.
// Returns: "FULL", "CAPPED", "SHORT", or "NONE".
string evaluateSkillStatus(int asked, int given, const string& gasStatus, bool hitCap) {
    if (given == asked) return "FULL";
    if (gasStatus == "RESTRICTED" && hitCap) return "CAPPED";
    if (given > 0) return "SHORT";
    return "NONE";
}

// Staffs one section from skill 5 down to 1, cancelling if Foreman request cannot be met (R8.5 - R8.8).
// Parameters: secIdx, gasStatus, demand[][], worker arrays, workerUsed[], and section result outputs.
// Returns: void.
void assignSectionRequests(int secIdx, const string& gasStatus, const int demand[][M7_Num_Skills],
                           const string* names, const int* empNos, const char* shifts,
                           const int* skills, const int* hours, const string* medDates,
                           int workerCount, const string& sessionDate, char currentShift,
                           bool workerUsed[], string& secStatus, int givenArr[],
                           string reqStatusArr[], string assignedNamesArr[]) {
    int maxAllowed = (gasStatus == "RESTRICTED") ? Restricted_Max_Workers : workerCount;
    int totalGiven = 0;

    for (int s = Foreman_Skill; s >= Min_Skill; s--) {
        int col = s - 1, asked = demand[secIdx][col], given = 0, pickedCount = 0;
        bool hitCap = false;
        string namesList = "";
        int* pickedIdx = (asked > 0) ? new int[asked] : nullptr;

        while (given < asked) {
            int cand = findBestWorkerForSkill(empNos, shifts, skills, hours, medDates,
                                              workerCount, sessionDate, currentShift, s, workerUsed);
            if (cand == NOT_FOUND) break;
            if (totalGiven >= maxAllowed) {
                hitCap = true;
                break;
            }
            workerUsed[cand] = true;
            pickedIdx[pickedCount++] = cand;
            if (given > 0) namesList += ", ";
            namesList += formatCleanWorkerName(names[cand]);
            given++;
            totalGiven++;
        }

        if (s == Foreman_Skill && given < asked) {
            for (int k = 0; k < pickedCount; k++) workerUsed[pickedIdx[k]] = false;
            delete[] pickedIdx;
            secStatus = "CANCELLED";
            for (int c = 0; c < M7_Num_Skills; c++) {
                givenArr[c] = 0;
                reqStatusArr[c] = "NONE";
                assignedNamesArr[c] = "-";
            }
            return;
        }
        delete[] pickedIdx;
        givenArr[col] = given;
        reqStatusArr[col] = (asked > 0) ? evaluateSkillStatus(asked, given, gasStatus, hitCap) : "NONE";
        assignedNamesArr[col] = (given > 0) ? namesList : "-";
    }
    secStatus = gasStatus;
}

// Prints and writes the Rescue Standby list for all 5 skill levels (R8.9).
// Parameters: outFile stream, worker arrays, and standbyIdx[].
// Returns: void.
void writeAndPrintStandby(ofstream& outFile, const string* names, const int* empNos,
                          const int* hours, const int standbyIdx[]) {
    cout << endl << "=== RESCUE STANDBY LIST ===" << endl;
    outFile << "=== RESCUE STANDBY LIST ===" << endl;
    for (int s = Foreman_Skill; s >= Min_Skill; s--) {
        int wIdx = standbyIdx[s - 1];
        string info = (wIdx != NOT_FOUND)
                      ? (formatCleanWorkerName(names[wIdx]) + " (Emp#" + to_string(empNos[wIdx]) + ", " + to_string(hours[wIdx]) + "h)")
                      : "None";
        cout << left << setw(12) << Skill_Level[s - 1] << ": " << info << endl;
        outFile << left << setw(12) << Skill_Level[s - 1] << ": " << info << endl;
    }
}

// Prints and writes one section's status and skill request rows (R8.9).
// Parameters: outFile stream, section name/status, and per-skill demand/given/status/names arrays.
// Returns: void.
void writeAndPrintSectionBlock(ofstream& outFile, const string& secName, const string& secStatus,
                               const int demandRow[], const int givenRow[],
                               const string reqStatusRow[], const string assignedNamesRow[]) {
    cout << endl << "Section: " << secName << " | Status: " << secStatus << endl;
    outFile << endl << "Section: " << secName << " | Status: " << secStatus << endl;
    cout << left << setw(12) << "Skill" << setw(8) << "Asked" << setw(8) << "Given"
         << setw(12) << "Status" << "Assigned Workers" << endl;
    outFile << left << setw(12) << "Skill" << setw(8) << "Asked" << setw(8) << "Given"
            << setw(12) << "Status" << "Assigned Workers" << endl;

    for (int s = Foreman_Skill; s >= Min_Skill; s--) {
        int c = s - 1;
        if (demandRow[c] <= 0) continue;
        cout << left << setw(12) << Skill_Level[c] << setw(8) << demandRow[c]
             << setw(8) << givenRow[c] << setw(12) << reqStatusRow[c] << assignedNamesRow[c] << endl;
        outFile << left << setw(12) << Skill_Level[c] << setw(8) << demandRow[c]
                << setw(8) << givenRow[c] << setw(12) << reqStatusRow[c] << assignedNamesRow[c] << endl;
    }
}

// Runs the complete Crew Assignment Engine for the current date and shift (R8.1 - R8.9).
// Parameters: worker arrays, session info, gas arrays, section/demand arrays, tunnel/escape arrays.
// Returns: void.
void runCrewAssignment(const string* names, const int* empNos, const char* shifts,
                       const int* skills, const int* hours, const string* medDates,
                       int workerCount, const string& sessionDate, const string& currentUsername,
                       char currentShift, double gasReadings[][Num_Gas_Slots],
                       bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded,
                       int secIds[], string secNames[], int secDepths[], int secTonnes[],
                       int secScores[], int priorityOrder[], int demand[][M7_Num_Skills],
                       bool& sectionsLoaded, int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                       const string sectionNames[], string bestPathStr[], int bestDists[],
                       double bestTimes[], int pathCounts[], string escapeFlags[]) {
    string fileName = getCrewFileName(sessionDate, currentShift);
    if (showExistingCrewFile(fileName)) return;
    if (workerCount <= 0) {
        cout << "No workers registered..." << endl;
        return;
    }
    if (!gasLoaded) gasLoaded = loadAndRepairGasLog(gasReadings, wasFailed, failedCounts);
    if (!sectionsLoaded && loadSections(secIds, secNames, secDepths, secTonnes, secScores) && loadCrewDemand(demand)) {
        computePriorityOrder(secDepths, secScores, priorityOrder);
        sectionsLoaded = true;
    }
    if (!tunnelsLoaded) tunnelsLoaded = loadTunnelMap(tunnels);
    if (!gasLoaded || !sectionsLoaded || !tunnelsLoaded) return;

    planAllEscapeRoutes(tunnels, gasReadings, failedCounts, secNames,
                        bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags);

    bool* workerUsed = new bool[workerCount];
    for (int i = 0; i < workerCount; i++) workerUsed[i] = false;
    int standbyIdx[Max_Skill];
    selectRescueStandby(names, empNos, shifts, skills, hours, medDates, workerCount,
                        sessionDate, currentShift, workerUsed, standbyIdx);

    ofstream outFile(fileName);
    cout << endl << "=== CREW ASSIGNMENT (" << sessionDate << " | Shift " << currentShift << ") ===" << endl;
    outFile << "=== CREW ASSIGNMENT (" << sessionDate << " | Shift " << currentShift << ") ===" << endl;
    writeAndPrintStandby(outFile, names, empNos, hours, standbyIdx);

    for (int p = 0; p < M7_Num_Sections; p++) {
        int secIdx = priorityOrder[p];
        string skipStatus = getSectionSkipStatus(secIdx, secIds[secIdx], gasReadings, failedCounts, escapeFlags, demand);
        int givenArr[M7_Num_Skills] = {0, 0, 0, 0, 0};
        string reqStatusArr[M7_Num_Skills] = {"NONE", "NONE", "NONE", "NONE", "NONE"};
        string assignedNamesArr[M7_Num_Skills] = {"-", "-", "-", "-", "-"};
        string secStatus = skipStatus;

        if (skipStatus == "STAFF") {
            assignSectionRequests(secIdx, getSectionGasStatus(secIds[secIdx], gasReadings, failedCounts),
                                  demand, names, empNos, shifts, skills, hours, medDates, workerCount,
                                  sessionDate, currentShift, workerUsed, secStatus, givenArr,
                                  reqStatusArr, assignedNamesArr);
        }
        writeAndPrintSectionBlock(outFile, secNames[secIdx], secStatus, demand[secIdx],
                                  givenArr, reqStatusArr, assignedNamesArr);
    }
    outFile.close();
    delete[] workerUsed;
    logAction(sessionDate, currentUsername, "ASSIGN", "Generated " + fileName);
    cout << endl << "Saved crew plan to " << fileName << endl;
}

// Menu interface for Module 8 with safe numeric input handling.
// Parameters: worker arrays, session info, gas arrays, section/demand arrays, tunnel/escape arrays.
// Returns: void.
void runModule8Menu(const string* names, const int* empNos, const char* shifts,
                    const int* skills, const int* hours, const string* medDates,
                    int workerCount, const string& sessionDate, const string& currentUsername,
                    char currentShift, double gasReadings[][Num_Gas_Slots],
                    bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded,
                    int secIds[], string secNames[], int secDepths[], int secTonnes[],
                    int secScores[], int priorityOrder[], int demand[][M7_Num_Skills],
                    bool& sectionsLoaded, int tunnels[][Num_Junctions], bool& tunnelsLoaded,
                    const string sectionNames[], string bestPathStr[], int bestDists[],
                    double bestTimes[], int pathCounts[], string escapeFlags[]) {
    int choice = -1;
    do {
        cout << endl << "=== MODULE 8: CREW ASSIGNMENT ENGINE ===" << endl;
        cout << "1. Run / View Shift Crew Assignment" << endl;
        cout << "0. Back" << endl;
        cout << "Enter Choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }
        if (choice == 1) {
            runCrewAssignment(names, empNos, shifts, skills, hours, medDates, workerCount,
                              sessionDate, currentUsername, currentShift, gasReadings, wasFailed,
                              failedCounts, gasLoaded, secIds, secNames, secDepths, secTonnes,
                              secScores, priorityOrder, demand, sectionsLoaded, tunnels,
                              tunnelsLoaded, sectionNames, bestPathStr, bestDists, bestTimes,
                              pathCounts, escapeFlags);
        } else if (choice != 0) {
            cout << "Invalid Choice..." << endl;
        }
    } while (choice != 0);
}
