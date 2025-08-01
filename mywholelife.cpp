#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

// Convert marks to grade point
double marksToGradePoint(int marks) {
    if (marks >= 90) return 4.00;
    else if (marks >= 85) return 3.75;
    else if (marks >= 80) return 3.50;
    else if (marks >= 75) return 3.25;
    else if (marks >= 70) return 3.00;
    else if (marks >= 65) return 2.75;
    else if (marks >= 60) return 2.50;
    else if (marks >= 50) return 2.25;
    else return 0.00;
}

// Convert marks to grade letter
string marksToGradeLetter(int marks) {
    if (marks >= 90) return "A+";
    else if (marks >= 85) return "A";
    else if (marks >= 80) return "B+";
    else if (marks >= 75) return "B";
    else if (marks >= 70) return "C+";
    else if (marks >= 65) return "C";
    else if (marks >= 60) return "D+";
    else if (marks >= 50) return "D";
    else return "F";
}

struct Course {
    string name;
    string type;
    int credit;
    int marks;
    string gradeLetter;
    double gradePoint;
    bool counted;
};

int main() {
    double prevCGPA;
    int prevCredits;

    cout << "Enter your previous CGPA: ";
    cin >> prevCGPA;
    cout << "Enter your total completed credits before this semester: ";
    cin >> prevCredits;

    int totalCourses;
    cout << "\nHow many courses are you taking this semester? ";
    cin >> totalCourses;

    vector<Course> courses;
    int semCredits = 0;
    double semWeightedGP = 0.0;

    for (int i = 0; i < totalCourses; i++) {
        Course c;
        cout << "\nCourse #" << i + 1 << ":\n";
        cin.ignore();
        cout << "Enter course name: "; getline(cin, c.name);
        cout << "Course type (main/lab/combined): "; getline(cin, c.type);
        cout << "Enter course credit: "; cin >> c.credit;
        cout << "Enter marks (0-100): "; cin >> c.marks;

        if (c.marks == -1) {
            c.gradeLetter = "I";
            c.gradePoint = 0.0;
            c.counted = false;
        } else if (c.marks == -2) {
            c.gradeLetter = "W";
            c.gradePoint = 0.0;
            c.counted = false;
        } else {
            c.gradeLetter = marksToGradeLetter(c.marks);
            c.gradePoint = marksToGradePoint(c.marks);
            c.counted = true;
            semCredits += c.credit;
            semWeightedGP += c.gradePoint * c.credit;
        }
        courses.push_back(c);
    }

    double semGPA = semWeightedGP / semCredits;
    int totalCredits = prevCredits + semCredits;
    double updatedCGPA = ((prevCGPA * prevCredits) + (semGPA * semCredits)) / totalCredits;

    cout << "\n\n------ Semester Summary ------\n";
    cout << left << setw(25) << "Course Name" << setw(12) << "Type" << setw(8) << "Credit"
         << setw(10) << "Marks" << setw(12) << "Grade" << "Point\n";
    cout << "-------------------------------------------------------------\n";

    for (const auto &c : courses) {
        cout << left << setw(25) << c.name << setw(12) << c.type
             << setw(8) << c.credit << setw(10) << c.marks
             << setw(12) << c.gradeLetter << fixed << setprecision(2) << c.gradePoint << "\n";
    }

    cout << "\nSemester Credits: " << semCredits;
    cout << "\nSemester GPA: " << fixed << setprecision(2) << semGPA;
    cout << "\nTotal Credits (incl. this semester): " << totalCredits;
    cout << "\nUpdated CGPA: " << fixed << setprecision(2) << updatedCGPA << endl;

    // Save summary
    ofstream file("semester_summary.txt");
    file << "Course Name,Type,Credit,Marks,Grade,Point\n";
    for (const auto &c : courses) {
        file << c.name << "," << c.type << "," << c.credit << ","
             << c.marks << "," << c.gradeLetter << "," << fixed << setprecision(2) << c.gradePoint << "\n";
    }
    file << "Semester GPA," << semGPA << "\n";
    file << "Updated CGPA," << updatedCGPA << "\n";
    file.close();

    // Recommendation
    cout << "\nBased on your total completed credits (" << totalCredits << "), you may consider these courses:\n";
    vector<string> nextCourses;
    if (totalCredits >= 140) {
        nextCourses = {
            "CSC 4197: Research Methodology",
            "CSC 4299: Internship / Seminar (Capstone)"
        };
    } else {
        nextCourses = {
            "CSC 3112: Software Engineering",
            "CSC 3217: Artificial Intelligence",
            "CSC 4181: Advanced DBMS",
            "CSC 4232: Machine Learning",
            "CSC 4180: Intro to Data Science"
        };
    }
    for (const string &course : nextCourses) {
        cout << " - " << course << endl;
    }

    return 0;
}
