/*PERSONAL_EXPENSE_TRACKER 
This program can be useful to trace our expenses we are spending on different categories.

Uggina Navya Sri*/


#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;

//Creating a structure to storre expense details of name Expense

struct Expense{
    string category;
    double amount;
    string note;
};

//Function to add Expenses at any time

void addExpense(vector<Expense> &expenses){   //We can create own data type as Expense by using struct or class
    Expense e;
    cout<<"Enter category(Food/Travel/Bills/etc.):"<<endl;
    cin>>e.category;
    cout<<"Enter Amount:"<<endl;
    cin>>e.amount;
    cout<<"Enter Note:"<<endl;
    getline(cin,e.note);  // can write as getline(cin,e.note)-reads the entire line including spaces at once
    expenses.push_back(e);
    cout<<"Expense added successfully"<<endl;
}

//funtion to save expenses to the filename
void saveExpenses(const vector<Expense>&expenses,const string &filename){ //constant means function do not modify and file name is also input
    ofstream file(filename,ios::out);  //for writing into files and opens the file with given name in write mode
    for(auto &e:expenses){
        file<<e.category<<","<<e.amount<<" "<<e.note<<"\n";
    }
    file.close();
}

//Function to load Expenses from the filename
void loadExpenses(vector<Expense> &expenses,const string &filename){
    ifstream file(filename); //opens the file in a reading mode
    if(!file.is_open()) return; //if file coudn't open , just return
    Expense e; //temporary variable to store current expense
    string line;  //To hold each line from file
    while(getline(file, line)){  //reads the file line by line
        size_t pos1=line.find(",");   //finds first comma
        size_t pos2=line.find(",",pos1+1);  //finds second comma
        e.category=line.substr(0,pos1);
        e.amount=stod(line.substr(pos1+1,pos2-pos1-1));
        e.note=line.substr(pos2+1);
        expenses.push_back(e);  //pushes the expense into the vector
    }
    file.close();  //closes the opened file
}

//Function to view all expenses till now
void viewExpenses(const vector<Expense> &expenses){
    double total=0;
    cout<<"\n Expense List \n";
    for(auto &e:expenses){   //automatically runs for address of e in expenses vector
        cout<<"Category: "<<e.category<<endl;
        cout<<" Amount: "<<e.amount<<endl;
        cout<<" Note: "<<e.note<<endl;
        total+=e.amount;  //updating the amount for every time we spent money
   }
   cout<<"Total Spent: "<<total<<"\n";
}

//Main function
int main(){
    vector <Expense>expenses;
    string filename="expenses.txt";

    //Function call for old expenses
    loadExpenses(expenses,filename);
    int choice;
    do{
        cout<<"\nPersonal Expense Tracker \n";
        cout<<"1.Add Expense\n";
        cout<<"2.View Expenses\n";
        cout<<"3.Save & Exit\n";
        cout<<"Choose option: ";
        cin>>choice;
        switch(choice)
        {
            case 1:addExpense(expenses);break;
            case 2:viewExpenses(expenses);break;
            case 3:saveExpenses(expenses,filename);cout<<"Data Saved.Exiting...\n";break;
            default:cout<<"INVALID CHOICE.TRY AGAIN.\n";
        }
    }while(choice!=3);

    return 0;
}