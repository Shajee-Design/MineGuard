const int MAX_UNDO = 3;
const int MAX_LOG_LINES = 10;

void logAction(string sessionDate, string userName, string action, string details);

void pushUndo(string undoAction[],string undoUser[],string undoTag[],string undoName[],
    string undoMine[],string undoMedDate[],int undoEmpNo[], int undoSkill[], int undoHours[],
    char undoShift[],int &undoCount,string action,string userName,string tag,
    string name,string mine,int empNo,int hours, char shift, int skill,string medDate);

void removeWorkerByIndex(int idx,string*& tags, string*& names, 
    string*& mines, int*& empNos, char*& shifts, int*& skills,int*& hours, string*& medDates, int &workerCount);

void restoreDeletedWorker(string tag, string name, string mine, int empNo,
                          char shift, int skill, int hr, string medDate,
                          string*& tags, string*& names, string*& mines,
                          int*& empNos, char*& shifts, int*& skills,
                          int*& hours, string*& medDates, int &workerCount);

void performUndo(string sessionDate, string currentName, string undoAction[], string undoUser[],
                 string undoTag[], string undoName[], string undoMine[], string undoMedDate[],
                 int undoEmpNo[], int undoSkill[], int undoHours[], char undoShift[], int &undoCount,
                 string*& tags, string*& names, string*& mines, int*& empNos,
                 int*& hours, char*& shifts, int*& skills, string*& medDates, int &workerCount);

void viewRecentLog();


// Appends a timestamped audit entry to mine_log.txt, continuing the serial for the same date (R11.1, R11.2).
// Parameters: sessionDate (DDMM), userName, action, details. Return value: void.
void logAction(string sessionDate, string userName, string action, string details) {
    ifstream file("mine_log.txt");
    int maxSerial = 0;
    if (file) {
        string line;
        while (getline(file, line)) {
            if (line.length() >= 9 && line[4] == '-' && line.substr(0, 4) == sessionDate) {
                int s = stoi(line.substr(5, 4));
                if (s > maxSerial) maxSerial = s;
            }
        }
        file.close();
    }

    string serialStr = to_string(maxSerial + 1);
    while (serialStr.length() < 4) serialStr = "0" + serialStr;

    ofstream write("mine_log.txt", ios::app);
    if (write) {
        write << sessionDate << "-" << serialStr << " > " << userName << " > " << action << " > " << details << endl;
        write.close();
    }
}

void pushUndo(string undoAction[],string undoUser[],string undoTag[],string undoName[],
    string undoMine[],string undoMedDate[],int undoEmpNo[], int undoSkill[], int undoHours[],
    char undoShift[],int &undoCount,string action,string userName,string tag,
    string name,string mine,int empNo,int hours, char shift, int skill,string medDate){
    if(undoCount==MAX_UNDO){
        for(int i = 0; i<MAX_UNDO-1;i++){
            undoAction[i] = undoAction[i+1];
            undoUser[i] = undoUser[i+1];
            undoTag[i] = undoTag[i+1];
            undoName[i] = undoName[i+1];
            undoMine[i] = undoMine[i+1];
            undoMedDate[i] = undoMedDate[i+1];
            undoEmpNo[i] = undoEmpNo[i+1];
            undoSkill[i] = undoSkill[i+1];
            undoHours[i] = undoHours[i+1];
            undoShift[i] = undoShift[i+1];

        }
        undoCount = MAX_UNDO - 1;        
    }

            undoAction[undoCount] = action;
            undoUser[undoCount] = userName;
            undoTag[undoCount] = tag;
            undoName[undoCount] = name;
            undoMine[undoCount] = mine;
            undoMedDate[undoCount] = medDate;
            undoEmpNo[undoCount] = empNo;
            undoSkill[undoCount] = skill;
            undoHours[undoCount] = hours;
            undoShift[undoCount] = shift;
            undoCount++;
}

void removeWorkerByIndex(int idx,string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts, int*& skills,int*& hours, string*& medDates, int &workerCount){
   int newCount = workerCount - 1;

   string * newtags = nullptr;
   string * newNames = nullptr;
   string * newMines = nullptr;
   int * newEmpNos = nullptr;
   char * newShifts = nullptr;
   int * newSkills = nullptr;
   int * newHours = nullptr;
   string * newMedDates = nullptr;

   if(newCount > 0){
    newtags = new string[newCount];
    newNames = new string[newCount];
    newMines = new string[newCount];
    newEmpNos = new int[newCount];
    newShifts = new char[newCount];
    newSkills = new int[newCount];
    newHours = new int[newCount];
    newMedDates = new string[newCount];

        int k = 0;
        for(int i = 0; i<workerCount; i++){
            if(i==idx){
                continue;
            }
            newtags[k] = tags[i];
            newNames[k] = names[i];
            newMines[k] = mines[i];
            newEmpNos[k] = empNos[i];
            newShifts[k] = shifts[i];
            newSkills[k] = skills[i];
            newHours[k] = hours[i];
            newMedDates[k] = medDates[i];
            k++;
        }
   }
        delete [] tags;
        delete [] names;
        delete [] mines;
        delete [] empNos;
        delete [] shifts;
        delete [] skills;
        delete [] hours;
        delete [] medDates;

        tags = newtags;     names = newNames;      mines = newMines;       empNos = newEmpNos;
        shifts = newShifts;      skills = newSkills;      hours = newHours;      medDates = newMedDates;

        workerCount = newCount;
}

// Grows all 8 dynamic worker arrays by 1 and appends a previously deleted worker's details.
// Parameters: 8 worker fields to restore, 8 worker array pointers by reference, workerCount by reference.
// Return value: none (void).
void restoreDeletedWorker(string tag, string name, string mine, int empNo,
                          char shift, int skill, int hr, string medDate,
                          string*& tags, string*& names, string*& mines,
                          int*& empNos, char*& shifts, int*& skills,
                          int*& hours, string*& medDates, int &workerCount) {
    int newCount = workerCount + 1;

    string* newTags = new string[newCount];
    string* newNames = new string[newCount];
    string* newMines = new string[newCount];
    int* newEmpNos = new int[newCount];
    char* newShifts = new char[newCount];
    int* newSkills = new int[newCount];
    int* newHours = new int[newCount];
    string* newMedDates = new string[newCount];

    for (int i = 0; i < workerCount; i++) {
        newTags[i] = tags[i];
        newNames[i] = names[i];
        newMines[i] = mines[i];
        newEmpNos[i] = empNos[i];
        newShifts[i] = shifts[i];
        newSkills[i] = skills[i];
        newHours[i] = hours[i];
        newMedDates[i] = medDates[i];
    }

    newTags[workerCount] = tag;
    newNames[workerCount] = name;
    newMines[workerCount] = mine;
    newEmpNos[workerCount] = empNo;
    newShifts[workerCount] = shift;
    newSkills[workerCount] = skill;
    newHours[workerCount] = hr;
    newMedDates[workerCount] = medDate;

    delete[] tags;
    delete[] names;
    delete[] mines;
    delete[] empNos;
    delete[] shifts;
    delete[] skills;
    delete[] hours;
    delete[] medDates;

    tags = newTags;
    names = newNames;
    mines = newMines;
    empNos = newEmpNos;
    shifts = newShifts;
    skills = newSkills;
    hours = newHours;
    medDates = newMedDates;

    workerCount = newCount;
}

// Undoes the most recent worker change if it belongs to currentName, saves workers.txt, and logs UNDO.
// Parameters: sessionDate, currentName, 10 undo arrays, undoCount (&), 8 worker pointers (*&), workerCount (&).
// Return value: none (void).
void performUndo(string sessionDate, string currentName, string undoAction[], string undoUser[],
                 string undoTag[], string undoName[], string undoMine[], string undoMedDate[],
                 int undoEmpNo[], int undoSkill[], int undoHours[], char undoShift[], int &undoCount,
                 string*& tags, string*& names, string*& mines, int*& empNos,
                 int*& hours, char*& shifts, int*& skills, string*& medDates, int &workerCount) {
    if (undoCount == 0) {
        cout << "Nothing to undo..." << endl;
        return;
    }

    int top = undoCount - 1;
    if (undoUser[top] != currentName) {
        cout << "Refused : newest change belongs to another user..." << endl;
        return;
    }

    if (undoAction[top] == "ADD") {
        int idx = findWorkerByTag(tags, workerCount, undoTag[top]);
        if (idx != NOT_FOUND) {
            removeWorkerByIndex(idx, tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount);
        }
    } else if (undoAction[top] == "EDIT") {
        int idx = findWorkerByTag(tags, workerCount, undoTag[top]);
        if (idx != NOT_FOUND) {
            names[idx] = undoName[top];
            hours[idx] = undoHours[top];
            medDates[idx] = undoMedDate[top];
        }
    } else if (undoAction[top] == "DELETE") {
        restoreDeletedWorker(undoTag[top], undoName[top], undoMine[top], undoEmpNo[top],
                             undoShift[top], undoSkill[top], undoHours[top], undoMedDate[top],
                             tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount);
    }

    undoCount--;
    saveWorkers(tags, names, hours, medDates, workerCount);
    logAction(sessionDate, currentName, "UNDO", "REVERSED " + undoAction[top] + " on " + undoTag[top]);
    cout << "Undo completed for " << undoTag[top] << "." << endl;
}

// Displays up to the last MAX_LOG_LINES non-empty entries from mine_log.txt, newest first.
// Parameters: none.
// Return value: none (void).
void viewRecentLog() {
    ifstream file("mine_log.txt");
    if (!file) {
        cout << "No log entries found..." << endl;
        return;
    }

    string recent[MAX_LOG_LINES];
    int count = 0;
    string line;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (count < MAX_LOG_LINES) {
            recent[count] = line;
            count++;
        } else if (count == MAX_LOG_LINES) {
            for (int i = 0; i <= MAX_LOG_LINES - 2; i++) {
                recent[i] = recent[i + 1];
            }
            recent[MAX_LOG_LINES - 1] = line;
        }
    }
    file.close();

    if (count == 0) {
        cout << "Log is empty..." << endl;
        return;
    }

    cout << "\n--- Recent Shift Log (Newest First) ---\n";
    for (int i = count - 1; i >= 0; i--) {
        cout << recent[i] << endl;
    }
}
