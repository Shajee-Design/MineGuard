#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>


using namespace std;
// MODULE 5 NAMED CONSTANTS
const string Gas_Log_File = "gas_log.txt";
const int Num_Sections = 5;
const int Num_Gas_Slots = 8;
const int Hours_Per_Slot = 3;
const double Sensor_Fail_Val = -1.0;
const int Max_Failed_Readings = 3;
const double Threshold_Restricted = 1.0;
const double Threshold_High = 1.5;
const double Threshold_Critical = 2.5;
const int Consecutive_High_Limit = 2;

const char Pic_Normal = '.';
const char Pic_Restricted = 'o';
const char Pic_High = 'X';
const char Pic_Critical = '#';
const char Pic_Failed = 'f';

const string Default_Section_Names[Num_Sections] = {
    "North_Gallery", "East_Drift", "Deep_Seam", "West_Panel", "Old_Works"
};

// MODULE 5 PROTOTYPES
bool loadAndRepairGasLog(double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots], int failedCounts[]);
string getSectionGasStatus(int sectionNo, const double gasReadings[][Num_Gas_Slots], const int failedCounts[]);
string buildGasPicture(int rowIdx, const double gasReadings[][Num_Gas_Slots], const bool wasFailed[][Num_Gas_Slots]);
void findMostDangerousMoment(const double gasReadings[][Num_Gas_Slots], int* peakSection, int* peakSlot, double* peakReading);
string formatSlotTime(int slotIdx);
void displayGasMonitorReport(const double gasReadings[][Num_Gas_Slots], const bool wasFailed[][Num_Gas_Slots], const int failedCounts[], const string sectionNames[]);
void runModule5Menu(double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded, const string sectionNames[]);

// Loads 5x8 methane readings from gas_log.txt, counts sensor failures, and repairs -1 entries.
// Parameters: 2D gasReadings array, 2D wasFailed flags array, 1D failedCounts array.
// Returns: true if file was loaded successfully, false otherwise.
bool loadAndRepairGasLog(double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots], int failedCounts[]) {
    ifstream inFile(Gas_Log_File);
    if (!inFile) {
        cout << "Error: Could not open " << Gas_Log_File << "..." << endl;
        return false;
    }

    for (int r = 0; r < Num_Sections; r++) {
        failedCounts[r] = 0;
        for (int c = 0; c < Num_Gas_Slots; c++) {
            if (!(inFile >> gasReadings[r][c])) {
                inFile.close();
                cout << "Error: Incomplete data in " << Gas_Log_File << "..." << endl;
                return false;
            }
            if (gasReadings[r][c] == Sensor_Fail_Val) {
                wasFailed[r][c] = true;
                failedCounts[r]++;
            } else {
                wasFailed[r][c] = false;
            }
        }
    }
    inFile.close();

    for (int r = 0; r < Num_Sections; r++) {
        if (wasFailed[r][0]) {
            double firstReal = 0.0;
            for (int c = 1; c < Num_Gas_Slots; c++) {
                if (!wasFailed[r][c]) {
                    firstReal = gasReadings[r][c];
                    break;
                }
            }
            gasReadings[r][0] = firstReal;
        }
        for (int c = 1; c < Num_Gas_Slots; c++) {
            if (wasFailed[r][c]) {
                gasReadings[r][c] = gasReadings[r][c - 1];
            }
        }
    }
    return true;
}

// Determines the safety status of a given 1-based section number (used by Modules 8, 10, and 12).
// Parameters: 1-based sectionNo, 2D repaired gasReadings array, 1D failedCounts array.
// Returns: "SENSOR-FAIL", "CLOSED", "RESTRICTED", or "OPEN".
string getSectionGasStatus(int sectionNo, const double gasReadings[][Num_Gas_Slots], const int failedCounts[]) {
    int idx = sectionNo - 1;
    if (idx < 0 || idx >= Num_Sections) return "CLOSED";
    if (failedCounts[idx] >= Max_Failed_Readings) return "SENSOR-FAIL";

    int highStreak = 0;
    bool anyRestricted = false;

    for (int c = 0; c < Num_Gas_Slots; c++) {
        double val = gasReadings[idx][c];
        if (val > Threshold_Critical) return "CLOSED";
        if (val > Threshold_High) {
            highStreak++;
            if (highStreak >= Consecutive_High_Limit) return "CLOSED";
        } else {
            highStreak = 0;
        }
        if (val >= Threshold_Restricted) anyRestricted = true;
    }
    return anyRestricted ? "RESTRICTED" : "OPEN";
}

// Generates the 8-character visual gas profile for one section row.
// Parameters: 0-based rowIdx, 2D repaired gasReadings array, 2D wasFailed array.
// Returns: 8-character string using '.', 'o', 'X', '#', and 'f'.
string buildGasPicture(int rowIdx, const double gasReadings[][Num_Gas_Slots], const bool wasFailed[][Num_Gas_Slots]) {
    string pic = "";
    for (int c = 0; c < Num_Gas_Slots; c++) {
        if (wasFailed[rowIdx][c]) pic += Pic_Failed;
        else if (gasReadings[rowIdx][c] > Threshold_Critical) pic += Pic_Critical;
        else if (gasReadings[rowIdx][c] > Threshold_High) pic += Pic_High;
        else if (gasReadings[rowIdx][c] >= Threshold_Restricted) pic += Pic_Restricted;
        else pic += Pic_Normal;
    }
    return pic;
}

// Finds the single highest reading across all sections and slots (earliest slot wins ties).
// Parameters: 2D repaired gasReadings, output pointers for peakSection, peakSlot, and peakReading.
// Returns: void (results returned via pointer parameters).
void findMostDangerousMoment(const double gasReadings[][Num_Gas_Slots], int* peakSection, int* peakSlot, double* peakReading) {
    *peakReading = gasReadings[0][0];
    *peakSection = 1;
    *peakSlot = 0;

    for (int c = 0; c < Num_Gas_Slots; c++) {
        for (int r = 0; r < Num_Sections; r++) {
            if (gasReadings[r][c] > *peakReading) {
                *peakReading = gasReadings[r][c];
                *peakSection = r + 1;
                *peakSlot = c;
            }
        }
    }
}

// Converts a 0-based time slot index (0..7) into a 24-hour clock string (e.g., "09:00").
// Parameters: slotIdx (0 to 7).
// Returns: formatted clock time string "HH:00".
string formatSlotTime(int slotIdx) {
    int hour = slotIdx * Hours_Per_Slot;
    string hStr = to_string(hour);
    if (hour < 10) hStr = "0" + hStr;
    return hStr + ":00";
}

// Displays the full methane gas summary table, 8-char pictures, and most dangerous moment.
// Parameters: 2D gasReadings, 2D wasFailed, 1D failedCounts, 1D sectionNames array.
// Returns: void.
void displayGasMonitorReport(const double gasReadings[][Num_Gas_Slots], const bool wasFailed[][Num_Gas_Slots], const int failedCounts[], const string sectionNames[]) {
    cout << endl << "=== MODULE 5: METHANE GAS MONITOR REPORT ===" << endl;
    cout << left
         << setw(10) << "Section"
         << setw(8) << "Min"
         << setw(8) << "Max"
         << setw(8) << "Avg"
         << setw(8) << "Failed"
         << setw(14) << "Status"
         << setw(12) << "Picture" << endl;
    cout << setfill('-') << setw(68) << "" << setfill(' ') << endl;

    for (int r = 0; r < Num_Sections; r++) {
        double minVal = gasReadings[r][0];
        double maxVal = gasReadings[r][0];
        double sumVal = 0.0;

        for (int c = 0; c < Num_Gas_Slots; c++) {
            double v = gasReadings[r][c];
            if (v < minVal) minVal = v;
            if (v > maxVal) maxVal = v;
            sumVal += v;
        }
        double avgVal = sumVal / Num_Gas_Slots;
        string status = getSectionGasStatus(r + 1, gasReadings, failedCounts);
        string picture = buildGasPicture(r, gasReadings, wasFailed);

        cout << left
             << setw(10) << (r + 1)
             << setw(8) << fixed << setprecision(2) << minVal
             << setw(8) << fixed << setprecision(2) << maxVal
             << setw(8) << fixed << setprecision(2) << avgVal
             << setw(8) << failedCounts[r]
             << setw(14) << status
             << setw(12) << picture << endl;
    }

    int peakSec = 1, peakSlot = 0;
    double peakVal = 0.0;
    findMostDangerousMoment(gasReadings, &peakSec, &peakSlot, &peakVal);

    cout << setfill('-') << setw(68) << "" << setfill(' ') << endl;
    cout << "Most dangerous moment: " << formatSlotTime(peakSlot)
         << ", reading " << fixed << setprecision(2) << peakVal
         << " in Section " << peakSec << " (" << sectionNames[peakSec - 1] << ")." << endl;
}

// Menu interface for Module 5 with input validation against non-numeric entries.
// Parameters: gas data arrays, gasLoaded flag by reference, sectionNames array.
// Returns: void.
void runModule5Menu(double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots], int failedCounts[], bool& gasLoaded, const string sectionNames[]) {
    int choice = -1;
    do {
        cout << endl << "=== MODULE 5: GAS MONITOR MENU ===" << endl;
        cout << "1. Load / Reload Gas Log" << endl;
        cout << "2. Display Gas Monitor Report" << endl;
        cout << "3. Check Single Section Status" << endl;
        cout << "0. Back" << endl;
        cout << "Enter Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1) {
            gasLoaded = loadAndRepairGasLog(gasReadings, wasFailed, failedCounts);
            if (gasLoaded) cout << "Gas log loaded and repaired successfully." << endl;
        } else if (choice == 2) {
            if (!gasLoaded) gasLoaded = loadAndRepairGasLog(gasReadings, wasFailed, failedCounts);
            if (gasLoaded) displayGasMonitorReport(gasReadings, wasFailed, failedCounts, sectionNames);
        } else if (choice == 3) {
            if (!gasLoaded) gasLoaded = loadAndRepairGasLog(gasReadings, wasFailed, failedCounts);
            if (gasLoaded) {
                int secNo = 0;
                cout << "Enter Section Number (1-" << Num_Sections << "): ";
                if (!(cin >> secNo) || secNo < 1 || secNo > Num_Sections) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid section number." << endl;
                } else {
                    cout << "Section " << secNo << " (" << sectionNames[secNo - 1] << ") Status: "
                         << getSectionGasStatus(secNo, gasReadings, failedCounts) << endl;
                }
            }
        } else if (choice != 0) {
            cout << "Invalid Choice..." << endl;
        }
    } while (choice != 0);
}
