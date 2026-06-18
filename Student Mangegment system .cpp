#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Course {
private:
    string courseName, courseCode;
    int courseCredits;
    string studentIds[50];
    double studentGrades[50];
    int numberOfStudents;

public:
    void setCourseInfo() {
        cin.ignore();
        cout << "\nEnter Course Name: ";
        getline(cin, courseName);

        cout << "Enter Course Code (no spaces): ";
        cin >> courseCode;

        cout << "Enter Course Credit Hours: ";
        cin >> courseCredits;
    }

    void addStudentsInfo() {
        cout << "Enter number of students (max 50): ";
        cin >> numberOfStudents;

        if (numberOfStudents > 50) {
            cout << "Only 50 students allowed.\n";
            numberOfStudents = 50;
        }

        for (int i = 0; i < numberOfStudents; i++) {
            cout << "Enter ID and Grade for student " << i + 1 << ": ";
            cin >> studentIds[i] >> studentGrades[i];
        }
    }

    void saveCourseToFile() {
        ofstream outFile("courses.txt", ios::app);
        outFile << courseName << " " << courseCode << " " << courseCredits << " " << numberOfStudents << "\n";
        for (int i = 0; i < numberOfStudents; i++) {
            outFile << studentIds[i] << " " << studentGrades[i] << "\n";
        }
        outFile << "END\n";
        outFile.close();
        cout << "Course saved to file.\n";
    }

    string getCode() {
        return courseCode;
    }

    void displayInfo() {
        cout << courseName << " (" << courseCode << "), Credits: " << courseCredits << endl;
    }
};

// ---------------- USER ------------------

class User {
protected:
    string ids[100], names[100], passwords[100], roles[100];
    int userCount = 0;

public:
    string loggedin = "";
    string loggedRole = "";

    void getUsername(string& username) {
        username = names[userCount - 1];}

    void getPassword(string& password) {
        password = passwords[userCount - 1];}

    void getUserID(string& id) {
        id = ids[userCount - 1];}



    void loadFromFile() {
        ifstream inFile("users.txt");
        userCount = 0;
        while (inFile >> ids[userCount] >> names[userCount] >> passwords[userCount] >> roles[userCount]) {
            userCount++;
        }
        inFile.close();
    }

    void saveToFile() {
        string newId = ids[userCount];
        string newName = names[userCount];

        ifstream inFile("users.txt");
        string id, name, pass, role;
        while (inFile >> id >> name >> pass >> role) {
            if (id == newId || name == newName) {
                cout << "User already exists in file.\n";
                inFile.close();
                return;
            }
        }
        inFile.close();

        ofstream outFile("users.txt", ios::app);
        outFile << newId << " " << newName << " " << passwords[userCount] << " " << roles[userCount] << "\n";
        outFile.close();
    }

    void signup() {
        cout << "Sign Up:\n";
        cout << "Enter ID: ";
        cin >> ids[userCount];
        cout << "Enter Username: ";
        cin >> names[userCount];
        cout << "Enter Password: ";
        cin >> passwords[userCount];
        cout << "Enter Role (student/admin): ";
        cin >> roles[userCount];

        saveToFile();
        loggedin = "loggedin";
        loggedRole = roles[userCount];
        userCount++;
        cout << "Sign up successful.\n";
    }

    void login() {
        if (userCount == 0) {
            cout << "No users loaded. Sign up first.\n";
            return;
        }

        string input, inputpass;
        int found = -1;

        while (found == -1) {
            cout << "Enter ID or Username: ";
            cin >> input;
            for (int i = 0; i < userCount; i++) {
                if (input == ids[i] || input == names[i]) {
                    found = i;
                    break;
                }
            }
            if (found == -1) cout << "User not found. Try again.\n";
        }

        while (true) {
            cout << "Enter Password: ";
            cin >> inputpass;
            if (inputpass == passwords[found]) {
                cout << "Login successful.\n";
                loggedin = "loggedin";
                loggedRole = roles[found];
                return;
            } else {
                cout << "Incorrect password. Try again.\n";
            }
        }
    }

    void menu() {
        loadFromFile();

        if (userCount == 0) {
            string choice;
            cout << "No users found. Do you want to sign up? (yes/no): ";
            cin >> choice;

            if (choice == "yes" || choice == "Yes") {
                signup();
                return;
            } else {
                cout << "You must sign up to continue.\n";
                return;
            }
        }

        string option;
        while (true) {
            cout << "Choose an option (signup/login): ";
            cin >> option;

            if (option == "signup" || option == "Signup") {
                signup();
                break;
            } else if (option == "login" || option == "Login") {
                login();
                break;
            } else {
                cout << "Invalid option. Please enter 'signup' or 'login'.\n";
            }
        }
    }

    string getUserID() {
        return ids[userCount - 1];
    }
};


// ---------------- instructor ------------------
class Instructor : public User {
private:
    string courses[5];
    int courseCount = 0;

    string studentIDs[50];
    float studentGrades[50];
    int studentCount = 0;

public:
    void addCourse() {
        if (courseCount >= 5) {
            cout << "You can't add more than 5 courses.\n";
            return;
        }
        cin.ignore();
        string cname;
        cout << "Enter course name: ";
        getline(cin, cname);
        courses[courseCount] = cname;
        courseCount++;
        cout << "Course added.\n";
    }

    void showCourses() {
        cout << "Courses:\n";
        for (int i = 0; i < courseCount; i++) {
            cout << "- " << courses[i] << endl;
        }
    }

    void removeCourse() {
        cin.ignore();
        string cname;
        cout << "Course to remove: ";
        getline(cin, cname);
        for (int i = 0; i < courseCount; i++) {
            if (courses[i] == cname) {
                for (int j = i; j < courseCount - 1; j++) {
                    courses[j] = courses[j + 1];
                }
                courseCount--;
                cout << "Removed.\n";
                return;
            }
        }
        cout << "Not found.\n";
    }

    void addStudentGrade() {
        cin.ignore();
        cout << "Student ID: ";
        getline(cin, studentIDs[studentCount]);
        float grade;
        cout << "Grade: ";
        cin >> grade;
        cin.ignore();
        studentGrades[studentCount] = grade;
        studentCount++;
        cout << "Grade added.\n";
    }

    void highestGrade() {
        if (studentCount == 0) {
            cout << "No grades.\n";
            return;
        }
        float maxG = studentGrades[0];
        for (int i = 1; i < studentCount; i++)
            if (studentGrades[i] > maxG) maxG = studentGrades[i];
        cout << "Highest: " << maxG << endl;
    }

    void lowestGrade() {
        if (studentCount == 0) {
            cout << "No grades.\n";
            return;
        }
        float minG = studentGrades[0];
        for (int i = 1; i < studentCount; i++)
            if (studentGrades[i] < minG) minG = studentGrades[i];
        cout << "Lowest: " << minG << endl;
    }

    void averageGrade() {
        if (studentCount == 0) {
            cout << "No grades.\n";
            return;
        }
        float sum = 0;
        for (int i = 0; i < studentCount; i++)
            sum += studentGrades[i];
        cout << "Average: " << (sum / studentCount) << endl;
    }
};


// ---------------- STUDENT ------------------

class Student : public User
{
private:
    string studentID, name;
    string registeredCourseIDs[6];
    float grades[6];
    int courseCount;

public:
    Student(string id,string studentName)
        : studentID(id), name(studentName), courseCount(0) {}

    void registerCourse(string courseID) {
        if (courseCount < 6) {
            registeredCourseIDs[courseCount] = courseID;
            grades[courseCount] = 0.0;
            courseCount++;
            cout << "Course " << courseID << " registered successfully"<<endl;
        } else {
            cout << "Can't register more than 6 courses" << endl;
        }
    }

    void dropCourse(string courseID) {
        bool Coursefound = false;
        for (int i = 0; i < courseCount; i++) {
            if (registeredCourseIDs[i] == courseID) {
                for (int j = i; j < courseCount - 1; j++) {
                    registeredCourseIDs[j] = registeredCourseIDs[j + 1];
                    grades[j] = grades[j + 1];
                }
                courseCount--;
                Coursefound = true;
                cout << "Course dropped: " << courseID << endl;
                break;
            }
        }
        if (!Coursefound)
        {
            cout << "Course not found" << endl;
        }
    }

    void setGrade(string courseID, float grade) {
        for (int i = 0; i < courseCount; i++) {
            if (registeredCourseIDs[i] == courseID) {
                grades[i] = grade;
                return;
            }
        }
        cout << "Course not found" << endl;
    }

    float getAverageGrade() {
        if (courseCount == 0)
        {
            return 0.0;
        }
        float sum = 0.0;
        for (int i = 0; i < courseCount; i++)
        {
            sum += grades[i];
        }
        return sum / courseCount;
    }

    void viewGrade(string courseID)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (registeredCourseIDs[i] == courseID)
        {
            cout << "Grade: " << grades[i] << endl;
            return;
        }
    }
    cout << "Course not found" << endl;
}


    void displayInfo() {
        cout << "Student ID: " << studentID << "\nName: " << name << "\nCourses:\n";
        for (int i = 0; i < courseCount; i++)
            cout << registeredCourseIDs[i] << ": " << grades[i] << endl;
        cout << "Average Grade: " << getAverageGrade() << endl;
    }

    void studentMenu() {
        int choice;
        string courseID;
        float grade;

        while (true) {
            cout << "\n--- Student Menu ---\n";
            cout << "1. Register Course\n2. Drop Course\n3. Set Grade\n4. View Grade\n5. View Average\n6. Display Info\n7. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                 cout << "Enter Course ID: ";
                 cin >> courseID;
                 registerCourse(courseID);
                 break;
                case 2:
                 cout << "Enter Course ID: ";
                 cin >> courseID;
                 dropCourse(courseID);
                 break;
                case 3:
                 cout << "Enter Course ID: ";
                 cin >> courseID;
                 cout << "Grade: ";
                 cin >> grade;
                 setGrade(courseID, grade);
                 break;
                case 4:
                 cout << "Enter Course ID: ";
                 cin >> courseID;
                 viewGrade(courseID);
                 break;

                case 5:
                 cout << "Average Grade: " << getAverageGrade() << endl;
                 break;
                case 6:
                 displayInfo();
                 break;
                case 7:
                 return;
                default:
                 cout << "Invalid choice" << endl;
            }
        }
    }
};


// ---------------- ADMIN ------------------

class Administrator : public User {
private:
    Course courses[50];
    int courseCount;

public:
    Administrator(string id, string username, string password)
    : courseCount(0) {}


    void adminMenu() {
        int choice;
        while (true) {
            cout << "\n--- Admin Menu ---\n";
            cout << "1. Add User (student/instructor)\n";
            cout << "2. Remove User\n";
            cout << "3. Add Course\n";
            cout << "4. Remove Course\n";
            cout << "5. Exit Admin Menu\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string id, username, password, type;
                cout << "Enter user ID: ";
                cin >> id;
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                cout << "Enter user type (student/instructor): ";
                cin >> type;

                ofstream outFile("users.txt", ios::app);
                outFile << id << " " << username << " " << password << " " << type << "\n";
                outFile.close();

                cout << type << " added successfully.\n";

            } else if (choice == 2) {
                string delId;
                cout << "Enter user ID to remove: ";
                cin >> delId;

                ifstream inFile("users.txt");
                ofstream tempFile("temp.txt");

                string id, username, password, role;
                int found = 0;

                while (inFile >> id >> username >> password >> role) {
                    if (id != delId) {
                        tempFile << id << " " << username << " " << password << " " << role << "\n";
                    } else {
                        found = 1;
                    }
                }

                inFile.close();
                tempFile.close();
                remove("users.txt");
                rename("temp.txt", "users.txt");

                if (found == 1) {
                    cout << "User removed successfully.\n";
                } else {
                    cout << "User not found.\n";
                }

            } else if (choice == 3) {
                Course course;
                course.setCourseInfo();
                course.addStudentsInfo();
                course.saveCourseToFile();

            } else if (choice == 4) {
                string delCode;
                cout << "Enter Course Code to remove: ";
                cin >> delCode;

                ifstream inFile("courses.txt");
                ofstream tempFile("temp.txt");

                string line;
                int found = 0;

                while (getline(inFile, line)) {
                    if (line.find(delCode) != string::npos) {
                        found = 1;
                        // skip this course's block
                        while (getline(inFile, line)) {
                            if (line == "END") {
                                break;
                            }
                        }
                    } else {
                        tempFile << line << "\n";
                    }
                }

                inFile.close();
                tempFile.close();
                remove("courses.txt");
                rename("temp.txt", "courses.txt");

                if (found == 1) {
                    cout << "Course removed successfully.\n";
                } else {
                    cout << "Course not found.\n";
                }

            } else if (choice == 5) {
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};


// ---------------- MAIN ------------------

int main() {

    ifstream checkFile("users.txt");
    string idCheck, usernameCheck, passwordCheck, roleCheck;
    bool adminFound = false;

    if (checkFile.is_open()) {
        while (checkFile >> idCheck >> usernameCheck >> passwordCheck >> roleCheck) {
            if (roleCheck == "admin") {
                adminFound = true;
                break;
            }
        }
        checkFile.close();
    }

    if (!adminFound) {
        ofstream createAdmin("users.txt", ios::app);
        if (createAdmin.is_open()) {
            createAdmin << "A001 admin admin123 admin\n"; // ID, username, password, role
            createAdmin.close();
            cout << "Default admin created. Username: admin, Password: admin123\n";
        }
    }


    User user;
    user.menu();

    if (user.loggedin == "loggedin") {
    string id, username, password;
    user.getUserID(id);
    user.getUsername(username);
    user.getPassword(password);

    if (user.loggedRole == "student") {
        string name;
        cout << "Enter your Name: ";
        cin.ignore();
        getline(cin, name);
        Student student(id, name);
        student.studentMenu();

    } else if (user.loggedRole == "admin") {
        Administrator admin(id, username, password);
        admin.adminMenu();

    } else if (user.loggedRole == "instructor") {
        Instructor inst;
        int choice;

        while (true) {
            cout << "\n--- Instructor Menu ---\n";
            cout << "1. Add Course\n2. Show Courses\n3. Remove Course\n";
            cout << "4. Add Student Grade\n5. Highest Grade\n";
            cout << "6. Lowest Grade\n7. Average Grade\n8. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: inst.addCourse(); break;
                case 2: inst.showCourses(); break;
                case 3: inst.removeCourse(); break;
                case 4: inst.addStudentGrade(); break;
                case 5: inst.highestGrade(); break;
                case 6: inst.lowestGrade(); break;
                case 7: inst.averageGrade(); break;
                case 8: return 0;
                default: cout << "Invalid choice.\n";
            }
        }
    } else {
        cout << "Unknown role. Access denied.\n";
    }
} else {
    cout << "You must sign up or log in first to proceed.\n";
}


    return 0;
}
