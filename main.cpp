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

int main() {
    ifstream inFile("fileInput.ms");

    if (!inFile) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    string order ; //collect whole order
    Marksheet sheet;                // the table itself

    while (getline(inFile, line)) {
        line.erase(line.find_last_not_of(" \r\t") + 1);

        if (line.empty()) {
            continue;
        }

        if (order.empty()) {       // nothing collected yet = first line
            cout << "> ";
        }
        cout << line << endl;

        order += line;            // add this line to the order


        if (order.back() == ';') {
            if (order.find("PRINT ") == 0) {
                cout << "[found PRINT]" << endl;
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
                cout << "[found CREATE FILE]" << endl;
            }

            else if (order.find("MARKBOOKS;") == 0) {
                cout << "[found MARKBOOKS]" << endl;
            }

            else if (order.find("MARKSHEETS;") == 0) {
                cout << "[found MARKSHEETS]" << endl;
            }

            order.clear();
        }
    }
    inFile.close();
    return 0;
}