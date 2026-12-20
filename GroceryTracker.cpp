#include "GroceryTracker.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

std::string GroceryTracker::NormalizeText(const std::string& rawText){
    // Find first and last non white space characters
    const auto start = std::find_if_not(rawText.begin(), rawText.end(), [](unsigned char ch){
        return std::isspace(ch) != 0;
    });

    const auto end = std::find_if_not(rawText.rbegin(), rawText.rend(), [](unsigned char ch){
        return std::isspace(ch) != 0;
    }).base();

    if(start >= end){
        return "";
    }

    std::string cleaned(start, end);
    std::transform(cleaned.begin(), cleaned.end(), cleaned.begin(), [](unsigned char ch){
        return static_cast<char>(std::tolower(ch));
    });
    return cleaned;
}

std::string GroceryTracker::FormatDisplayName(const std::string& normalizedName){
    if(normalizedName.empty()){
        return "";
    }

    std::string formatted = normalizedName;
    formatted[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(formatted[0])));
    return formatted;
}

bool GroceryTracker::LoadInputFile(const std::string& inputFileName){
    std::ifstream inputFile(inputFileName);

    if(!inputFile.is_open()){
        std::cerr << "Error: Could not open input file *" << inputFileName << "* \n";
        return false;
    }

    itemFrequencies_.clear();
    std::string token;

    // read white space separated item entries
    while(inputFile >> token){
        const std::string normalizedItem = NormalizeText(token);

        if(!normalizedItem.empty()){
            ++itemFrequencies_[normalizedItem];
        }
    }

    if(inputFile.bad()){
        std::cerr << "Error: A read failure occurred  while reading *" << inputFileName << "* \n";
        return false;
    }

    return true;
}

bool GroceryTracker::WriteBackupFile(const std::string& outputFileName) const{
    ofstream backupFile(outputFileName);

    if(!backupFile.is_open()){
        cerr << "Error: couldnt create the backup file *" << outputFileName << "* \n";
        return false;
    }

    // Writing output in backup file
    for(const auto& entry : itemFrequencies_){
        backupFile << FormatDisplayName(entry.first) << " " << entry.second << '\n';
    }

    if(!backupFile.good()){
        cerr << "Error: Failed while writing data to *" << outputFileName << "* \n";
        return false;
    }

    return true;
}

int GroceryTracker::GetItemFrequency(const std::string& itemQuery) const{
    const string normalizedQuery = NormalizeText(itemQuery);

    if(normalizedQuery.empty()){
        return 0;
    }

    const auto iter = itemFrequencies_.find(normalizedQuery);

    if(iter == itemFrequencies_.end()){
        return 0;
    }

    return iter->second;
}

void GroceryTracker::PrintAllFrequencies() const{
    if(itemFrequencies_.empty()){
        cout << "No item records available to display. \n";
        return;
    }

    cout << "\n--- Item Purchase Frequencies ---\n";
    for(const auto& entry : itemFrequencies_){
        cout << FormatDisplayName(entry.first) << " " << entry.second << "\n";
    }
}

void GroceryTracker::PrintHistogram(char symbol='*') const{
    if(itemFrequencies_.empty()){
        cout << "No item records available to display. \n";
        return;
    }

    // Determine longest label width so coloumns align cleanly
    size_t maxLabelWidth = 0;

    for(const auto& entry : itemFrequencies_){
        maxLabelWidth = std::max(maxLabelWidth, FormatDisplayName(entry.first).size());
    }

    cout << "\n--- Item Purchase Histogram ---\n";
    for(const auto& entry : itemFrequencies_){
        const string label = FormatDisplayName(entry.first);
        cout << std::left << std::setw(static_cast<int>(maxLabelWidth) + 2) << label << string(static_cast<size_t>(entry.second), symbol) << "\n";
    }
}

bool GroceryTracker::IsEmpty() const{
    return itemFrequencies_.empty();
}