#include<iostream> 

#include<string> 

using namespace std; 

//BASE CLASS 

class Person{ 

protected: 

string name; 

int id; 

public: 

Person():name(""),id(0) {} //Default Constructor 

//set functions 

void set_name(string n){ name=n; }  

void set_id(int i){ id=i; } 

//get functions 

string get_name(){ return name; } 

int get_id(){ return id; } 

void show_Person(){ //Display 

cout<<"NAME: "<<name<<endl; 

cout<<"ID:"<<id<<endl; 

} 

}; 

  

//DERIVE CLASS FROM PERSON 

class Student:public Person { 

protected: 

int roll_num; 

string department; 

public: 

Student():roll_num(0),department("") {} 

//set functions 

void set_rollnum(int r){ roll_num=r; } 

void set_department(string d){ department=d; } 

int getroll_num(){ return roll_num; } 

string get_department(){ return department; } 

void show_Student(){ 

show_Person(); 

cout<<"Roll Number: "<<roll_num<<endl; 

cout<<"Department:"<<department<<endl; 

} 

}; 

  

// GLOBAL VARIABLES 

Student students[100]; 

int studentCount = 0; 

struct Registration { 

int roll_num; 

int event_id; 

}; 

Registration reg[100]; 

int regCount = 0; 

  

// FUNCTION: Check if roll number already exists 

bool isRollNumExists(int roll) { 

for(int i = 0; i < studentCount; i++) { 

if(students[i].getroll_num() == roll) 

return true; 

} 

return false; 

} 

  

// ADD STUDENT : No duplicate roll numbers 

void addStudent(Student s[],int &count){ 

if(count>=100){ 

cout<<"LIMIT REACHED!\n"; //limits of adding student is 100 

return; 

} 

string name,department; 

int id,roll_num; 

cout<<"\nEnter Name: "; 

cin.ignore(); 

getline(cin, name); 

cout<<"Enter ID: "; 

cin>>id; 

cout<<"Enter The Roll Number: "; 

cin>>roll_num; 

//  Check for duplicate roll number 

if(isRollNumExists(roll_num)) { 

cout << "Error: Roll Number " << roll_num << " already exists. Use a different Roll Number.\n"; 

return; 

}      

// adding students information 

cout<<"Enter The Department: "; 

cin.ignore(); 

getline(cin, department); 

s[count].set_name(name); 

s[count].set_id(id); 

s[count].set_rollnum(roll_num); 

s[count].set_department(department); 

count++; 

cout<< "Student ADDED SUCCESSFULLY!\n"; 

} 

  

// SEARCH STUDENT BY ROLL NO 

void Search_stud(Student s[],int &count){ 

int roll_num; 

cout<<"Enter The Roll Number: "; 

cin>>roll_num; 

for(int i=0;i<count;i++){ 

if(s[i].getroll_num()==roll_num){ 

cout<<"STUDENT FOUND!\n";       //if student is found ;show 

s[i].show_Student(); 

return; 

} 

} 

cout<<"SORRY IT'S NOT HERE\n";  //if not found display a msg 

} 

// DISPLAY ALL STUDENTS 

void display_allStud(Student s[],int &count){ 

cout<<"\nDISPLAY OF ALL STUDENTS:\n"; 

for(int i=0;i<count;i++){ 

s[i].show_Student(); 

cout<<"--------------"<<endl; 

} 

} 

// CANCEL REGISTRATION 

void cancelRegistration() { 

int roll, eventID; 

cout << "Enter Student Roll Number: "; 

cin >> roll; 

cout << "Enter Event ID: "; 

cin >> eventID; 

// Find matching registration 

for (int i = 0; i < regCount; i++) { 

if (reg[i].roll_num == roll && reg[i].event_id == eventID) { 

// Shift remaining records left 

for (int j = i; j < regCount - 1; j++) { 

reg[j] = reg[j + 1]; 

} 

regCount--;     //cancelling registrations 

cout << "Registration cancelled successfully!\n"; 

return; 

} 

} 

cout << "Registration not found!\n"; 

} 

  

// Shows report 

void report() { 

cout << "\n-- Registration Report --" << endl; 

// Display all active registrations 

for (int i = 0; i < regCount; i++) { 

cout << "Student Roll: " << reg[i].roll_num 

<< " | Event ID: " << reg[i].event_id << endl; 

}} 

// Calculates total fee 

void feeSumm() { 

float feePerEvent = 500.0;  // Fixed fee for every registration 

float totalRevenue = regCount * feePerEvent;  // Total revenue calculation 

cout << "\n-- Fee Summary --" << endl; 

cout << "Active Registrations: " << regCount << endl; 

cout << "Total Revenue: " << totalRevenue << endl; 

} 

  

// Base Class: Event 

class Event { 

protected: 

int eventID; 

string title; 

float baseFee; 

int capacity; 

public: 

void setEvent(int id, string t, float fee, int cap) { //parameterized constructor 

eventID = id; 

title = t; 

baseFee = fee; 

capacity = cap; 

} 

int getEventID() { return eventID; } 

// Virtual function  

virtual float calculateFee() { return baseFee; } 

virtual void display() {  // Virtual display function 

cout << "Event ID: " << eventID; 

cout << ", Title: " << title; 

cout << ", Fee: " << calculateFee(); 

cout << ", Capacity: " << capacity << endl; 

} 

// Virtual destructor 

virtual ~Event() {} 

}; 

  

// Derived Class: Seminar 

class Seminar : public Event { 

private: 

string speakerName; 

public: 

void setSeminar(int id, string t, float fee, int cap, string speaker) {  //constructor 

setEvent(id, t, fee, cap); 

speakerName = speaker; 

} 

// Seminar fee includes extra charges 

float calculateFee() override { return baseFee + 500; } 

void display() override { 

Event::display();  

 

//displaying speaker name 

cout << "Speaker: " << speakerName << endl; 

} 

}; 

  

// Derived Class: Competition 

class Competition : public Event { 

private: 

float prizeAmount; 

public: 

void setCompetition(int id, string t, float fee, int cap, float prize) { 

setEvent(id, t, fee, cap); 

prizeAmount = prize; 

} 

// Competition fee depends on prize amount 

float calculateFee() override { return baseFee + (0.1f * prizeAmount); } 

void display() override { 

Event::display(); 

cout << "Prize: " << prizeAmount << endl; 

} 

}; 

  

// EventManager 

class EventManager { 

private: 

Event* events[10]; 

int count; 

public: 

EventManager() { count = 0; } 

// Checks duplicate event IDs 

bool isEventExists(int id) { 

for (int i = 0; i < count; i++) { 

if (events[i]->getEventID() == id) { 

return true; 

} 

} 

return false; 

} 

// Adds event dynamically 

void addEvent(Event* e) { 

if (count >= 10) { 

cout << "Event limit reached. Cannot add more events.\n"; 

delete e; 

return; 

} 

if (isEventExists(e->getEventID())) {  // Avoid duplicate IDs 

cout << "Error: Event ID " << e->getEventID() << " already exists. Use a different ID.\n"; 

delete e; 

return; 

} 

//adding an event 

events[count] = e; 

count++; 

cout << "Event added successfully!\n"; 

} 

//displaying all events  

void displayAllEvents() { 

for (int i = 0; i < count; i++) { 

events[i]->display(); 

cout << "\n"; 

} 

} 

//searching event by ID 

void searchEventByID(int id) { 

for (int i = 0; i < count; i++) { 

if (events[i]->getEventID() == id) { 

cout << "Event Found:\n"; 

events[i]->display(); 

return; 

} 

} 

cout << "Event not found\n"; 

} 

// Update event information 

void updateEventDetails(int id, string newTitle, float newFee, int newCap) { 

for (int i = 0; i < count; i++) { 

if (events[i]->getEventID() == id) { 

events[i]->setEvent(id, newTitle, newFee, newCap); 

cout << "Event updated successfully\n"; 

return; 

} 

} 

cout << "Event not found\n"; 

} 

~EventManager() { // Destructor 

for (int i = 0; i < count; i++) { 

delete events[i]; 

}} 

}; 

// REGISTER STUDENT IN EVENT 

void registerStudentForEvent(EventManager &eManager) { 

int roll, eventID; 

cout << "Enter Student Roll Number: "; 

cin >> roll; 

cout << "Enter Event ID: "; 

cin >> eventID; 

if (!eManager.isEventExists(eventID)) {  // Event validation 

cout << "Error: Event ID " << eventID << " does not exist!\n"; 

return; 

}  

if (!isRollNumExists(roll)) {  // Student validation 

cout << "Student not found!\n"; 

return; 

} 

reg[regCount].roll_num = roll;   // Store registration 

reg[regCount].event_id = eventID; 

regCount++; 

cout << "Registration successful!\n"; 

} 

 //main function 

int main() { 

EventManager eManager;   //creating object of event manager class 

int mainChoice = 0; 

  

while (mainChoice!= 9) { 

cout << "\n======================================"; 

cout << "\n SMART EVENT MANAGEMENT SYSTEM"; 

cout << "\n======================================"; 

cout << "\n1. Add Student"; 

cout << "\n2. Display All Students"; 

cout << "\n3. Search Student by Roll Number"; 

cout << "\n4. Add New Event (Seminar/Competition)"; 

cout << "\n5. Display All Events"; 

cout << "\n6. Register Student for Event"; 

cout << "\n7. Cancel Registration"; 

cout << "\n8. View Reports & Fee Summary"; 

cout << "\n9. Exit"; 

cout << "\nEnter Choice: "; 

cin >> mainChoice; 

  

if (mainChoice == 1) {            //adding event 

addStudent(students, studentCount); 

} 

else if (mainChoice == 2) {         //display events 

display_allStud(students, studentCount); 

} 

else if (mainChoice == 3) {          //searching student 

Search_stud(students, studentCount); 

} 

else if (mainChoice == 4) { 

int type;     //selecting the type of event 

cout << "Enter Event Type (1 for Seminar, 2 for Competition): "; 

cin >> type; 

int id, cap; 

string title; 

float fee = 500.0;  //fixed fee of event 

cout << "Enter ID: "; cin >> id; 

cout << "Enter Title: "; cin.ignore(); getline(cin, title); 

cout << "Enter Capacity: "; cin >> cap; 

if (type == 1) {    

string speaker; 

cout << "Enter Speaker Name: "; 

cin.ignore(); getline(cin, speaker); 

Seminar* s = new Seminar(); 

s->setSeminar(id, title, fee, cap, speaker);      //displaying details of seminar 

eManager.addEvent(s); 

} else { 

float prize; 

cout << "Enter Prize Amount: "; 

cin >> prize; 

Competition* c = new Competition(); 

c->setCompetition(id, title, fee, cap, prize);  //displaying details of competition 

eManager.addEvent(c); 

} 

} 

else if (mainChoice == 5) {          //display events 

eManager.displayAllEvents(); 

} 

else if (mainChoice == 6) {              //display events 

registerStudentForEvent(eManager); 

} 

else if (mainChoice == 7) {       //cancel registration 

cancelRegistration(); 

} 

else if (mainChoice == 8) {        //showing report & summary 

report(); 

feeSumm(); 

} 

else if (mainChoice == 9) {       //exiting system 

cout << "Exiting System. Goodbye!\n"; 

} 

} 

return 0; 

} 