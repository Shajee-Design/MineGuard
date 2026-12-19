const string Workers_File = "workers.txt";
const string Rejected_File = "rejected.txt";


void freeWorkerArrays(string*& tags,string*& names,string*& mines,int*& empNos, char*& shifts, int*& skills,int*& hours,string*& medDates,int& workerCount);

bool isDuplicateTag(const string* tags,int workerCount, const string& targetTag);

int findWorkerByTag(const string*tags, int workerCount,string searchTag);

void saveWorkers(const string* tags, const string* names, const int* hours,const string* medDates, int workerCount);

void loadWorkers(string*& tags,string*& names,string*& mines,int*& empNos, char*& shifts, int*& skills,int*& hours,string*& medDates,int& workerCount);

void displayWorkers(const string* tags, const string* names, const string* mines,const int* empNos, const char* shifts, const int* skills,const int* hours, const string* medDates, int workerCount);

void appendWorkerToArray(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,const string& newTag,const string& newName,const string& newMine,int newEmpNo,char newShift,int newSkill,int newEmpHours, const string& newMedDate);

void addWorker(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount);

void updateWorker(const string* tags, string* names, const string* mines,
                  const int* empNos, const char* shifts, const int* skills,
                  int* hours, string* medDates, int workerCount,
                  string sessionDate, string currentUsername,
                  string undoAction[], string undoUser[], string undoTag[],
                  string undoName[], string undoMine[], string undoMedDate[],
                  int undoEmpNo[], int undoSkill[], int undoHours[],
                  char undoShift[], int &undoCount);

void removeWorkerFromArray(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,int removeIdx);

void deleteWorker(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount, 
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount);







void freeWorkerArrays(string*& tags,string*& names,string*& mines,int*& empNos, char*& shifts, int*& skills,int*& hours,string*& medDates,int& workerCount){
    delete[] tags;
    delete[] names;
    delete[] mines;
    delete[] empNos;
    delete[] shifts;
    delete[] skills;
    delete[] hours;
    delete[] medDates;

    //Pointers ko dubara nullptr kar dein taake dangling pointer na rahe
    tags = nullptr;
    names = nullptr;
    mines = nullptr;
    medDates = nullptr;
    empNos = nullptr;
    skills = nullptr;
    hours = nullptr;
    shifts = nullptr;

    // Count 0 kar dein
    workerCount = 0;
}

bool isDuplicateTag(const string* tags,int workerCount, const string& targetTag){
    for(int i = 0; i<workerCount; i++){
        if(tags[i]==targetTag){
            return true;
        }
    }
    return false;
}

int findWorkerByTag(const string*tags, int workerCount,string searchTag){
    searchTag = cleanTag(searchTag);

    for(int i = 0; i<workerCount ; i++){
        if(tags[i]==searchTag){
            return i;
        }
    }
    return NOT_FOUND;
}

void saveWorkers(const string* tags, const string* names, const int* hours,const string* medDates, int workerCount){
    ofstream  write(Workers_File);
        if(!write){
            cout<<"Error file not opening..."<<endl;
            return;
        }
        write<<workerCount<<endl;
    for(int i = 0; i<workerCount; i++){
        write<<tags[i]<<" "<<names[i]<<" "<<hours[i]<<" "<<medDates[i]<<endl;
    }
    write.close();
}

void loadWorkers(string*& tags,string*& names,string*& mines,int*& empNos, char*& shifts, int*& skills,int*& hours,string*& medDates,int& workerCount){

    freeWorkerArrays(tags,names,mines,empNos,shifts,skills,hours,medDates,workerCount);
 ifstream In_File(Workers_File);
    if (!In_File) {
    cout << "Error file not opening..." << endl;
    return;
    }
 ofstream rejFile(Rejected_File);
    int totalLines = 0;
    if (!(In_File >> totalLines) || totalLines <= 0) {
     In_File.close();
     rejFile.close();
     return;
    }
        // Allocate exact memory size for each of the 8 parallel arrays
    tags = new string[totalLines];
    names = new string[totalLines];
    mines = new string[totalLines];
    medDates = new string[totalLines];

    empNos = new int[totalLines];
    skills = new int[totalLines];
    hours = new int[totalLines];

    shifts = new char[totalLines];

    // Reset counters before reading worker lines
    workerCount = 0;
    int rejectedCount = 0;
    string rawTag,rawName,medDate,mine;
    int empHours = 0, empNo = 0,skill = 0;
    char shift = ' ', check = ' ';

    for(int i = 0; i<totalLines; i++){
        if (!(In_File >> rawTag >> rawName >> empHours >> medDate)) {
         break;
        }
        cleanTag(rawTag);
        string status = decodeMinerTag(rawTag,&mine,&empNo,&shift,&skill,&check);

    if (status != "VALID") {
        rejFile << rawTag << " " << rawName << " " << empHours << " " << medDate << " - " << status;
        if (status == "CHECK") {
        rejFile << " (expected " << check << ")";
        }
        rejFile << endl;
        rejectedCount++;
    continue;
    }
        if(isDuplicateTag(tags,workerCount,rawTag)){
            rejFile<<rawTag<<" "<<rawName<<" "<<empHours<<" "<<medDate<<" - DUPLICATE "<<endl;
            rejectedCount++;
            continue;
        }
        tags[workerCount] = rawTag;
        names[workerCount] = rawName;
        mines[workerCount] = mine;
        empNos[workerCount] = empNo;
        shifts[workerCount] = shift;
        skills[workerCount] = skill;
        hours[workerCount] = empHours;
        medDates[workerCount] = medDate;
        workerCount++;
    }
        In_File.close();
        rejFile.close();
        cout<<"Workers loaded : "<<workerCount<<" | Rejected Lines : "<<rejectedCount<<endl;
    
}

void displayWorkers(const string* tags, const string* names, const string* mines,const int* empNos, const char* shifts, const int* skills,const int* hours, const string* medDates, int workerCount){
    if(workerCount<=0){
        cout<<"No Workers registered..."<<endl<<endl;
        return;
    }
    cout<<left
        <<setw(16)<<"Tag"
        <<setw(22)<<"Name"
        <<setw(8)<<"Shift"
        <<setw(16)<<"Skill"
        <<setw(8)<<"Hours"
        <<setw(14)<<"Last Medical"<<endl;
    cout<<setfill('-')<<setw(84)<<""<<setfill(' ')<<endl;
    
        for(int i = 0; i<workerCount; i++){
        string copyName = names[i];
            for(int j = 0;copyName[j]!='\0';j++){
                if(copyName[j]=='_'){
                    copyName[j] = ' ';
                }
            }
            string skillText = Skill_Level[skills[i]-1];
            string formattedDate;
            if(medDates[i].length()==Date_Length){
                formattedDate = medDates[i].substr(0,2)+"/"+medDates[i].substr(2,2);

            }
            else{
                formattedDate = medDates[i];
            }
            cout<<left
                <<setw(16)<<tags[i]
                <<setw(22)<<copyName
                <<setw(8)<<shifts[i]
                <<setw(16)<<skillText
                <<setw(8)<<hours[i]
                <<setw(14)<<formattedDate<<endl;
                
        }


}

void appendWorkerToArray(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,const string& newTag,const string& newName,const string& newMine,int newEmpNo,char newShift,int newSkill,int newEmpHours, const string& newMedDate){
    // dyanmic array size change kr rhi existing arrays ka
    int newSize = workerCount + 1;
    string* newTags = new string[newSize];
    string* newNames = new string[newSize];
    string* newMines = new string[newSize];
    int* newEmpNos = new int[newSize];
    char* newShifts = new char[newSize];
    int* newSkills = new int[newSize];
    int* newHours = new int[newSize];
    string* newMedDates = new string[newSize];

    //existing arrays ka data in new dynamic arrays ma safe krna ha
    for(int i=0; i<workerCount; i++){
        newTags[i] = tags[i];
        newNames[i] = names[i];
        newMines[i] = mines[i];
        newEmpNos[i] = empNos[i];
        newShifts[i] = shifts[i];
        newSkills[i] = skills[i];
        newHours[i] = hours[i];
        newMedDates[i] = medDates[i];
    }
    // last index pr new data store ho rha 
    newTags[workerCount] = newTag;
    newNames[workerCount] = newName;
    newMines[workerCount] = newMine;
    newEmpNos[workerCount] = newEmpNo;
    newShifts[workerCount] = newShift;
    newSkills[workerCount] = newSkill;
    newHours[workerCount] = newEmpHours;
    newMedDates[workerCount] = newMedDate;

    // purani arrays ko reset krna ha
    delete[] tags;
    delete[] names;
    delete[] mines;
    delete[] empNos;
    delete[] shifts;
    delete[] skills;
    delete[] hours;
    delete[] medDates;

    tags = newTags;     names = newNames;    mines = newMines;     empNos = newEmpNos;      
    shifts = newShifts;  skills = newSkills;   hours = newHours;     medDates = newMedDates;
    workerCount++;



}
void addWorker(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount){
        string rawTag, mine;
        int empNo = 0, skill = 0;
        char shift = ' ', check = ' ';

        cout << "Enter a new Tag: ";
        getline(cin >> ws, rawTag); // ws is built-in C++ manipuator that clears any leftover spaces

        cleanTag(rawTag);

        string status = decodeMinerTag(rawTag, &mine, &empNo, &shift, &skill, &check);
       if (status != "VALID") {
         cout << "Invalid Tag (" << status;
           if (status == "CHECK") {
             cout << ", expected " << check;
            }
         cout << ")." << endl;
         return;
        }
        if (isDuplicateTag(tags, workerCount, rawTag)) {
        cout << "Error: Tag already exists." << endl;
        return;
        }
        
        string rawName;
        cout << "Enter worker name: ";
        getline(cin >> ws, rawName);
        for (int i = 0; i < rawName.length(); i++) {
        if (rawName[i] == ' ') {
            rawName[i] = '_';
        }
        }

        int empHours = 0;
        cout << "Enter hours worked: ";

        if (!readInt(empHours) || empHours < 0) {
         cout << "Invalid hours." << endl;
         return;
        }

        string newMedDate;
        cout << "Enter Medical Date (DDMM): ";
        cin >> newMedDate;
           if (!isValidDate(newMedDate)) {
             cout << "Error ! Invalid medical date (use valid DDMM)..." << endl;
             return;
            }
        appendWorkerToArray(tags,names,mines,empNos,shifts,skills,hours,medDates,workerCount,rawTag,rawName,mine,empNo,shift,skill,empHours,newMedDate);
        saveWorkers(tags,names,hours,medDates,workerCount);
        pushUndo(undoAction,undoUser,undoTag,undoName,undoMine,undoMedDate,undoEmpNo,undoSkill,undoHours,undoShift,undoCount,"ADD",currentUsername,rawTag,rawName,mine,empNo,empHours,shift,skill,newMedDate);
        logAction(sessionDate,currentUsername,"ADD","Added worker "+rawTag);
        cout<<"Worker added successfully!"<<endl;
}

void updateWorker(const string* tags, string* names, const string* mines,
                  const int* empNos, const char* shifts, const int* skills,
                  int* hours, string* medDates, int workerCount,
                  string sessionDate, string currentUsername,
                  string undoAction[], string undoUser[], string undoTag[],
                  string undoName[], string undoMine[], string undoMedDate[],
                  int undoEmpNo[], int undoSkill[], int undoHours[],
                  char undoShift[], int &undoCount){

    if (workerCount <= 0) {
        cout << "No workers Registered..." << endl;
        return;
    }

    string searchTag;
    cout << "Enter Worker Tag to update: ";
    getline(cin >> ws, searchTag);

    int idx = findWorkerByTag(tags, workerCount, searchTag);
    if (idx == NOT_FOUND) {
        cout << "Worker Not Found..." << endl;
        return;
    }

    // Purani values save karein taake EDIT undo ho sakay
    string oldName = names[idx];
    int oldHours = hours[idx];
    string oldMedDate = medDates[idx];

    cout << "===Menu===" << endl;
    cout << "1. Name" << endl;
    cout << "2. Hours Worked" << endl;
    cout << "3. Last Medical Date" << endl;

    int choice;
    cout << "Enter Choice : ";
    if (!readInt(choice)) {
        cout << "Invalid Choice..." << endl;
        return;
    }

    if (choice == 1) {
        string newName;
        cout << "Enter New Name : ";
        getline(cin >> ws, newName);
        for (int i = 0; newName[i] != '\0'; i++) {
            if (newName[i] == ' ') {
                newName[i] = '_';
            }
        }
        names[idx] = newName;
    }
    else if(choice == 2){
        int newHours;
        cout<<"Enter New Hours : ";
       if (!readInt(newHours) || newHours < 0) {
         cout << "Error ! Invalid or negative hours..." << endl;
         return;
        }
        hours[idx] = newHours;
    }

    else if(choice == 3){
        string newMedDate;
        cout<<"Enter New Medical Date : ";
        getline(cin>>ws,newMedDate);
        if (!isValidDate(newMedDate)) {
          cout << "Error ! Invalid medical date (use valid DDMM)..." << endl;
          return;
        }
        medDates[idx] = newMedDate;
    }
    else{
        cout<<"Invalid Choice..."<<endl;
        return;
    }
    pushUndo(undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate,
    undoEmpNo, undoSkill, undoHours, undoShift, undoCount,
    "EDIT", currentUsername, tags[idx], oldName, mines[idx],
    empNos[idx], oldHours, shifts[idx], skills[idx], oldMedDate);

    saveWorkers(tags,names,hours,medDates,workerCount);
    logAction(sessionDate,currentUsername,"EDIT","Update worker "+ tags[idx]);

    cout<<"Worker updated successfully!"<<endl;
}

void removeWorkerFromArray(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, int*& hours, string*& medDates,int &workerCount,int removeIdx){
    if(workerCount == 1){
        freeWorkerArrays(tags,names,mines,empNos,shifts,skills,hours,medDates,workerCount);
        return;
    }
    int newSize = workerCount - 1;

    string* newTags = new string[newSize];
    string* newNames = new string[newSize];
    string* newMines = new string[newSize];
    int* newEmpNos = new int[newSize];
    char* newShifts = new char[newSize];
    int* newSkills = new int[newSize];
    int* newHours = new int[newSize];
    string* newMedDates = new string[newSize];

    int j = 0;
    for(int i = 0; i<workerCount;i++){
        if(i==removeIdx){
            continue;
        }
        newTags[j] = tags[i];
        newNames[j] = names[i];
        newMines[j] = mines[i];
        newEmpNos[j] = empNos[i];
        newShifts[j] = shifts[i];
        newSkills[j] = skills[i];
        newHours[j] = hours[i];
        newMedDates[j] = medDates[i];
        j++;
    }
    delete[] tags;
    delete[] names;
    delete[] mines;
    delete[] empNos;
    delete[] shifts;
    delete[] skills;
    delete[] hours;
    delete[] medDates;

    tags = newTags;     names = newNames;    mines = newMines;     empNos = newEmpNos;   
    shifts = newShifts;     skills = newSkills;     hours = newHours;       medDates = newMedDates;       
    workerCount--;
}

void deleteWorker(string*& tags, string*& names, string*& mines, int*& empNos, char*& shifts,int*&skills, 
                    int*& hours, string*& medDates,int &workerCount, 
                    string sessionDate, string currentUsername,
                    string undoAction[], string undoUser[], string undoTag[],
                    string undoName[], string undoMine[], string undoMedDate[],
                    int undoEmpNo[], int undoSkill[], int undoHours[],
                    char undoShift[], int &undoCount){
                
                if(workerCount<=0){
                    cout<<"No worker registered..."<<endl;
                    return;
                }
                string searchTag;
                cout<<"Enter Worker Tag to Delete : ";
                getline(cin>>ws,searchTag);

                int idx = findWorkerByTag(tags,workerCount,searchTag);
                if(idx==NOT_FOUND){
                    cout<<"Worker not found..."<<endl;
                    return;
                }
                string deletedTag = tags[idx];
                pushUndo(undoAction, undoUser, undoTag, undoName, undoMine, undoMedDate,
                undoEmpNo, undoSkill, undoHours, undoShift, undoCount,
                "DELETE", currentUsername, tags[idx], names[idx], mines[idx],
                empNos[idx], hours[idx], shifts[idx], skills[idx], medDates[idx]);

                removeWorkerFromArray(tags, names, mines, empNos, shifts, skills, hours, medDates, workerCount, idx);
                saveWorkers(tags, names, hours, medDates, workerCount);
                logAction(sessionDate, currentUsername, "DELETE", "Deleted worker " + deletedTag);
                cout << "Worker deleted successfully!" << endl;
}
