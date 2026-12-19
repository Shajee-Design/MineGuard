// MODULE 6 CONSTANTS
const int DAYS_IN_YEAR = 365;
const int MAX_MED_DAYS = 180;
const int MED_SOON_START = 151;
const int MAX_WEEKLY_HOURS = 48;

// MODULE 6 PROTOTYPES
int dateToDayOfYear(string dateStr);
int getDaysSinceMedical(string medDate, string sessionDate);
string getFitnessStatus(int daysSinceMed, int hoursWorked);
bool isWorkerEligible(string status);
void runFitnessCheck(const string* tags, const string* names, const char* shifts,
                     const int* skills, const int* hours, const string* medDates,
                     int workerCount, string sessionDate, char currentShift);

// Converts a DDMM date string into a day number from 1 to 365 (no leap years).
// Parameters: dateStr (string in DDMM format).
// Return value: day number within the year (int).
int dateToDayOfYear(string dateStr) {
    int day = stoi(dateStr.substr(Day_Start, Day_Len));
    int month = stoi(dateStr.substr(Month_Start, Month_Len));

    int totalDays = 0;
    for (int i = 0; i < month - 1; i++) {
        totalDays = totalDays + DAYS_IN_MONTH[i];
    }
    totalDays = totalDays + day;

    return totalDays;
}

// Calculates how many days have passed between a worker's medical date and today.
// Parameters: medDate (DDMM), sessionDate (DDMM).
// Return value: number of days since last medical (int).
int getDaysSinceMedical(string medDate, string sessionDate) {
    int medDay = dateToDayOfYear(medDate);
    int todayDay = dateToDayOfYear(sessionDate);

    int diff = todayDay - medDay;
    if (medDay > todayDay) {
        diff = diff + DAYS_IN_YEAR;
    }

    return diff;
}

// Determines a worker's fitness status in the required priority order.
// Parameters: daysSinceMed (int), hoursWorked (int).
// Return value: status string ("MEDICAL-DUE", "REST", "MEDICAL-SOON", or "FIT").
string getFitnessStatus(int daysSinceMed, int hoursWorked) {
    if (daysSinceMed > MAX_MED_DAYS) {
        return "MEDICAL-DUE";
    } else if (hoursWorked >= MAX_WEEKLY_HOURS) {
        return "REST";
    } else if (daysSinceMed >= MED_SOON_START) {
        return "MEDICAL-SOON";
    } else {
        return "FIT";
    }
}

// Checks whether a fitness status makes a worker eligible to go underground.
// Parameters: status (string).
// Return value: true if ELIGIBLE, false if BLOCKED.
bool isWorkerEligible(string status) {
    if (status == "FIT" || status == "MEDICAL-SOON") {
        return true;
    }
    return false;
}

// Displays the fitness table for all workers and a per-skill summary for the current shift.
// Parameters: worker parallel arrays, workerCount, sessionDate, currentShift.
// Return value: none (void).
void runFitnessCheck(const string* tags, const string* names, const char* shifts,
                     const int* skills, const int* hours, const string* medDates,
                     int workerCount, string sessionDate, char currentShift) {
    if (workerCount <= 0) {
        cout << "No workers registered..." << endl << endl;
        return;
    }

    int eligibleBySkill[Max_Skill] = {0};
    int blockedBySkill[Max_Skill] = {0};

    cout << "\n=== Worker Fitness Check (Date: " << sessionDate
         << " | Current Shift: " << currentShift << ") ===" << endl;
    cout << left << setw(16) << "Tag" << setw(20) << "Name" << setw(7) << "Shift"
         << setw(11) << "Med Days" << setw(8) << "Hours"
         << setw(15) << "Status" << setw(10) << "Result" << endl;
    cout << setfill('-') << setw(87) << "" << setfill(' ') << endl;

    for (int i = 0; i < workerCount; i++) {
        string cleanName = names[i];
        for (int j = 0; cleanName[j] != '\0'; j++) {
            if (cleanName[j] == '_') {
                cleanName[j] = ' ';
            }
        }

        int medDays = getDaysSinceMedical(medDates[i], sessionDate);
        string status = getFitnessStatus(medDays, hours[i]);
        bool eligible = isWorkerEligible(status);

        string resultText = "BLOCKED";
        if (eligible) {
            resultText = "ELIGIBLE";
        }

        cout << left << setw(16) << tags[i] << setw(20) << cleanName << setw(7) << shifts[i]
             << setw(11) << medDays << setw(8) << hours[i]
             << setw(15) << status << setw(10) << resultText << endl;

        // Count only workers belonging to the current shift for the per-skill summary
        if (shifts[i] == currentShift) {
            int skillIdx = skills[i] - 1;
            if (eligible) {
                eligibleBySkill[skillIdx]++;
            } else {
                blockedBySkill[skillIdx]++;
            }
        }
    }

    cout << "\n--- Shift " << currentShift << " Summary by Skill Level ---" << endl;
    cout << left << setw(14) << "Skill" << setw(12) << "Eligible" << setw(12) << "Blocked" << endl;
    cout << setfill('-') << setw(38) << "" << setfill(' ') << endl;
    for (int s = 0; s < Max_Skill; s++) {
        cout << left << setw(14) << Skill_Level[s]
             << setw(12) << eligibleBySkill[s]
             << setw(12) << blockedBySkill[s] << endl;
    }
    cout << endl;
}
