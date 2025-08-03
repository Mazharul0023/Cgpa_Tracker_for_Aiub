#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
using namespace std;

struct Course
{
    string code, name, type;
    float credit, mark;
    string grade;
    float gpa;
    bool isRetake = false;
    string semester;
};

map<string, vector<string>> prerequisites = {
    {"MAT1203", {"MAT1101"}},
    {"CSE1203", {"CSE1101"}},
    {"CSE2203", {"CSE1203"}},
    // Add more prerequisites here
};

map<string, Course> courseCatalog = {
    {"MAT1101", {"MAT1101", "Calculus-I", "Theory", 3}},
    {"MAT1203", {"MAT1203", "Calculus-II", "Theory", 3}},
    {"CSE1101", {"CSE1101", "Intro to Programming", "Theory", 3}},
    {"CSE1203", {"CSE1203", "Data Structures", "Theory", 3}},
    {"CSE2203", {"CSE2203", "Algorithms", "Theory", 3}},
    // Add full catalog here
};

vector<Course> courses;
float totalCredits = 0;

string calculateGrade(float mark)
{
    if (mark >= 90)
        return "A";
    if (mark >= 85)
        return "A-";
    if (mark >= 80)
        return "B+";
    if (mark >= 75)
        return "B";
    if (mark >= 70)
        return "B-";
    if (mark >= 65)
        return "C+";
    if (mark >= 60)
        return "C";
    if (mark >= 50)
        return "D";
    return "F";
}

float gradeToGPA(string grade)
{
    if (grade == "A")
        return 4.0;
    if (grade == "A-")
        return 3.7;
    if (grade == "B+")
        return 3.3;
    if (grade == "B")
        return 3.0;
    if (grade == "B-")
        return 2.7;
    if (grade == "C+")
        return 2.3;
    if (grade == "C")
        return 2.0;
    if (grade == "D")
        return 1.0;
    return 0.0;
}

void saveToFile(string filename)
{
    ofstream out(filename);
    for (auto &c : courses)
    {
        out << c.semester << "," << c.code << "," << c.name << "," << c.type << "," << c.credit << "," << c.mark << "\n";
    }
    out.close();
    cout << "✅ Data saved to " << filename << endl;
}

void loadFromFile(string filename)
{
    ifstream in(filename);
    string line;
    courses.clear();
    while (getline(in, line))
    {
        Course c;
        sscanf(line.c_str(), "%[^,],%[^,],%[^,],%[^,],%f,%f", &c.semester[0], &c.code[0], &c.name[0], &c.type[0], &c.credit, &c.mark);
        c.grade = calculateGrade(c.mark);
        c.gpa = gradeToGPA(c.grade);
        c.isRetake = (c.mark < 60);
        courses.push_back(c);
        totalCredits += c.credit;
    }
    in.close();
    cout << "📂 Data loaded from " << filename << endl;
}

float calculateSemesterGPA(string semester)
{
    float total = 0, credits = 0;
    for (auto &c : courses)
    {
        if (c.semester == semester)
        {
            total += c.credit * c.gpa;
            credits += c.credit;
        }
    }
    return credits ? total / credits : 0;
}

float calculateCGPA()
{
    float total = 0, credits = 0;
    for (auto &c : courses)
    {
        total += c.credit * c.gpa;
        credits += c.credit;
    }
    return credits ? total / credits : 0;
}

void showTranscript()
{
    map<string, float> semesterGPAs;
    cout << "\n📄 Transcript:\n";
    for (auto &c : courses)
    {
        cout << c.semester << " | " << c.code << " | " << c.name << " | " << c.credit << " | " << c.grade;
        if (c.isRetake)
            cout << " (Retake)";
        cout << endl;
    }
    for (auto &c : courses)
    {
        semesterGPAs[c.semester] = calculateSemesterGPA(c.semester);
    }
    for (map<string, float>::iterator it = semesterGPAs.begin(); it != semesterGPAs.end(); ++it)
    {
        cout << "Semester: " << it->first << " GPA: " << fixed << setprecision(2) << it->second;
        if (it->second < 2.5)
            cout << " ⚠️ Keep pushing!";
        else if (it->second > 3.75)
            cout << " 🔥 Excellent!";
        cout << endl;
    }

    {
        cout << "Semester: " << sem << " GPA: " << fixed << setprecision(2) << gpa;
        if (gpa < 2.5)
            cout << " ⚠️ Keep pushing!";
        else if (gpa > 3.75)
            cout << " 🔥 Excellent!";
        cout << endl;
    }
    cout << "Total CGPA: " << calculateCGPA() << endl;
    cout << "Total Credits: " << totalCredits << "/148\n";
    cout << "Progress: " << (totalCredits / 148 * 100) << "% complete\n";
}

void suggestNextCourses()
{
    cout << "\n📘 Suggested Next Courses:\n";
    for (map<string, Course>::iterator it = courseCatalog.begin(); it != courseCatalog.end(); ++it)
    {
        string code = it->first;
        Course course = it->second;

        {
            bool alreadyTaken = false;
            bool eligible = true;
            for (auto &c : courses)
            {
                if (c.code == code)
                {
                    alreadyTaken = true;
                    break;
                }
            }
            if (!alreadyTaken)
            {
                if (prerequisites.count(code))
                {
                    for (auto &pre : prerequisites[code])
                    {
                        bool found = false;
                        for (auto &c : courses)
                        {
                            if (c.code == pre && c.mark >= 60)
                            {
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                            eligible = false;
                    }
                }
                if (eligible)
                {
                    cout << code << " - " << course.name << " (New)\n";
                }
            }
            else
            {
                for (auto &c : courses)
                {
                    if (c.code == code && c.mark < 60)
                    {
                        cout << code << " - " << course.name << " (Retake)\n";
                    }
                }
            }
        }
    }

    int main()
    {
        string sem;
        while (true)
        {
            cout << "\nEnter semester (or END to finish): ";
            cin >> sem;
            if (sem == "END")
                break;

            float semCredits = 0;
            while (true)
            {
                Course c;
                c.semester = sem;
                cout << "\nEnter course code (or DONE to finish this semester): ";
                cin >> c.code;
                if (c.code == "DONE")
                    break;
                cout << "Name: ";
                cin.ignore();
                getline(cin, c.name);
                cout << "Type (Theory/Lab): ";
                cin >> c.type;
                cout << "Credit: ";
                cin >> c.credit;
                cout << "Mark: ";
                cin >> c.mark;
                if (totalCredits + c.credit > 148)
                {
                    cout << "❌ Cannot exceed 148 credits. Skipping this course.\n";
                    continue;
                }
                if (semCredits + c.credit > 22)
                {
                    cout << "⚠️ Cannot exceed 22 credits in one semester.\n";
                    continue;
                }
                if (prerequisites.count(c.code))
                {
                    for (auto &pre : prerequisites[c.code])
                    {
                        bool found = false;
                        for (auto &cc : courses)
                        {
                            if (cc.code == pre && cc.mark >= 60)
                            {
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                        {
                            cout << "⚠️ Missing prerequisite: " << pre << ". Skipping.\n";
                            goto next;
                        }
                    }
                }
                c.grade = calculateGrade(c.mark);
                c.gpa = gradeToGPA(c.grade);
                c.isRetake = (c.mark < 60);
                courses.push_back(c);
                totalCredits += c.credit;
                semCredits += c.credit;
            next:
                continue;
            }
            showTranscript();
            suggestNextCourses();
        }
        string opt;
        cout << "\nWould you like to save your data? (yes/no): ";
        cin >> opt;
        if (opt == "yes")
        {
            cout << "Enter filename: ";
            string fname;
            cin >> fname;
            saveToFile(fname);
        }
        return 0;
    }
