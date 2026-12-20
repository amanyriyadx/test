// Amany Riyad
#include "GroceryTracker.h"
#include <iostream>
#include <limits>
#include <string>
using namespace std;

namespace{
    constexpr const char* kInputFilePath = "CS210_Project_Three_Input_File.txt";
    constexpr const char* kBackupFilePath = "frequency.dat";

    void DisplayMenu(){
        cout << "\n================= Corner Grocery Menu =================\n"
             << "1. Look up frequency of a specific item \n"
             << "2. Print frequency of all purchased items \n"
             << "3. Print histogram of all Purchased items \n"
             << "4. Exit the Program"
             << "Enter your choice(1-4): ";
    }

    int ReadValidatedMenuChoice(){
        int choice = 0;

        while(true){
            if(cin >> choice && choice >= 1 && choice <=4){
                // clear remaining characters on the iput line before other getline calls
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            }

            cout << "Invalid input. Please enter a number from 1 - 4: ";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main(){
    GroceryTracker tracker;

    // load the records and generate frequency.dat automatically 
    if(!tracker.LoadInputFile(kInputFilePath)){
        cerr << "Program stopped as input data could not br loaded!! \n";
        return 1;
    }

    if(!tracker.WriteBackupFile(kBackupFilePath)){
        cerr << "Warning: Backup File *" << kBackupFilePath << "* was not created. \n";
    }

    int choice = 0;
    do{
        DisplayMenu();
        choice = ReadValidatedMenuChoice();

        switch(choice){
            case 1: {
                string searchItem;
                cout << "Enter the item name to search for: ";
                getline(cin, searchItem);

                const int count = tracker.GetItemFrequency(searchItem);
                cout << searchItem << " frequency: " << count << "\n";
                break;
            }

            case 2: {
                tracker.PrintAllFrequencies();
                break;
            }

            case 3: {
                tracker.PrintHistogram('*');
                break;
            }

            case 4: {
                cout << "Exiting Corner Grocer item tracker, Goodbye!\n\n";
                break;
            }

            default:
            // Handled by ReadValidatedMenuChoice()
                cout << "Please select a valid option(1-4) \n";
                break;
        }
    } while(choice!=4);

    return 0;
}