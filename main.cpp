#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;
struct Marksheet {
    string name;                    // sheet name
    vector<string> columnNames;     // e.g. student_id
    vector<string> columnTypes;     // str or int
    vector<vector<string>> rows;    // one list of values per student
};

void printMarksheet(const Marksheet& sheet, const string& sheetName, ofstream& outFile) {
    // error handling: check if marksheet exists and name matches
    if (sheet.name.empty() || sheet.name != sheetName) {
        cout << "Error: Marksheet '" << sheetName << "' not found." << endl;
        if (outFile.is_open()) {
            outFile << "Error: Marksheet '" << sheetName << "' not found." << endl;
        }
        return;
    }

    // 1. screen only: column letters (-, A, B, C, ...)
    cout << "-";
    for (size_t i = 0; i < sheet.columnNames.size(); i++) {
        cout << "," << static_cast<char>('A' + i);
    }
    cout << endl;

    // 2. screen and file: column header names (Screen has "0,", file does not)
    cout <<"0";
    for (size_t i = 0; i < sheet.columnNames.size(); i++) {
        cout << "," << sheet.columnNames[i];
        if (outFile.is_open()) {
            outFile << sheet.columnNames[i];
            if (i + 1 < sheet.columnNames.size()) outFile << ",";
        }
    }
    cout << endl;
    if (outFile.is_open()) outFile << endl;

    // 3. screen and file: student rows (screen has "1,", "2,", ..., file does not)
    for (size_t r = 0; r < sheet.rows.size(); r++) {
        cout << (r + 1);
        for (size_t c = 0; c < sheet.rows[r].size(); c++) {
            cout << "," << sheet.rows[r][c];
            if (outFile.is_open()) {
                outFile << sheet.rows[r][c];
                if (c + 1 < sheet.rows[r].size()) outFile << ",";
            }
        }
        cout << endl; 
        if (outFile.is_open()) outFile << endl; 
    
    }
}

int main() {
    ifstream inFile("fileInput.ms");

    if (!inFile) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    string order ; //collect whole order
    Marksheet sheet;                // the table itself
    ofstream outFile;               // output file

    while (getline(inFile, line)) {
        line.erase(line.find_last_not_of(" \r\t") + 1);

        if (line.empty()) {
            continue;
        }

        if (order.empty()) {       // nothing collected yet = first line
            cout << "> ";
            // TODO 1: if outFile is open, write "> " to outFile
            if (outFile.is_open()) outFile << "> ";
        }
        cout << line << endl;
        // TODO 2: if outFile is open, write line to outFile
        if (outFile.is_open()) outFile << line << endl;

        order += line;            // add this line to the order


        if (order.back() == ';') {
            if (order.find("PRINT ") == 0) {
                // extract the marksheet name between "PRINT " (index 6) and the semicolon ';'
                string targetName = order.substr(6, order.size() -7); // 6 is the length of "PRINT ", -7 to exclude "PRINT " and ';'

                // trim any accidental whitespace from the extracted name
                size_t first = targetName.find_first_not_of(" \t");
                size_t last = targetName.find_last_not_of(" \t");
                if (first != string::npos) {
                    targetName = targetName.substr(first, last - first + 1);
                }

                printMarksheet(sheet, targetName, outFile);
            }

            else if (order.find("INSERT INTO ") == 0) {
                cout << "[found INSERT]" << endl;
                size_t open = order.find('[');
                size_t close = order.find(']');
                string values = order.substr(open + 1, close - open - 1);
                cout << "[values: " << values << "]" << endl;
                stringstream parts(values);
                string item;           // one value
                vector<string> row;    // all the values of one student
                while (getline(parts, item, ',')) {
                    if (item.front() == '"') {
                        item = item.substr(1, item.size() - 2);
                    }
                    row.push_back(item);
                }
                cout << "[count: " << row.size() << "]" << endl;
                size_t locPos = order.find("LOC ");
                int loc = stoi(order.substr(locPos + 4));
                cout << "[loc: " << loc << "]" << endl;

                if (loc >= 1 && loc <= sheet.rows.size() + 1) {
                    sheet.rows.insert(sheet.rows.begin() + loc - 1, row);
                    cout << "[rows: " << sheet.rows.size() << "]" << endl;
                } else {
                    cout << "Error: LOC out of range" << endl;
                }
            }

            else if (order.find("CREATE MARKSHEET ") == 0) {
                cout << "[found CREATE MARKSHEET]" << endl;
                size_t start = order.find('(');
                sheet.name = order.substr(17,  start- 17);
                cout << "[name: " << sheet.name << "]" << endl;
                size_t open = order.find('{');
                size_t close = order.find('}');
                string list = order.substr(open + 1, close - open - 1);
                cout << "[list: " << list << "]" << endl;
                stringstream columns(list);
                string column;
                while (getline(columns, column, ',')) {
                    cout << "[column: " << column << "]" << endl;
                    size_t colon = column.find(':');
                    string colName = column.substr(1, colon - 2);
                    string colType = column.substr(colon + 2, column.size() - colon - 3);
                    sheet.columnNames.push_back(colName);
                    sheet.columnTypes.push_back(colType);
                    cout << "[" << colName << " | " << colType << "]" << endl;
                }
            }

            else if (order.find("CREATE FILE ") == 0) {
                // TODO 3: get the file name using order.substr(12)
                // TODO 4: remove the semicolon using pop_back()
                // TODO 5: open outFile with that name
                // TODO 6: if it did not open, print an error; else write "> " and order to outFile
                string fileName = order.substr(12);
            fileName.pop_back();
            outFile.open(fileName);
            if (!outFile) cout << "Error: cannot create file" << endl;
            else outFile << "> " << order << endl;
            }
            else if (order.find("MARKBOOKS;") == 0) {
             // TODO 7: ...
             cout << "C:\\\\markbooks\\\\fileInput.ms" << endl;
             outFile << "C:\\\\markbooks\\\\fileInput.ms" << endl;
            }
            else if (order.find("MARKSHEETS;") == 0) {
           // TODO 8: ...
              cout << sheet.name << endl;
             outFile << sheet.name << endl;
            }
        
            order.clear();
        }
    }
    inFile.close();
    return 0;
}