//The implementation file for Course.h
//It loads students from a text file.
#include <iostream>
#include <cstring>

#include "Course.h"
#include "Student.h"
using namespace std;

//initiaizes a course variable and returns it. The array is empty
//and the number of students is set to 0.
Course initCourse() {
	Course course;
	course.numStudents = 0;
	return course;
}

//reads a student from the file and calls AddStudent
void readStudent(ifstream &inFile, Course &course) {
while(inFile.peek() !=EOF) {  
  Student student;

  inFile.get(student.first, 20, ';');
  inFile.ignore(1, ';'); 
  inFile.get(student.last, 20, ';');
  inFile.ignore(1, ';'); 
  inFile >> student.gpa;
  inFile.ignore(100, '\n'); // consume rest of line / newline

  addStudent(student, course);
	}
}

//adds a student to the roster, and increment count
//modify this function to add the student sorted by name
//do not use any sorting functions.
//See this example in zyBooks Section 14.7 [https://learn.zybooks.com/zybook/PCCCS161BSpring23/chapter/14/section/7]
void addStudent(Student student, Course &course) {
	int i = course.numStudents - 1;
	while (i >= 0 && strcmp(course.roster[i].last, student.last) > 0) {
		course.roster[i + 1] = course.roster[i];
		i--;
	} // comparing byte values is convenient :)

	course.roster[i + 1] = student; 
	course.numStudents++;
}

//prints a whole Course roster calling student print.
//use a for loop and print all the students
//must call the printStd function in Student.h
void printRoster(Course course)
{
  for(int i = 0; i < course.numStudents; i++)
  {
	printStd(course.roster[i]);
  }
}

void optionsMenu(Course &course)
{
  int choice;

  cout << "Menu: " << endl;
  cout << "(1) Add a Student" << endl;
  cout << "(2) Drop a student" << endl;
  cout << "(3) Find student with highest GPA" << endl;
  cout << "(4) Exit" << endl;
  cout << "Enter your choice: ";
  cin >> choice;
  cin.ignore(100, '\n'); // consume rest of line / newline

  if (choice == 1)
  {
	// Prompt for student information here, then pass it to addStudent
	char first[20], last[20];
	double gpa;

	cout << "Enter first name: ";
	cin.get(first, 20);
	cin.ignore(100, '\n');

	cout << "Enter last name: ";
	cin.get(last, 20);
	cin.ignore(100, '\n');

	cout << "Enter GPA: ";
	cin >> gpa;
	cin.ignore(100, '\n');

	Student newStudent = initStudent(first, last, gpa);
	addStudent(newStudent, course);
  }
  else if (choice == 2) {
    cout << "Enter the last name of the student to drop: ";
    char lastName[20];

    cin.get(lastName, 20);
    cin.ignore(100, '\n');

    dropStudent(lastName, course);
  }
  else if (choice == 3) {
    // call find student with highest gpa function
  }
  else if (choice == 4) {
    cout << "Exiting program..." << endl;
    exit(0);
  }
  else {
    cout << "Invalid choice. Please try again." << endl;
    optionsMenu(course);
  }
}

// Removes the student with the matching last name from the roster.
// Shifts all following students left to fill the gap.
void dropStudent(char *lastName, Course &course) {
  int i = 0;
  // Search for the student by last name
  while (i < course.numStudents && strcmp(course.roster[i].last, lastName) != 0) {
    i++;
  }
  if (i < course.numStudents) {
    // Shift every student after index i one spot to the left
    for (int j = i; j < course.numStudents - 1; j++) {
      course.roster[j] = course.roster[j + 1];
    }
    course.numStudents--;
    cout << "Student " << lastName << " has been dropped." << endl;
  } else {
    cout << "Student with last name \"" << lastName << "\" not found." << endl;
  }
}




Student findStudentHighestGPA(Course course) {

 Student highestGPAStudent = course.roster[0];
for (int i = 1; i < course.numStudents; i++) {
    if (course.roster[i].gpa > highestGPAStudent.gpa) {
      highestGPAStudent = course.roster[i];
    }
  }
  return highestGPAStudent;
}
