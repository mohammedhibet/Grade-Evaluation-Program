/*
=========================================================
        STUDENT GRADE EVALUATION SYSTEM
=========================================================

 Section 53 - Group 3 Assignment Project

 Group Members:
 --------------------------------------------------------
 | No | Name                  | ID Number              |
 --------------------------------------------------------
 | 1  | Mohammed Hibet        | UGR/40207/18           |
 | 2  | Naol Biyena           | UGR/40327/18           |
 | 3  | Ebsa Daniel           | UGR/39281/18           |
 | 4  | Sisay Bejiga          | UGR/40575/18           |
 | 5  | Salahadin Shemsu      | UGR/40489/18           |
 | 6  | Tibebu Ermiyas        | UGR/40654/18           |
 | 7  | Yahye Ibrahim         | UGR/41416/18           |
 | 8  | Yeabsira Temtime      | UGR/40731/18           |
 | 9  | Mersimoy Bedaso       | UGR/40084/18           |
 | 10 | Yonatan Abushet       | UGR/40816/18           |
 --------------------------------------------------------

 Project Title:
 Mini Student Grade Evaluation System with File Output

 Description:
 This program accepts student information and marks,
 calculates average results, assigns grades, displays
 the output on screen, and saves the results into a
 CSV file.

=========================================================
*/

#include <iostream>   // For input and output
#include <fstream>    // For file handling
#include <vector>     // For using vector container
#include <iomanip>    // For output formatting
#include <string>     // For string data type

using namespace std;

//---------------------------------------------------------
// Student Class
// Stores student information and handles operations
//---------------------------------------------------------
class Student {
private:
    string name;      // Student name
    string id;        // Student ID
    double marks[3];  // Array to store 3 subject marks

public:

    // Constructor to initialize student data
    Student(string n, string i, double m1, double m2, double m3)
        : name(n), id(i) {

        marks[0] = m1;
        marks[1] = m2;
        marks[2] = m3;
    }

    //-----------------------------------------------------
    // Function to calculate average mark
    //-----------------------------------------------------
    double computeAverage() const {
        return (marks[0] + marks[1] + marks[2]) / 3.0;
    }

    //-----------------------------------------------------
    // Function to assign grade based on average
    //-----------------------------------------------------
    char assignGrade() const {

        double avg = computeAverage();

        if (avg >= 90.0) return 'A';
        if (avg >= 80.0) return 'B';
        if (avg >= 70.0) return 'C';
        if (avg >= 60.0) return 'D';

        return 'F';
    }

    //-----------------------------------------------------
    // Function to display student information
    //-----------------------------------------------------
    void display() const {

        cout << fixed << setprecision(2);

        cout << "Name    : " << name << "\n"
             << "ID      : " << id << "\n"
             << "Marks   : "
             << marks[0] << ", "
             << marks[1] << ", "
             << marks[2] << "\n"
             << "Average : " << computeAverage() << "\n"
             << "Grade   : " << assignGrade() << "\n"
             << "--------------------------------\n";
    }

    //-----------------------------------------------------
    // Function to write student data into CSV file
    //-----------------------------------------------------
    void writeToFile(ofstream &outFile) const {

        outFile << fixed << setprecision(2);

        outFile << name << ","
                << id << ","
                << marks[0] << ","
                << marks[1] << ","
                << marks[2] << ","
                << computeAverage() << ","
                << assignGrade() << "\n";
    }
};

//---------------------------------------------------------
// Function to validate marks input
// Ensures values are between 0 and 100
//---------------------------------------------------------
double getValidMark(const string& subject) {

    double mark;

    while (true) {

        cout << "Enter mark for " << subject << " (0-100): ";

        // Check valid numeric input
        if (cin >> mark && mark >= 0.0 && mark <= 100.0) {
            return mark;
        }

        // Error message for invalid input
        cout << "Invalid input. Please enter a number between 0 and 100.\n";

        // Clear error state
        cin.clear();

        // Ignore invalid characters
        cin.ignore(256, '\n');
    }
}

//---------------------------------------------------------
// Function to validate string input
// Prevents empty input
//---------------------------------------------------------
string getValidString(const string& prompt) {

    string input;

    while (true) {

        cout << prompt;

        getline(cin, input);

        // Return if input is not empty
        if (!input.empty())
            return input;
    }
}

//---------------------------------------------------------
// Main Function
//---------------------------------------------------------
int main() {

    // Number of students to register
    const int NUM_STUDENTS = 3;

    // Vector to store student objects
    vector<Student> students;

    // Reserve memory for efficiency
    students.reserve(NUM_STUDENTS);

    cout << "=== Student Grade Evaluation ===\n\n";

    //-----------------------------------------------------
    // Input student information
    //-----------------------------------------------------
    for (int i = 1; i <= NUM_STUDENTS; ++i) {

        cout << "--- Student " << i << " ---\n";

        // Input student name and ID
        string name = getValidString("Enter name: ");
        string id   = getValidString("Enter ID  : ");

        // Input marks
        double m1 = getValidMark("Math");
        double m2 = getValidMark("Science");
        double m3 = getValidMark("English");

        cout << "\n";

        // Add student object to vector
        students.emplace_back(name, id, m1, m2, m3);
    }

    //-----------------------------------------------------
    // Display all student information
    //-----------------------------------------------------
    for (const auto& s : students) {
        s.display();
    }

    //-----------------------------------------------------
    // Save results to CSV file
    //-----------------------------------------------------
    ofstream outFile("student_grades.csv");

    if (outFile.is_open()) {

        // CSV file header
        outFile << "Name,ID,Subject1,Subject2,Subject3,Average,Grade\n";

        // Write each student's data
        for (const auto& s : students) {
            s.writeToFile(outFile);
        }

        outFile.close();

        cout << "\nResults successfully saved to 'student_grades.csv'\n";
    }
    else {

        cerr << "Error: Could not open file for writing.\n";
    }

    return 0;
}
