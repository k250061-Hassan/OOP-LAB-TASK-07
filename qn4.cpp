#include <iostream>
#include <vector>

using namespace std;

class Person {
protected:
    string name;
    int id;
    string address;
    string phoneNumber;
    string email;

public:
    Person(string n, int i, string addr, string phone, string mail)
        : name(n), id(i), address(addr), phoneNumber(phone), email(mail) {}

    virtual void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Address: " << address << endl;
        cout << "Phone: " << phoneNumber << endl;
        cout << "Email: " << email << endl;
    }

    void updateInfo(string addr, string phone, string mail) {
        address = addr;
        phoneNumber = phone;
        email = mail;
    }

    string getName() {
        return name;
    }
};


class Student : public Person {
private:
    vector<string> coursesEnrolled;
    double GPA;
    int enrollmentYear;

public:
    Student(string n, int i, string addr, string phone, string mail,
            vector<string> courses, double gpa, int year)
        : Person(n,i,addr,phone,mail),
          coursesEnrolled(courses), GPA(gpa), enrollmentYear(year) {}

    void displayInfo() override {
        Person::displayInfo();
        cout << "Enrollment Year: " << enrollmentYear << endl;
        cout << "GPA: " << GPA << endl;

        cout << "Courses Enrolled: ";
        for(string c : coursesEnrolled)
            cout << c << " ";
        cout << endl;
    }
};


class Professor : public Person {
private:
    string department;
    vector<string> coursesTaught;
    double salary;

public:
    Professor(string n, int i, string addr, string phone, string mail,
              string dept, vector<string> courses, double sal)
        : Person(n,i,addr,phone,mail),
          department(dept), coursesTaught(courses), salary(sal) {}

    void displayInfo() override {
        Person::displayInfo();
        cout << "Department: " << department << endl;
        cout << "Salary: " << salary << endl;

        cout << "Courses Taught: ";
        for(string c : coursesTaught)
            cout << c << " ";
        cout << endl;
    }
};


class Staff : public Person {
private:
    string department;
    string position;
    double salary;

public:
    Staff(string n, int i, string addr, string phone, string mail,
          string dept, string pos, double sal)
        : Person(n,i,addr,phone,mail),
          department(dept), position(pos), salary(sal) {}

    void displayInfo() override {
        Person::displayInfo();
        cout << "Department: " << department << endl;
        cout << "Position: " << position << endl;
        cout << "Salary: " << salary << endl;
    }
};


class Course {
private:
    string courseId;
    string courseName;
    int credits;
    string instructor;
    string schedule;
    vector<string> students;

public:
    Course(string id, string name, int cred, string instr, string sched)
        : courseId(id), courseName(name), credits(cred),
          instructor(instr), schedule(sched) {}

    void registerStudent(Student &s) {
        students.push_back(s.getName());
        cout << s.getName() << " registered in " << courseName << endl;
    }

    void calculateGrades() {
        cout << "Grades calculated for course: " << courseName << endl;
    }

    void displayCourse() {
        cout << "\nCourse ID: " << courseId << endl;
        cout << "Course Name: " << courseName << endl;
        cout << "Instructor: " << instructor << endl;
        cout << "Schedule: " << schedule << endl;

        cout << "Registered Students: ";
        for(string s : students)
            cout << s << " ";
        cout << endl;
    }
};


int main() {

    vector<string> studentCourses = {"OOP", "DSA"};
    Student s1("Hassan", 101, "Karachi", "123456", "hassan@email.com",
               studentCourses, 3.8, 2023);

    vector<string> profCourses = {"OOP"};
    Professor p1("Dr. Ali", 201, "Lahore", "987654", "ali@email.com",
                 "Computer Science", profCourses, 120000);

    Staff st1("Ahmed", 301, "Islamabad", "555555", "ahmed@email.com",
              "Administration", "Manager", 60000);

    Course c1("CS101", "Object Oriented Programming", 3, "Dr. Ali", "Mon-Wed");

    cout << "\n--- Student Info ---\n";
    s1.displayInfo();

    cout << "\n--- Professor Info ---\n";
    p1.displayInfo();

    cout << "\n--- Staff Info ---\n";
    st1.displayInfo();

    cout << "\n--- Course Registration ---\n";
    c1.registerStudent(s1);

    c1.calculateGrades();
    c1.displayCourse();

    return 0;
}