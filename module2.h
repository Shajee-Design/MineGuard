#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// R2.1 CONSTANTS
const int Tag_Length = 13;
const int First_Hyphen = 3;
const int Second_Hyphen = 8;
const int Third_Hyphen = 11;
const int Mine_Start = 0;

// R2.2 CONSTANTS
const int Mine_Length = 3;
const int Emp_Start = 4; 
const int Emp_Length = 4;   
const int Min_Emp_No = 1000;
const int Max_Emp_No = 8999;
const int Shift_Pos = 9;
const int Skill_Pos = 10;
const int Skill_Length = 1;
const int Min_Skill = 1;
const int Max_Skill = 5;

// R2.3 - R2.7 CONSTANTS
const int Check_Pos = 12;
const int Check_Mod = 11;
const int Check_Ten = 10;
const int Mutiplier_Start = 1;
const int Skill_Multiplier = 5;
const string Skill_Level[] = {"Helper","Loader","Driller","Blaster","Foreman"};

// MODULE 2 PROTOTYPES
string cleanTag(string raw); // it checks a raw tag code and returns the clean code
string decodeMinerTag(string &tag,string* mine,int* employee,char* shift,int* skill,char* check);  // finds bugs in the tag code, find check character and returns valid if the tag is fine


string cleanTag(string raw){
    int length = 0;
    for(int i = 0; raw[i]!='\0';i++){
        length++;
    }
    
    int start = 0;
   while(start<length && raw[start] == ' '){
        start++;
    }
   
    int end = length-1;
   while(end>=start && raw[end]==' '){
       end--;
   }
     string cleaned = "";
    
    for(int i = start; i<=end; i++){
         char c = raw[i];
        if(islower(raw[i])){
          c = toupper(c);
        }
        cleaned+=c;
    }
    return cleaned;
}

string decodeMinerTag(string &tag,string* mine,int* employee,char* shift,int* skill,char* check){
    tag = cleanTag(tag);
    int length = 0;
    for(int i = 0; tag[i]!='\0'; i++){length++;}

    if(length!=Tag_Length){return "FORMAT";}
    if(tag[First_Hyphen]!='-' || tag[Second_Hyphen]!='-' || tag[Third_Hyphen]!='-'){return "FORMAT";}
    for(int i = Mine_Start;i<Mine_Length; i++){
        if(!isalpha(tag[i])){return "MINE";}
    }
    *mine = tag.substr(Mine_Start,Mine_Length);

    for(int i = Emp_Start; i<Emp_Length + Emp_Start; i++){
        if(!isdigit(tag[i])){ return "EMPLOYEE";}
    }
        int EmployeeNum = stoi(tag.substr(Emp_Start,Emp_Length));
        if(EmployeeNum<Min_Emp_No || EmployeeNum>Max_Emp_No){return "EMPLOYEE";}
        *employee = EmployeeNum;
    
        if(tag[Shift_Pos]!='A' && tag[Shift_Pos]!='B' && tag[Shift_Pos]!='C'){return "SHIFT"; }
        *shift = tag[Shift_Pos];
        
        if(!isdigit(tag[Skill_Pos])){return "SKILL";}

        int k = stoi(tag.substr(Skill_Pos,Skill_Length));

        if(k<Min_Skill || k>Max_Skill){return "SKILL";}
        *skill = k;
        int sum = 0;
        int multiplier =  Mutiplier_Start ;

        for(int i = Emp_Start; i<Emp_Start+Emp_Length; i++){
            int q = tag[i] - '0';
            sum = sum + (q*multiplier);
            multiplier++;
        }
        sum = sum + (k*Skill_Multiplier);
        int remainder = sum % Check_Mod;
        
        char expectedCheck;
        if(remainder==Check_Ten){
            expectedCheck = 'X';
        }
        else{
            expectedCheck = '0' + remainder;
        }
            *check = expectedCheck;
        
        if(tag[Check_Pos]!=expectedCheck){
            return "CHECK";
        }

    return "VALID";
}
