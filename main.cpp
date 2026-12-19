#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cctype>
using namespace std;

const int Max_Users = 100;
const int Max_Digit = 9;
const int Max_User_Attempts = 4;
const int Max_Session_Attempts = 6;
const int NOT_FOUND = -1;

const int Min_Pass_Length = 10;
const int Max_Pass_Length = 16;
const int Min_Pass_Digit = 2;
const int Min_Pass_Special = 1;
const int Next_Two = 2;
const int Min_User_Length = 4;
const int Max_User_Length = 10;
const int Exit_Choice = 0;
const int Date_Length = 4;
const int Day_Start = 0, Day_Len = 2;
const int Month_Start = 2, Month_Len = 2;
const int Min_Day = 1;
const int Min_Month = 1, Max_Month = 12;
const int Months_In_Year = 12;
const int DAYS_IN_MONTH[Months_In_Year] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Safely reads an integer from cin and clears invalid input.
// Parameters: val (int&). Return value: true if valid integer, false otherwise.
bool readInt(int &val);

#include "module2.h"

// Module 3 prototypes needed by Module 11
int findWorkerByTag(const string* tags, int workerCount, string searchTag);
void saveWorkers(const string* tags, const string* names, const int* hours,
                 const string* medDates, int workerCount);

#include "module11.h"

bool isValidDate(string dateStr);

#include "module3.h"
#include "module6.h"
#include "module4.h"
#include "module5.h"
#include "module7.h"
#include "module10.h"
#include "module8.h"

// ==================== MAIN.CPP PROTOTYPES ====================

// --- Module 1: User Authentication & Account Management ---

// Reads usernames, encoded passwords, roles, and failed attempts from users.txt.
// Parameters: userNames[], passwords[], roles[], attempts[], count (int&).
// Returns: true if users.txt opened successfully, false otherwise.
bool readUsers(string userNames[], string passwords[], char roles[], int attempts[], int &count);

// Encodes a plain password by reversing it, swapping letter case, and replacing digits with (9 - digit).
// Parameters: inputPass (string).
// Returns: encoded password string.
string encodedPasswords(string inputPass);

// Overwrites users.txt with the current user arrays and failed attempt counts.
// Parameters: userNames[], passwords[], roles[], attempts[], count (int&).
// Returns: void.
void updateUserFile(string userNames[], string passwords[], char roles[], int attempts[], int &count);

// Checks a password against security rules (length 10-16, starts with letter, digits, special char, no spaces, no triple repeat, no username).
// Parameters: newPass (string), userName (string).
// Returns: true if password meets all rules, false otherwise.
bool checkPassword(string newPass, string userName);

// Checks that a new username is 4 to 10 characters long using letters and digits only.
// Parameters: newUser (string).
// Returns: true if valid username, false otherwise.
bool isValidUsername(string newUser);

// Lets a Safety Officer create a new user, validates inputs, updates users.txt, and logs the action.
// Parameters: count (int&), userNames[], passwords[], roles[], attempts[], idx (int&), sessionDate (string).
// Returns: void.
void addUser(int &count, string userNames[], string passwords[], char roles[], int attempts[], int &idx, string sessionDate);

// Handles user login with lockout after max user attempts, session failure limit, and forced password reset.
// Parameters: Max_Session_Attempts (int), Max_User_Attempts (int), userNames[], passwords[], roles[], attempts[], count (int&), NOT_FOUND (int), sessionDate (string).
// Returns: logged-in user index, or NOT_FOUND if session limit is reached.
int loginUsers(int Max_Session_Attempts, int Max_User_Attempts, string userNames[], string passwords[], char roles[], int attempts[], int &count, int NOT_FOUND, string sessionDate);

// Lets a Safety Officer view and unlock locked user accounts, saves users.txt, and logs the unlock.
// Parameters: idx (int&), userNames[], passwords[], roles[], attempts[], count (int&), sessionDate (string).
// Returns: void.
void unlockUser(int &idx, string userNames[], string passwords[], char roles[], int attempts[], int &count, string sessionDate);

// Displays all registered accounts (username, role, failed attempts) without showing passwords (Safety Officer only).
// Parameters: userNames[], roles[], attempts[], count (int), idx (int).
// Returns: void.
void listAllUsers(const string userNames[], const char roles[], const int attempts[], int count, int idx);

// --- Session Setup & Menus ---

// Prints the Safety Officer menu options.
// Parameters: none.
// Returns: void.
void printOfficerMenu();

// Runs the Safety Officer menu loop and dispatches choices to Modules 1-8, 10, and 11.
// Parameters: login index, user arrays, worker dynamic arrays & count, session date/username/shift, undo stack, gas arrays, section/demand arrays, tunnel/escape arrays.
// Returns: void.
void SafetyOfficerMenu(int idx, string userNames[], string passwords[], char roles[], int attempts[],
                       int &count, string*& tags, string*& names, string*& mines, int*& empNos,
                       char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
                       string sessionDate, string currentUsername,
                       string undoAction[], string undoUser[], string undoTag[],
                       string undoName[], string undoMine[], string undoMedDate[],
                       int undoEmpNo[], int undoSkill[], int undoHours[], char undoShift[], int &undoCount,
                       char &shift, double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                       int failedCounts[], bool &gasLoaded, const string sectionNames[],
                       int secIds[], string secNames[], int secDepths[], int secTonnes[],
                       int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,
                       int tunnels[][Num_Junctions], bool &tunnelsLoaded,
                       string bestPathStr[], int bestDists[], double bestTimes[],
                       int pathCounts[], string escapeFlags[]);

// Prints the Supervisor menu options.
// Parameters: none.
// Returns: void.
void printSupervisorMenu();

// Runs the Supervisor menu loop and dispatches choices to worker, safety, escape, and crew modules.
// Parameters: worker dynamic arrays & count, session date/username/shift, undo stack, gas arrays, section/demand arrays, tunnel/escape arrays.
// Returns: void.
void SuperVisorMenu(string*& tags, string*& names, string*& mines, int*& empNos,
                    char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount, char shift,
                    double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                    int failedCounts[], bool &gasLoaded, const string sectionNames[],
                    int secIds[], string secNames[], int secDepths[], int secTonnes[],
                    int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,
                    int tunnels[][Num_Junctions], bool &tunnelsLoaded,
                    string bestPathStr[], int bestDists[], double bestTimes[],
                    int pathCounts[], string escapeFlags[]);

// Runs the read-only Guest menu loop for viewing and searching workers.
// Parameters: read-only worker parallel arrays, workerCount (int), sessionDate (const string&).
// Returns: void.
void GuestMenu(const string* tags, const string* names, const string* mines, const int* empNos,
               const char* shifts, const int* skills, const int* hours, const string* medDates,
               int workerCount, const string& sessionDate);

// Repeatedly prompts the user until a valid operational date (DDMM) and shift (A, B, or C) are entered.
// Parameters: sessionDate (string&), Shift (char&).
// Returns: void.
void setSessionDateAndShift(string &sessionDate, char &Shift);

// Directs the logged-in user to the Safety Officer, Supervisor, or Guest menu based on role.
// Parameters: session info, login index, user arrays, worker dynamic arrays & count, undo stack, gas arrays, section/demand arrays, tunnel/escape arrays.
// Returns: void.
void roleMenu(string sessionDate, string currentUsername, char Shift, int idx,
              string userNames[], string passwords[], char roles[], int attempts[], int &count,
              string*& tags, string*& names, string*& mines, int*& empNos,
              char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
              string undoAction[], string undoUser[], string undoTag[],
              string undoName[], string undoMine[], string undoMedDate[],
              int undoEmpNo[], int undoSkill[], int undoHours[],
              char undoShift[], int &undoCount,
              double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
              int failedCounts[], bool &gasLoaded, const string sectionNames[],
              int secIds[], string secNames[], int secDepths[], int secTonnes[],
              int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,
              int tunnels[][Num_Junctions], bool &tunnelsLoaded,
              string bestPathStr[], int bestDists[], double bestTimes[],
              int pathCounts[], string escapeFlags[]);

// Initializes module arrays for a login session, loads workers, launches the role menu, and frees worker memory on logout.
// Parameters: user arrays, session date, roles, Shift, attempts, loginIdx, count, undo stack, gas arrays, sectionNames[].
// Returns: void.
void runMineGuard(string userNames[], string passwords[], string sessionDate, char roles[],
                  char Shift, int attempts[], int loginIdx, int &count,
                  string undoAction[], string undoUser[], string undoTag[],
                  string undoName[], string undoMine[], string undoMedDate[],
                  int undoEmpNo[], int undoSkill[], int undoHours[],
                  char undoShift[], int &undoCount,
                  double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                  int failedCounts[], bool &gasLoaded, const string sectionNames[]);


bool readInt(int &val) {
    if (cin >> val) {
        return true;
    }
    cin.clear();
    cin.ignore(1000, '\n');
    return false;
}

bool readUsers(string userNames[],string passwords[],char roles[],int attempts[],int &count){
    ifstream infile("users.txt");

    if(!infile){
        cout<<"Error... file not opening";
        return false;
    }
     while(count<Max_Users && (infile>>userNames[count]>>passwords[count]>>roles[count]>>attempts[count])){
        count++;
     }
     infile.close();


     return true;
}

string encodedPasswords(string inputPass){
    string  encodedPassword = "";
    int length = 0;
    for(int i = 0;inputPass[i]!='\0';i++){
        length++;
    }
    for(int i = length-1; i>=0; i--){
        char c = inputPass[i];
    if(islower(c)){
        c = toupper(c);
    }
    else if(isupper(c)){
        c = tolower(c);
    }
    else if (isdigit(c)){
        int digit = c -'0'; 
        int newDigit = Max_Digit - digit;
        c = '0' + newDigit;

    }
    encodedPassword+=c;
    }
    return encodedPassword;   
}

void updateUserFile(string userNames[],string passwords[],char roles[],int attempts[],int &count){
    ofstream write("users.txt");
    if(!write) {
        cout<<"No such file available"<<endl;
        return;
    }
    else{
        for(int i = 0; i<count; i++){
        write<<userNames[i]<<" "<<passwords[i]<<" "<<roles[i]<<" "<<attempts[i]<<endl;
        }
    }
    write.close();
}

bool checkPassword(string newPass, string userName){
    int length = 0;
    for(int i = 0; newPass[i]!='\0'; i++){
        length++;
    }
    if(length<Min_Pass_Length || length>Max_Pass_Length || !isalpha(newPass[0])){
        return false;
    }
    int digitCount = 0, specialChar = 0;

    for(int i = 0; i<length; i++){
        if(newPass[i]==' '){
        return false;
        }
        if(isdigit(newPass[i])){    // else if iss liye use nhi kiya kukeh hrr condition check krni ha
            digitCount++;
        }
        if(newPass[i]=='!' || newPass[i]=='&' || newPass[i]=='*' || newPass[i]=='?'){
            specialChar++;
        }
        if(i+ Next_Two < length && newPass[i]==newPass[i+1] && newPass[i]==newPass[i+2]){
            return false;
        }
        string lowerPass = newPass, lowerUser = userName;
    for (int i = 0; i < lowerPass.length(); i++) lowerPass[i] = tolower(lowerPass[i]);
    for (int i = 0; i < lowerUser.length(); i++) lowerUser[i] = tolower(lowerUser[i]);

    if (lowerPass.find(lowerUser) != string::npos) {
    return false;
}
    }      
    if(digitCount < Min_Pass_Digit || specialChar < Min_Pass_Special){
            return false;
    }
    return true;
}

// Checks that a new username is 4 to 10 characters long using letters and digits only (R1.7).
// Parameters: newUser (string). Return value: true if valid, false otherwise.
bool isValidUsername(string newUser) {
    int length = 0;
    for(int i = 0; newUser[i]!='\0';i++){
        length++;
    }
    if (length < Min_User_Length || length > Max_User_Length) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)newUser[i];
        if (!isalpha(ch) && !isdigit(ch)) {
            return false;
        }
    }
    return true;
}

// Adds a new user account if caller is Safety Officer and inputs meet policy rules (R1.5, R1.7).
// Parameters: count (&), userNames[], passwords[], roles[], attempts[], idx (&). Return value: void.
void addUser(int &count, string userNames[], string passwords[], char roles[], int attempts[], int &idx,string sessionDate) {
    string newUser, newPass;
    char newRole;
    if (count >= Max_Users) {
        cout << "Cannot Add more users..." << endl;
        return;
    }
    if (roles[idx] != 'O') {
        cout << "Access Denied! Contact Safety Officer..." << endl;
        return;
    }
    cout << "Enter new Username : ";
    getline(cin >> ws, newUser);
    if (!isValidUsername(newUser)) {
        cout << "Invalid username (use 4 to 10 letters and digits only)..." << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        if (userNames[i] == newUser) {
            cout << "User already exists..." << endl;
            return;
        }
    }
    cout << "Enter the role (O,S or G) : ";
    cin >> newRole;
    newRole = toupper(newRole);
    if (newRole != 'O' && newRole != 'S' && newRole != 'G') {
        cout << "Invalid role entered..." << endl;
        return;
    }
    cout << "Enter New Password : ";
    getline(cin >> ws, newPass);
    if (!checkPassword(newPass, newUser)) {
        cout << "Password does not meet security rules..." << endl;
        return;
    }
    userNames[count] = newUser;
    passwords[count] = encodedPasswords(newPass);
    roles[count] = newRole;
    attempts[count] = 0;
    count++;
    updateUserFile(userNames, passwords, roles, attempts, count);
    logAction(sessionDate, userNames[idx], "USER-ADD", "Created user " + newUser);
    cout << "New User Created successfully..." << endl;
}


int loginUsers(int Max_Session_Attempts,int Max_User_Attempts,string userNames[],string passwords[],char roles[],int attempts[],int &count,int NOT_FOUND,string sessionDate){
    int sessionFailures = 0;
    string inputUser,inputPass;
    string logDate = (sessionDate == "") ? "0000" : sessionDate;
    while(sessionFailures < Max_Session_Attempts ){
        cout<<"Enter Username : ";
        cin>>inputUser;
        cout<<"Enter Password : ";
        cin>>inputPass;

        int idx = NOT_FOUND;
        for(int i = 0; i<count; i++){
            if(inputUser==userNames[i]){
                idx = i;
                break;
            }
        }
        if(idx==NOT_FOUND){
            sessionFailures++;
            cout<<"Invaid Username or password..."<<endl;
        }
        else if(attempts[idx]>=Max_User_Attempts){
            sessionFailures++;
            cout<<"Account is locked. Contact Safety Officer..."<<endl;
        }
        else if (encodedPasswords(inputPass) != passwords[idx]) {
            attempts[idx]++;
            sessionFailures++;
            updateUserFile(userNames, passwords, roles, attempts, count);

            if (attempts[idx] == Max_User_Attempts) {
            cout << "Wrong Password. Account is now locked..." << endl;
            logAction(logDate, userNames[idx], "LOCKED", "Account locked after max attempts");
            } 
            else {
            int attemptsLeft = Max_User_Attempts - attempts[idx];
            cout << "Wrong Password. Attempts left are : " << attemptsLeft << endl;
            logAction(logDate, userNames[idx], "LOGIN-FAIL", "Wrong password");
            }
        }
      else{
            attempts[idx] = 0;
            if (!checkPassword(inputPass, userNames[idx])) {
                 cout << "Password does not meet security rules. You must set a new password." << endl;
                 string newPass;
                 while (true) {
                     cout << "Enter New Password : ";
                     getline(cin >> ws, newPass);
                     if (checkPassword(newPass, userNames[idx])) {
                     passwords[idx] = encodedPasswords(newPass);
                     updateUserFile(userNames, passwords, roles, attempts, count);
                     cout << "Password updated successfully!" << endl;
                     logAction(logDate,userNames[idx],"PASSWORD-CHANGE","Password updated on login");
                     break;
                      }
                     cout << "Invalid password. Try again..." << endl;
                    }
            }
            
            updateUserFile(userNames,passwords,roles,attempts,count);
            cout<<"Login successful..."<<endl;
            logAction(logDate,userNames[idx],"LOGIN","User logged in");
            return idx;
        }
        
    }
    cout<<"Max session reached. Program is closing..."<<endl;
    return NOT_FOUND;
    
}


void unlockUser(int &idx,string userNames[],string passwords[],char roles[],int attempts[],int &count,string sessionDate){
    if(roles[idx]!='O'){
        cout<<"Access denied.Contact Safety Officer..."<<endl;
        return;
    }
    // check krta keh konsa account lock ha aur konsa nhi
    bool anylocked = false;
    for(int i = 0; i<count; i++){
        if(attempts[i]>=Max_User_Attempts){
            cout<<"Account with Username "<<userNames[i]<<" is locked "<<endl;
            anylocked = true;
        }    
    }
    if(anylocked==false){
        cout<<"No locked accounts found..."<<endl;
        return;
    }
    string targetUser;
    int targetidx = NOT_FOUND;
    cout<<"Search Username :";
    cin>>targetUser;
    for(int i = 0; i<count; i++){
        if(userNames[i]==targetUser){
            targetidx=i;
            break;
        }
    }
    if(targetidx==NOT_FOUND){
        cout<<"User not found..."<<endl<<endl;
    }
    else if(attempts[targetidx]<Max_User_Attempts){
        cout<<"Account is not locked..."<<endl<<endl;
    }
    else{
        attempts[targetidx]=0;
        updateUserFile(userNames,passwords,roles,attempts,count);
        logAction(sessionDate, userNames[idx],"UNLOCK","Unlocked user "+targetUser);
        cout<<"Account unlocked successfully..."<<endl<<endl;
    }
}

// Displays all registered users (username, role, failed attempts) without passwords (R1.7).
// Parameters: userNames[], roles[], attempts[], count (int), idx (int). Return value: void.
void listAllUsers(const string userNames[], const char roles[], const int attempts[], int count, int idx) {
    if (roles[idx] != 'O') {
        cout << "Access Denied! Contact Safety Officer..." << endl;
        return;
    }
    cout << endl << "=== Registered Users ===" << endl;
    cout << left << setw(16) << "Username" << setw(8) << "Role" << setw(10) << "Attempts" << endl;
    cout << setfill('-') << setw(34) << "" << setfill(' ') << endl;
    for (int i = 0; i < count; i++) {
        cout << left << setw(16) << userNames[i] << setw(8) << roles[i] << setw(10) << attempts[i] << endl;
    }
    cout << endl;
}

void printOfficerMenu() {
    cout << "=== Safety Officer Menu ===" << endl;
    cout << "1. Create New User" << endl;
    cout << "2. Unlock Locked Account" << endl;
    cout << "3. Display All Workers" << endl;
    cout << "4. Add Worker" << endl;
    cout << "5. Update Worker (Name / Hours / Medical Date)" << endl;
    cout << "6. Delete Worker" << endl;
    cout << "7. Undo Last Worker Change" << endl;
    cout << "8. View Recent Log" << endl;
    cout << "9. Search Workers" << endl;
    cout << "10. Worker Fitness Check" << endl;
    cout << "11. Methane Gas Monitor" << endl;
    cout << "12. Section Registry & Crew Demand" << endl;
    cout << "13. Escape Route Planner" << endl;
    cout << "14. Crew Assignment Engine" << endl;
    cout << "15. List All Users" << endl;
    cout << "0. Logout" << endl << endl;
    cout << "Enter Choice : ";
}

void SafetyOfficerMenu(int idx, string userNames[], string passwords[], char roles[], int attempts[],
                       int &count, string*& tags, string*& names, string*& mines, int*& empNos,
                       char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
                       string sessionDate, string currentUsername,
                       string undoAction[], string undoUser[], string undoTag[],
                       string undoName[], string undoMine[], string undoMedDate[],
                       int undoEmpNo[], int undoSkill[], int undoHours[], char undoShift[], int &undoCount,
                       char &shift, double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                       int failedCounts[], bool &gasLoaded, const string sectionNames[],
                       int secIds[], string secNames[], int secDepths[], int secTonnes[],
                       int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,int tunnels[][Num_Junctions], bool &tunnelsLoaded,
                        string bestPathStr[], int bestDists[], double bestTimes[],
                        int pathCounts[], string escapeFlags[]) {
            int choice = 0;
  do{ 
            printOfficerMenu();
            if (!readInt(choice)) {
            choice = -1;
            }
         switch (choice) {
            case 1: addUser(count, userNames, passwords, roles, attempts, idx,sessionDate); break;
            case 2: unlockUser(idx, userNames, passwords, roles, attempts, count,sessionDate); break;
            case 3: displayWorkers(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount); break;
            case 4:
                addWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount,sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine,undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount);
                break;
            case 5:
                updateWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount,sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName,undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount);
                break;
            case 6:
                deleteWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount,sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount);
                break;
            case 7:
                performUndo(sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine,undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount,tags, names, mines, empNos, hours, shifts, skills, medDates, workerCount);
                break;
            case 8: viewRecentLog(); break;
            case 9: runModule4Menu(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate); break;
            case 10: runFitnessCheck(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate, shift); break;
            case 11: runModule5Menu(gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames); break;
            case 12: runModule7Menu(secIds, secNames, secDepths, secTonnes, secScores, priorityOrder, demand, sectionsLoaded); break;
            case 13: runModule10Menu(tunnels, tunnelsLoaded, gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags, sessionDate); break;
            case 14: runModule8Menu(names, empNos, shifts, skills, hours, medDates, workerCount, sessionDate, currentUsername, shift, gasReadings, wasFailed, failedCounts, gasLoaded, secIds, secNames, secDepths, secTonnes, secScores, priorityOrder, demand, sectionsLoaded, tunnels, tunnelsLoaded, sectionNames, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags); break;
            case 15: listAllUsers(userNames, roles, attempts, count, idx); break;
            case Exit_Choice: cout << "Logging Out..." << endl << endl; break;
            default: cout << "Invalid Choice..." << endl << endl;
        }
     } while (choice != Exit_Choice);
}

void printSupervisorMenu() {
    cout << "=== Supervisor Menu ===" << endl;
    cout << "1. Display All Workers" << endl;
    cout << "2. Add Worker" << endl;
    cout << "3. Update Worker (Name / Hours / Medical Date)" << endl;
    cout << "4. Delete Worker" << endl;
    cout << "5. Undo Last Worker Change" << endl;
    cout << "6. Search Workers" << endl;
    cout << "7. Worker Fitness Check" << endl;
    cout << "8. Methane Gas Monitor" << endl;
    cout << "9. Section Registry & Crew Demand" << endl;
    cout << "10. Escape Route Planner" << endl;
    cout << "11. Crew Assignment Engine" << endl;
    cout << "0. Logout" << endl << endl;
    cout << "Enter Choice : ";
}

void SuperVisorMenu(string*& tags, string*& names, string*& mines, int*& empNos,
                    char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount, char shift,
                    double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                    int failedCounts[], bool &gasLoaded, const string sectionNames[],
                    int secIds[], string secNames[], int secDepths[], int secTonnes[],
                    int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,
                    int tunnels[][Num_Junctions], bool &tunnelsLoaded,
                    string bestPathStr[], int bestDists[], double bestTimes[],
                    int pathCounts[], string escapeFlags[]) {
    int choice = 0;
    do {
        printSupervisorMenu();
        if (!readInt(choice)) choice = -1;
        switch (choice) {
            case 1: displayWorkers(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount); break;
            case 2: addWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount, sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount); break;
            case 3: updateWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount, sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount); break;
            case 4: deleteWorker(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount, sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount); break;
            case 5: performUndo(sessionDate, currentUsername, undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount, tags, names, mines, empNos, hours, shifts, skills, medDates, workerCount); break;
            case 6: runModule4Menu(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate); break;
            case 7: runFitnessCheck(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate, shift); break;
            case 8: runModule5Menu(gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames); break;
            case 9: runModule7Menu(secIds, secNames, secDepths, secTonnes, secScores, priorityOrder, demand, sectionsLoaded); break;
            case 10: runModule10Menu(tunnels, tunnelsLoaded, gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags, sessionDate); break;
            case 11: runModule8Menu(names, empNos, shifts, skills, hours, medDates, workerCount, sessionDate, currentUsername, shift, gasReadings, wasFailed, failedCounts, gasLoaded, secIds, secNames, secDepths, secTonnes, secScores, priorityOrder, demand, sectionsLoaded, tunnels, tunnelsLoaded, sectionNames, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags); break;
            case Exit_Choice: cout << "Logging out..." << endl << endl; break;
            default: cout << "Invalid Choice..." << endl << endl;
        }
    } while (choice != Exit_Choice);
}

// yeh condition letter entry kay liye ha takeh infinite loop or case 0 na hoo

// Displays the read-only Guest menu with worker listing and search (R1.7).
// Parameters: worker parallel arrays, workerCount (int), sessionDate (DDMM). Return value: void.
void GuestMenu(const string* tags, const string* names, const string* mines, const int* empNos,
               const char* shifts, const int* skills, const int* hours, const string* medDates,
               int workerCount, const string& sessionDate) {
    int choice = 0;
    do {
        cout << "=== Guest Menu ===" << endl;
        cout << "1. Display All Workers" << endl;
        cout << "2. Search Workers" << endl;
        cout << "0. Logout" << endl << endl;
        cout << "Enter Choice : "; // idhr lines zyada use ni hui iss liye print krne kay liye helper function ni bnaya
        if (!readInt(choice)) {
            choice = -1;
        }
        switch (choice) {
            case 1:
                displayWorkers(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount);
                break;
            case 2:
                runModule4Menu(tags, names, shifts, skills, hours, medDates, workerCount, sessionDate);
                break;
            case Exit_Choice:
                cout << "Logging out..." << endl << endl;
                break;
            default:
                cout << "Invalid Choice..." << endl << endl;
        }
    } while (choice != Exit_Choice);
}

bool isValidDate(string dateStr){
    int length = 0;
    for(int i = 0; dateStr[i]!='\0';i++){
        length++;
    }

    if (length != Date_Length) {
    return false;
    }
    for (int i = 0; i < Date_Length; i++) {
       if (!isdigit(dateStr[i])) {
         return false;
        }
    }
    int day = stoi(dateStr.substr(Day_Start,Day_Len));
    int month = stoi(dateStr.substr(Month_Start,Month_Len));
    if(month<Min_Month || month>Max_Month){
        return false;
    }
    if(day<Min_Day || day>DAYS_IN_MONTH[month-1]){
        return false;
    }
    return true;
}

void setSessionDateAndShift(string &sessionDate,char &Shift){
    while(true){
        cout<<"Enter Operational Date (DDMM) : ";
        cin>>sessionDate;
        if(isValidDate(sessionDate)){
            break;
        }
        else{
            cout<<"INVALID DATE FORMAT OR RANGE TRY AGAIN..."<<endl; 
        }
    }
    while(true){
        cout<<"Select Shift (A, B or C) : ";
        cin>>Shift;
        Shift = toupper(Shift);
        if(Shift == 'A' || Shift =='B' || Shift =='C'){
            break;
        }
        else{
            cout << "INVALID SHIFT. ENTER A, B OR C..." << endl << endl;
        }
    }
    cout<<"Session initialized for Date : "<<sessionDate<<" | Shift: "<<Shift<<endl<<endl;
}

void roleMenu(string sessionDate, string currentUsername, char Shift, int idx,
              string userNames[], string passwords[], char roles[], int attempts[], int &count,
              string*& tags, string*& names, string*& mines, int*& empNos,
              char*& shifts, int*& skills, int*& hours, string*& medDates, int &workerCount,
              string undoAction[], string undoUser[], string undoTag[],
              string undoName[], string undoMine[], string undoMedDate[],
              int undoEmpNo[], int undoSkill[], int undoHours[],
              char undoShift[], int &undoCount,
              double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
              int failedCounts[], bool &gasLoaded, const string sectionNames[],
              int secIds[], string secNames[], int secDepths[], int secTonnes[],
              int secScores[], int priorityOrder[], int demand[][M7_Num_Skills], bool &sectionsLoaded,
              int tunnels[][Num_Junctions], bool &tunnelsLoaded,
              string bestPathStr[], int bestDists[], double bestTimes[],
              int pathCounts[], string escapeFlags[]) {
    char CurrentRole = roles[idx];
    cout << "WELCOME TO MINEGUARD " << userNames[idx] << " ( " << roles[idx] << " )" << endl;

    if (CurrentRole == 'O') {
       SafetyOfficerMenu(idx, userNames, passwords, roles, attempts,count, tags, names, mines, empNos,shifts, skills, hours, medDates, workerCount,sessionDate, currentUsername,undoAction, undoUser, undoTag,
                          undoName, undoMine, undoMedDate, undoEmpNo, undoSkill, undoHours, undoShift, undoCount, Shift,
                          gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames,
                          secIds, secNames, secDepths, secTonnes,
                          secScores, priorityOrder, demand, sectionsLoaded,
                          tunnels, tunnelsLoaded, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags);
    } else if (CurrentRole == 'S') {
        SuperVisorMenu(tags, names, mines, empNos,
                       shifts, skills, hours, medDates, workerCount,sessionDate, currentUsername, undoAction, undoUser, undoTag,
                       undoName, undoMine, undoMedDate,undoEmpNo, undoSkill, undoHours, undoShift, undoCount, Shift,
                       gasReadings, wasFailed, failedCounts, gasLoaded, sectionNames,
                       secIds, secNames, secDepths, secTonnes,
                       secScores, priorityOrder, demand, sectionsLoaded,
                       tunnels, tunnelsLoaded, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags);
    } else if (CurrentRole == 'G') {
        GuestMenu(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount, sessionDate);
    }
}

void runMineGuard(string userNames[], string passwords[], string sessionDate, char roles[],
                  char Shift, int attempts[], int loginIdx, int &count,
                  string undoAction[], string undoUser[], string undoTag[],
                  string undoName[], string undoMine[], string undoMedDate[],
                  int undoEmpNo[], int undoSkill[], int undoHours[],
                  char undoShift[], int &undoCount, double gasReadings[][Num_Gas_Slots], bool wasFailed[][Num_Gas_Slots],
                  int failedCounts[], bool &gasLoaded, const string sectionNames[]) {
    // Module 3 pointers
    string *tags = nullptr, *names = nullptr, *mines = nullptr, *medDates = nullptr;
    int *empNos = nullptr, *skills = nullptr, *hours = nullptr;
    char *shifts = nullptr;
    int workerCount = 0;

    // Module 7 arrays
    int secIds[M7_Num_Sections] = {0}, secDepths[M7_Num_Sections] = {0}, secTonnes[M7_Num_Sections] = {0};
    int secScores[M7_Num_Sections] = {0}, priorityOrder[M7_Num_Sections] = {0}, demand[M7_Num_Sections][M7_Num_Skills] = {0};
    string secNames[M7_Num_Sections];
    bool sectionsLoaded = false;

    // Module 10 arrays
    int tunnels[Num_Junctions][Num_Junctions] = {0}, bestDists[Num_Sections] = {0}, pathCounts[Num_Sections] = {0};
    double bestTimes[Num_Sections] = {0.0};
    string bestPathStr[Num_Sections], escapeFlags[Num_Sections];
    bool tunnelsLoaded = false;

    string currentUsername = userNames[loginIdx];

    loadWorkers(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount);
    roleMenu(sessionDate, currentUsername, Shift, loginIdx, userNames, passwords, roles, attempts, count,
             tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount,
             undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate,
             undoEmpNo, undoSkill, undoHours, undoShift, undoCount,
             gasReadings, wasFailed, failedCounts, gasLoaded, Default_Section_Names,
             secIds, secNames, secDepths, secTonnes, secScores, priorityOrder, demand, sectionsLoaded,
             tunnels, tunnelsLoaded, bestPathStr, bestDists, bestTimes, pathCounts, escapeFlags);
    freeWorkerArrays(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount);
}

int main() {
    string userNames[Max_Users], passwords[Max_Users], sessionDate;
    char roles[Max_Users], Shift;
    int attempts[Max_Users], count = 0;
    // Persistent Module 11 undo stack (stays alive across user logins)
    string undoAction[MAX_UNDO], undoUser[MAX_UNDO], undoTag[MAX_UNDO];
    string undoName[MAX_UNDO], undoMine[MAX_UNDO], undoMedDate[MAX_UNDO];
    int undoEmpNo[MAX_UNDO], undoSkill[MAX_UNDO], undoHours[MAX_UNDO];
    char undoShift[MAX_UNDO];
    int undoCount = 0;
    double gasReadings[Num_Sections][Num_Gas_Slots] = {0};
    bool wasFailed[Num_Sections][Num_Gas_Slots] = {false};
    int failedCounts[Num_Sections] = {0};
    bool gasLoaded = false;
    if (!readUsers(userNames, passwords, roles, attempts, count)) {
        return 0;
    }
    bool sessionSet = false;
    char continueChoice = 'Y';
    while (toupper(continueChoice) == 'Y') {   // iss se yeh hoga keh agr eik user log out krta tou dusra login kr skta
        int loginIdx = loginUsers(Max_Session_Attempts, Max_User_Attempts,
                                  userNames, passwords, roles, attempts, count, NOT_FOUND,sessionDate);
        if (loginIdx == NOT_FOUND) {
            return 0;
        }
        if (!sessionSet) {
            setSessionDateAndShift(sessionDate, Shift);
            sessionSet = true;
        }
        runMineGuard(userNames, passwords, sessionDate, roles,Shift, attempts, loginIdx, count,undoAction, undoUser, undoTag,undoName, undoMine, undoMedDate,undoEmpNo, undoSkill, undoHours,undoShift, undoCount,gasReadings, wasFailed,failedCounts, gasLoaded, Default_Section_Names);
         cout << "Login as another user? (Y/N): ";
         cin >> continueChoice;
         }return 0;
}