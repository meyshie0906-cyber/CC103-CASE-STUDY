#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
#include <cctype>
#include <vector>
#include <conio.h>

using namespace std;

const int MAX_PROJECTS = 100;
const int COLS = 7;

string table[MAX_PROJECTS][COLS];
int projectCount = 0;

const string ADMIN_PASS = "admin123";

string getConfirmation(const string& message) {
    string ans;
    while (true) {
        cout << message << " (y/n): ";
        getline(cin, ans);

        if (ans.length() == 1) {
            char ch = tolower(ans[0]);
            if (ch == 'y' || ch == 'n') return string(1, ch);
        }

        cout << "Invalid input! Enter ONLY 'y' or 'n'.\n";
    }
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int inputMenuChoice(int max = 5) {
    string user;
    while (true) {
        cout << "Choice: ";
        getline(cin, user);

        if (user.length() == 1 && isdigit(user[0])) {
            int val = user[0] - '0';

            if (val >= 0 && val <= max)
                return val;
        }

        cout << "Invalid input! Enter a number from 0 to " << max << " with no spaces.\n";
    }
}

string inputProjectName() {
    string name;
    while (true) {
        cout << "Project Name (or 'back' to cancel): ";
        getline(cin, name);
        if (name == "back") return "";
        if (name.empty() || all_of(name.begin(), name.end(), ::isspace)) {
            cout << "Project name cannot be empty!\n";
            continue;
        }
        if (!all_of(name.begin(), name.end(), [](char c){ return isalnum(c)||c==' '; })) {
            cout << "Letters and numbers only!\n";
            continue;
        }
        return name;
    }
}

string inputContractorName() {
    string name;
    while (true) {
        cout << "Contractor Name (or 'back' to cancel): ";
        getline(cin, name);
        if (name=="back") return "";
        if (name.empty() || all_of(name.begin(), name.end(), ::isspace)) {
            cout << "Name cannot be empty!\n";
            continue;
        }
        if (!all_of(name.begin(), name.end(), [](char c){ return isalpha(c)||c==' '||c=='.'||c==','; })) {
            cout << "Letters, spaces, dots and commas only! No numbers.\n";
            continue;
        }
        return name;
    }
}

bool isValidBudget(const string& input) {
    bool dotSeen=false;
    if(input.empty()) return false;
    for(char c: input){
        if(c=='.'){
            if(dotSeen) return false;
            dotSeen=true;
        } else if(!isdigit(c)) return false;
    }
    return true;
}

double inputBudget(const string& prompt) {
    string input;
    while(true){
        cout<<prompt<<" (or 'back' to cancel): ";
        getline(cin,input);
        if(input=="back") return -1;
        if(!isValidBudget(input)){ cout<<"Invalid input! Numbers only.\n"; continue; }
        double val=0;
        try { val = stod(input); } catch(...) { cout<<"Invalid numeric value!\n"; continue; }
        if(val>1e15){ cout<<"Budget cannot exceed 1 Quadrillion!\n"; continue; }
       if (val <= 0) {
        cout << "Budget must be greater than 0!\n";
        continue;
        }
        return val;
            }
        }

bool isLeap(int year){ return (year%4==0 && (year%100!=0 || year%400==0)); }
bool validDayMonth(int day,int month,int year){
    if(month==2) return day<=(isLeap(year)?29:28);
    if(month==4||month==6||month==9||month==11) return day<=30;
    return day<=31;
}

string inputDate(const string& prompt){
    string date;
    while(true){
        cout<<prompt<<" (DD/MM/YYYY) (or 'back' to cancel): ";
        getline(cin,date);
        if(date=="back") return "";
        if(date.length()!=10 || date[2]!='/'||date[5]!='/'){ cout<<"Invalid format!\n"; continue; }
        try{
            int d=stoi(date.substr(0,2)), m=stoi(date.substr(3,2)), y=stoi(date.substr(6,4));
            if(d<1||d>31){cout<<"Day 1-31\n"; continue;}
            if(m<1||m>12){cout<<"Month 1-12\n"; continue;}
            if(y<2025){cout<<"Year 2025 onwards\n"; continue;}
            if(!validDayMonth(d,m,y)){cout<<"Invalid day for month\n"; continue;}
        }catch(...){cout<<"Invalid numeric values!\n"; continue;}
        return date;
    }
}

string inputStatus(){
    string status;
    while(true){
        cout<<"Status (ongoing/finished) (or 'back' to cancel): ";
        getline(cin,status);
        if(status=="back") return "";
        transform(status.begin(), status.end(), status.begin(), ::tolower);
        if(status=="ongoing" || status=="finished") return status;
        cout<<"Status must be ongoing or finished\n";
    }
}

int dateToInt(const string& date){
    int d=stoi(date.substr(0,2));
    int m=stoi(date.substr(3,2));
    int y=stoi(date.substr(6,4));
    return y*10000+m*100+d;
}

void merge(string arr[][COLS], int l, int m, int r){
    int n1=m-l+1, n2=r-m;
    string L[n1][COLS], R[n2][COLS];
    for(int i=0;i<n1;i++) for(int j=0;j<COLS;j++) L[i][j]=arr[l+i][j];
    for(int i=0;i<n2;i++) for(int j=0;j<COLS;j++) R[i][j]=arr[m+1+i][j];
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if(L[i][0]<=R[j][0]){
            for(int c=0;c<COLS;c++) arr[k][c]=L[i][c]; i++;
        } else {
            for(int c=0;c<COLS;c++) arr[k][c]=R[j][c]; j++;
        }
        k++;
    }
    while(i<n1){for(int c=0;c<COLS;c++) arr[k][c]=L[i][c]; i++; k++;}
    while(j<n2){for(int c=0;c<COLS;c++) arr[k][c]=R[j][c]; j++; k++;}
}
void mergeSort(string arr[][COLS], int l, int r){ if(l<r){int m=l+(r-l)/2; mergeSort(arr,l,m); mergeSort(arr,m+1,r); merge(arr,l,m,r);} }

void addProject() {
    cout << "\nADD NEW PROJECT\n";
    string projectName = inputProjectName();
    if (projectName == "") return;

    vector<int> duplicateIndexes;
    for (int i = 0; i < projectCount; i++) {
        if (table[i][0] == projectName)
            duplicateIndexes.push_back(i);
    }

    string contractorName;
    double budget;
    string dateTransfer;
    string status;
    double remainingBudget = 0;
    string dateFinished = "project not yet finished";

    if (!duplicateIndexes.empty()) {

        bool hasFinished = false;
        for (int idx : duplicateIndexes) {
            if (table[idx][6] == "finished") {
                hasFinished = true;
                break;
            }
        }

        if (hasFinished) {
            if (getConfirmation("This project is already marked as FINISHED. Do you want to add this as another project?") == "n") {
                cout << "Add project cancelled.\n";
                return;
            }
        } else {
            cout << "Project with same name already exists.\n";
        }

        cout << "Is it the same contractor as before? (y/n): ";
        string ans; getline(cin, ans);
        if (!ans.empty() && (ans[0] == 'y' || ans[0] == 'Y')) {
            contractorName = "";
        } else {
            contractorName = inputContractorName();
            if (contractorName == "") return;
        }

        budget = inputBudget("Budget (PHP):");
        if (budget == -1) return;

        dateTransfer = inputDate("Date of Money Transfer:");
        if (dateTransfer == "") return;

        cout << "What is the current status of the project?\n";
        status = inputStatus();
        if (status == "") return;

        if (status == "finished") {
            while (true) {
                remainingBudget = inputBudget("Remaining Budget (PHP):");
                if (remainingBudget == -1) return;
                if (remainingBudget >= budget)
                    cout << "Remaining budget must be LESS than project budget (" << budget << ")!\n";
                else break;
            }

            while (true) {
                dateFinished = inputDate("Date Finished:");
                if (dateFinished == "") return;
                if (dateToInt(dateFinished) <= dateToInt(dateTransfer))
                    cout << "Date Finished must be later than Date of Money Transfer!\n";
                else break;
            }
        }

    } else {
        contractorName = inputContractorName();
        if (contractorName == "") return;

        budget = inputBudget("Budget (PHP):");
        if (budget == -1) return;
        if (budget <= 0) {
            cout << "Budget must be greater than 0!\n";
            return;
        }

        dateTransfer = inputDate("Date of Money Transfer:");
        if (dateTransfer == "") return;

        cout << "What is the current status of the project?\n";
        status = inputStatus();
        if (status == "") return;

        if (status == "finished") {
            while (true) {
                remainingBudget = inputBudget("Remaining Budget (PHP):");
                if (remainingBudget == -1) return;
                if (remainingBudget >= budget)
                    cout << "Remaining budget must be less than project budget (" << budget << ")!\n";
                else break;
            }

            while (true) {
                dateFinished = inputDate("Date Finished:");
                if (dateFinished == "") return;
                if (dateToInt(dateFinished) <= dateToInt(dateTransfer))
                    cout << "Date Finished must be later than Date of Money Transfer!\n";
                else break;
            }
        }
    }

    table[projectCount][0] = projectName;
    table[projectCount][1] = contractorName;
    table[projectCount][2] = to_string(budget);
    table[projectCount][3] = dateTransfer;
    table[projectCount][4] = (status == "finished" ? to_string(remainingBudget) : "0");
    table[projectCount][5] = dateFinished;
    table[projectCount][6] = status;

    projectCount++;
    cout << "Project added successfully!\n";
}

void viewProjects(bool userView=false){
    if(projectCount==0){ cout<<"No current projects.\n"; return; }
    mergeSort(table,0,projectCount-1);

    string headers[COLS] = {"Project Name","Contractor Name","Budget","Date Transfer","Status","Date Finished","Remaining Budget"};

    int colWidth[COLS];
    for(int i=0;i<COLS;i++) colWidth[i]=headers[i].length();

    for(int i=0;i<projectCount;i++){
        colWidth[0]=max(colWidth[0], (int)table[i][0].length());
        colWidth[1]=max(colWidth[1], (int)table[i][1].length());
        stringstream ss; ss<<"P"<<fixed<<setprecision(2)<<(table[i][2].empty()?0:stod(table[i][2]));
        colWidth[2]=max(colWidth[2], (int)ss.str().length());
        colWidth[3]=max(colWidth[3], (int)table[i][3].length());
        colWidth[4]=max(colWidth[4], (int)table[i][6].length());
        colWidth[5]=max(colWidth[5], (int)table[i][5].length());
        if(table[i][6]=="finished"){
            stringstream srem; srem<<"P"<<fixed<<setprecision(2)<<(table[i][4].empty()?0:stod(table[i][4]));
            colWidth[6]=max(colWidth[6], (int)srem.str().length());
        } else {
            colWidth[6]=max(colWidth[6], (int)string("project not yet finished").length());
        }
    }

    for(int i=0;i<COLS;i++) colWidth[i]+=4;
    int totalWidth=6; for(int i=0;i<COLS;i++) totalWidth+=colWidth[i];

    cout<<string(totalWidth,'=')<<endl;
    cout<<left<<setw(6)<<"No.";
    for(int i=0;i<COLS;i++) cout<<left<<setw(colWidth[i])<<headers[i];
    cout<<endl<<string(totalWidth,'=')<<endl;

    int displayNo=1;
    for(int i=0;i<projectCount;i++){
        cout<<left<<setw(6)<<displayNo;

        if(i==0 || table[i][0]!=table[i-1][0] || table[i][1]!=table[i-1][1]){
            cout<<left<<setw(colWidth[0])<<table[i][0];
            cout<<left<<setw(colWidth[1])<<table[i][1];
        } else {
            cout<<left<<setw(colWidth[0])<<""; cout<<left<<setw(colWidth[1])<<"";
        }

        stringstream ss; ss<<"P"<<fixed<<setprecision(2)<<(table[i][2].empty()?0:stod(table[i][2]));
        cout<<left<<setw(colWidth[2])<<ss.str();

        cout<<left<<setw(colWidth[3])<<table[i][3];

        cout<<left<<setw(colWidth[4])<<table[i][6];

        if(table[i][6]=="finished"){
            cout<<left<<setw(colWidth[5])<<table[i][5];
        } else {
            cout<<left<<setw(colWidth[5])<<"project not yet finished";
        }

        if(table[i][6]=="finished"){
            stringstream srem; srem<<"P"<<fixed<<setprecision(2)<<(table[i][4].empty()?0:stod(table[i][4]));
            cout<<left<<setw(colWidth[6])<<srem.str();
        } else {
            cout<<left<<setw(colWidth[6])<<"project not yet finished";
        }

        cout<<endl;
        displayNo++;
    }
    cout<<string(totalWidth,'=')<<endl;
}

void editProject() {
    if(projectCount == 0){
        cout << "No current project to edit.\n";
        return;
    }

    viewProjects();

    int line = -1;
    while(true){
        cout << "What line? (or 0 to go back): ";
        string s; getline(cin, s);
        if(s=="0") { cout << "Edit cancelled (back).\n"; return; }
        if(s.empty() || !all_of(s.begin(), s.end(), ::isdigit)) {
            cout << "Invalid input. Enter a number.\n";
            continue;
        }
        line = stoi(s);
        if(line < 1 || line > projectCount) {
            cout << "Number out of range. Try again.\n";
            continue;
        }
        break;
    }
    int idx = line - 1;

    if(getConfirmation("Are you sure you want to edit line " + to_string(line) + "?") == "n") {
        cout << "Edit cancelled.\n";
        return;
    }

    int choice = -1;
    while(true){
        cout << "[1] Edit Specific Part\n[2] Edit All\n[0] Back\nChoice: ";
        string c; getline(cin, c);
        if(c=="0"){ cout << "Edit cancelled.\n"; return; }
        if(c.length()==1 && isdigit(c[0])){
            choice = c[0]-'0';
            if(choice==1 || choice==2) break;
        }
        cout << "Invalid choice. Enter 0, 1 or 2.\n";
    }

    if(choice==1){
        cout << "Editing specific part. Leave blank to keep current, or type 'back' to return to main menu.\n";
        string input;

        while(true){
            cout << "Project Name (" << table[idx][0] << "): ";
            getline(cin,input);
            if(input=="back") return;
            if(input.empty()) break;
            if(all_of(input.begin(), input.end(), [](char c){ return isalnum(c)||c==' '; })){
                table[idx][0] = input; break;
            }
            cout << "Letters and numbers only!\n";
        }

        while(true){
            cout << "Contractor Name (" << table[idx][1] << "): ";
            getline(cin,input);
            if(input=="back") return;
            if(input.empty()) break;
            if(all_of(input.begin(), input.end(), [](char c){ return isalpha(c)||c==' '||c=='.'||c==','; })){
                table[idx][1] = input; break;
            }
            cout << "Letters, spaces, dots, commas only!\n";
        }

        while(true){
            cout << "Budget (" << fixed << setprecision(2) << stod(table[idx][2]) << "): ";
            getline(cin,input);
            if(input=="back") return;
            if(input.empty()) break;
            if(isValidBudget(input)){
                table[idx][2] = to_string(stod(input)); break;
            }
            cout << "Invalid number!\n";
        }

        while(true){
            cout << "Date Transfer (" << table[idx][3] << "): ";
            getline(cin,input);
            if(input=="back") return;
            if(input.empty()) break;
            string temp = inputDate("Date Transfer:");
            if(!temp.empty()){
                table[idx][3] = temp; break;
            }
        }

        while(true){
            cout << "Status (" << table[idx][6] << "): ";
            getline(cin,input);
            if(input=="back") return;
            if(input.empty()) break;
            transform(input.begin(), input.end(), input.begin(), ::tolower);
            if(input=="ongoing" || input=="finished"){
                table[idx][6] = input;
                if(input == "ongoing"){
                    table[idx][5] = "project not yet finished";
                    table[idx][4] = "0";
                }
                break;
            }
            cout << "Status must be ongoing or finished\n";
        }

        if(table[idx][6] == "finished"){
            while(true){
                cout << "Date Finished (" << table[idx][5] << "): ";
                getline(cin,input);
                if(input=="back") return;
                if(input.empty()) break;
                string temp = inputDate("Date Finished:");
                if(!temp.empty() && dateToInt(temp) > dateToInt(table[idx][3])){
                    table[idx][5] = temp; break;
                }
                cout << "Date Finished must be later than Date Transfer!\n";
            }

            while(true){
                cout << "Remaining Budget (" << fixed << setprecision(2) << stod(table[idx][4]) << "): ";
                getline(cin,input);
                if(input=="back") return;
                if(input.empty()) break;
                if(isValidBudget(input) && stod(input) < stod(table[idx][2])){
                    table[idx][4] = to_string(stod(input)); break;
                }
                cout << "Remaining Budget must be less than project budget!\n";
            }
        }

    } else {

        cout << "Editing ALL fields. Type 'back' to cancel at any step.\n";

        string pn = inputProjectName(); if(pn=="") return;
        string cn = inputContractorName(); if(cn=="") return;
        double b = inputBudget("Budget (PHP):"); if(b==-1) return;
        string dt = inputDate("Date of Money Transfer:"); if(dt=="") return;
        string st = inputStatus(); if(st=="") return;

        double rem = 0;
        string df = "project not yet finished";

        if(st=="finished"){
            while(true){
                rem = inputBudget("Remaining Budget (PHP):"); if(rem==-1) return;
                if(rem < b) break;
                cout << "Remaining Budget must be less than project budget!\n";
            }
            while(true){
                df = inputDate("Date Finished:"); if(df=="") return;
                if(dateToInt(df) > dateToInt(dt)) break;
                cout << "Date Finished must be later than Date Transfer!\n";
            }
        }

        table[idx][0] = pn;
        table[idx][1] = cn;
        table[idx][2] = to_string(b);
        table[idx][3] = dt;
        table[idx][6] = st;
        table[idx][4] = to_string(rem);
        table[idx][5] = df;
    }

    cout << "Project updated successfully!\n";
}

void deleteProject() {
    if(projectCount==0){
        cout<<"No current project to delete.\n";
        return;
    }
    viewProjects();

    int choice = -1;
    while (true) {
        cout<<"[1] Delete Specific Project\n[2] Delete All\n[0] Back\nChoice: ";
        string c;
        getline(cin, c);
        if (c == "0") { cout << "Delete cancelled (back).\n"; return; }
        if (c.length()==1 && isdigit(c[0])) {
            choice = c[0]-'0';
            if (choice==1 || choice==2) break;
        }
        cout << "Invalid choice. Enter 0, 1 or 2.\n";
    }

    if(choice==1){
        int line=-1;
        while (true) {
            cout << "What line? (or 0 to cancel): ";
            string s; getline(cin, s);
            if (s=="0") { cout<<"Delete cancelled.\n"; return; }
            if (s.empty() || !all_of(s.begin(), s.end(), ::isdigit)) { cout<<"Invalid input. Enter a number.\n"; continue; }
            line = stoi(s);
            if (line < 1 || line > projectCount) { cout << "Number out of range. Try again.\n"; continue; }
            break;
        }

        if(getConfirmation("Are you sure you want to delete line " + to_string(line) + "?") == "y") {
            int idx = line-1;
            for(int i=idx;i<projectCount-1;i++){
                for(int j=0;j<COLS;j++){
                    table[i][j] = table[i+1][j];
                }
            }
            projectCount--;
            cout << "Project deleted successfully.\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    } else if(choice==2){
        if(getConfirmation("Are you sure you want to delete ALL projects?") == "y") {
            projectCount = 0;
            cout << "All projects deleted.\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }
}

void searchProject() {
    if(projectCount==0){
        cout<<"No projects to search.\n";
        return;
    }
    mergeSort(table,0,projectCount-1);

    while (true) {
        cout<<"SEARCH BY:\n[1] Project Name\n[2] Contractor Name\n[3] Date Transfer\n[4] Status\n[5] Date Finished\n[0] Back\n";
        int choice = inputMenuChoice(5);


        if(choice == 0){
            cout << "Search cancelled (back).\n";
            return;
        }

        string keyword;
        cout<<"Enter search keyword (or 0 to cancel): ";
        getline(cin, keyword);
        if (keyword == "0") {
            cout << "Search cancelled (back).\n";
            return;
        }

        vector<int> matches;
        for(int i=0;i<projectCount;i++){
            string target="";
            switch(choice){
                case 1: target=table[i][0]; break;
                case 2: target=table[i][1]; break;
                case 3: target=table[i][3]; break;
                case 4: target=table[i][6]; break;
                case 5: target=table[i][5]; break;
            }
            if(target.find(keyword)!=string::npos){
                matches.push_back(i);
            }
        }

        if(matches.empty()){
            cout<<"No matching project found.\n";
        } else {

            string headers[COLS] = {"Project Name","Contractor Name","Budget","Date Transfer","Status","Date Finished","Remaining Budget"};

            int colWidth[COLS];
            for(int i=0;i<COLS;i++) colWidth[i]=headers[i].length();
            for(int idx : matches){
                colWidth[0]=max(colWidth[0], (int)table[idx][0].length());
                colWidth[1]=max(colWidth[1], (int)table[idx][1].length());
                stringstream ss; ss<<"P"<<fixed<<setprecision(2)<<(table[idx][2].empty()?0:stod(table[idx][2]));
                colWidth[2]=max(colWidth[2], (int)ss.str().length());
                colWidth[3]=max(colWidth[3], (int)table[idx][3].length());
                colWidth[4]=max(colWidth[4], (int)table[idx][6].length());
                colWidth[5]=max(colWidth[5], (int)table[idx][5].length());
                if(table[idx][6]=="finished"){
                    stringstream srem; srem<<"P"<<fixed<<setprecision(2)<<(table[idx][4].empty()?0:stod(table[idx][4]));
                    colWidth[6]=max(colWidth[6], (int)srem.str().length());
                } else {
                    colWidth[6]=max(colWidth[6], (int)string("project not yet finished").length());
                }
            }

            for(int i=0;i<COLS;i++) colWidth[i]+=4;
            int totalWidth=6; for(int i=0;i<COLS;i++) totalWidth+=colWidth[i];

            cout<<string(totalWidth,'=')<<endl;
            cout<<left<<setw(6)<<"No.";
            for(int i=0;i<COLS;i++) cout<<left<<setw(colWidth[i])<<headers[i];
            cout<<endl<<string(totalWidth,'=')<<endl;

            int displayNo=1;
            for(int idx : matches){
                cout<<left<<setw(6)<<displayNo;

                if(displayNo==1 || table[idx][0]!=table[matches[displayNo-2]][0] || table[idx][1]!=table[matches[displayNo-2]][1]){
                    cout<<left<<setw(colWidth[0])<<table[idx][0];
                    cout<<left<<setw(colWidth[1])<<table[idx][1];
                } else {
                    cout<<left<<setw(colWidth[0])<<""; cout<<left<<setw(colWidth[1])<<"";
                }

                stringstream ss; ss<<"P"<<fixed<<setprecision(2)<<(table[idx][2].empty()?0:stod(table[idx][2]));
                cout<<left<<setw(colWidth[2])<<ss.str();

                cout<<left<<setw(colWidth[3])<<table[idx][3];

                cout<<left<<setw(colWidth[4])<<table[idx][6];

                if(table[idx][6]=="finished"){
                    cout<<left<<setw(colWidth[5])<<table[idx][5];
                } else {
                    cout<<left<<setw(colWidth[5])<<"project not yet finished";
                }

                if(table[idx][6]=="finished"){
                    stringstream srem; srem<<"P"<<fixed<<setprecision(2)<<(table[idx][4].empty()?0:stod(table[idx][4]));
                    cout<<left<<setw(colWidth[6])<<srem.str();
                } else {
                    cout<<left<<setw(colWidth[6])<<"project not yet finished";
                }

                cout<<endl;
                displayNo++;
            }
            cout<<string(totalWidth,'=')<<endl;
        }

           if(getConfirmation("Do you want to search again?") == "n"){
        break;
        }
    }
}

void adminLogin() {
    string input;
    char ch;

    while (true) {
        input.clear();
        cout << "Enter Admin Password: ";

        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!input.empty()) {
                    input.pop_back();
                    cout << "\b \b";
                }
            } else {
                input.push_back(ch);
                cout << '*';
            }
        }
        cout << endl;

        if (input == ADMIN_PASS) {
            cout << "Login successful!\n";
            break;
        } else {
            cout << "Incorrect password! Try again.\n\n";
        }
    }
}

void adminInterface() {
    int choice;
    do {
        cout << "\nBUDGET TRANSPARENCY SYSTEM\n";
        cout << "[1] Add Project\n";
        cout << "[2] View Projects\n";
        cout << "[3] Edit Project\n";
        cout << "[4] Delete Project\n";
        cout << "[5] Search Project\n";
        cout << "[0] Logout\n";

        choice = inputMenuChoice(5);

        switch(choice){
            case 1: addProject(); break;
            case 2: viewProjects(); break;
            case 3: editProject(); break;
            case 4: deleteProject(); break;
            case 5: searchProject(); break;
            case 0: cout << "Logging out...\n"; break;
        }

    } while(choice != 0);
}

void userInterface() {
    cout << "\nUSER VIEW MODE\n";
    viewProjects(true);
}

int main(){
    int mode;
    while(true){
        cout<<"\nWELCOME TO BUDGET TRANSPARENCY SYSTEM\n";
        cout<<"[1] Admin Login\n";
        cout<<"[2] User View\n";
        cout<<"[0] Exit\n";

        mode = inputMenuChoice(2);

        if(mode == 1){
            adminLogin();
            adminInterface();
        }
        else if(mode == 2){
            userInterface();
        }
        else if(mode == 0){
            cout<<"Exiting program...\n";
            break;
        }
    }

    return 0;
}
