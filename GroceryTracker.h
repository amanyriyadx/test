#ifndef CORNER_GROCERY_TRACKER_H
#define CORNER_GROCERY_TRACKER_H

#include <map>
#include <string>

class GroceryTracker{
private: 
    // Stores each item name and its purchase count in sorted order
    std::map<std::string, int> itemFrequencies_;
    
    // Normalized input or file tokens
    static std::string NormalizeText(const std::string& rawText);

    // Formats display labels with little casing
    static std::string FormatDisplayName(const std::string& normalizedName);

public:
    GroceryTracker() = default;

    // Loads purchase records from input file
    bool LoadInputFile(const std::string& inputFileName);

    // Wites item frequencies to the output file
    bool WriteBackupFile(const std::string& outputFileName) const;

    // Gives the frequency of a specific item
    int GetItemFrequency(const std::string& itemQuery) const;

    // Prints every item with its frequency
    void PrintAllFrequencies() const;

    // Prints every item with a * histogram
    void PrintHistogram(char symbol) const;

    // Check whether any records were loaded
    bool IsEmpty() const;
};

#endif