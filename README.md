# Smart Event Management System

A console-based Management and Booking application built in C++ using advanced Object-Oriented Programming (OOP) architectures. The system handles student data collection, dynamic event creation (Seminars and Competitions), cross-validated event registrations, cancellation logs, and real-time revenue calculations.

---

## 🚀 Features

* **Multi-Tier Inheritance:** Models real-world entities cleanly by deriving specialized sub-classes (`Student` from `Person`, and `Seminar`/`Competition` from `Event`).
* **Runtime Polymorphism:** Leverages virtual functions to dynamically override execution behavior, calculating custom structural fees and targeted component displays for varied event types.
* **Smart Identity Constraints:** Features automated cross-entity validation checking to prevent duplicate Roll Numbers or overlapping Event IDs.
* **Dynamic Memory & Aggregation:** Coordinates sub-objects dynamically via an overarching `EventManager` system handling heap lifecycles explicitly to prevent memory leaks.
* **Transactional Records:** Maintains safe index-shifting mechanisms to gracefully cancel active registrations and auto-adjust revenue metrics.

---

## 🛠️ System Architecture

### Class & Data Models
* **`Person` ➔ `Student`:** Tracks fundamental demographics expanding into academic profiles (`roll_num`, `department`).
* **`Event` ➔ `Seminar` / `Competition`:** Base class defines structure, while derived instances alter pricing structures (`Seminar` adds flat premium charges; `Competition` scales costs dynamically at 10% of total prize pools).
* **`Registration` (Struct):** Acts as a structural relational mapping connecting student records directly to ongoing events.

---

## 📸 Application Walkthrough & Output

### 1. Main System Dashboard
The main execution screen exposes a complete suite of administration utilities including student onboarding, seminar management, and live reporting metrics.

<img src="screenshots/main_menu.png" alt="Smart Event Management Main Menu" width="700">

### 2. Registration Validation & Verification
The booking engine validates operations interactively. It stops entry processing if student data is missing from the system or if an input ID hits a verification bottleneck.

<img src="screenshots/registration_validation.png" alt="Registration and Validation Process" width="700">

### 3. Fee Analytics & Summary Reporting
Generates real-time structural audits containing localized registration breakdowns alongside live revenue tallies.

<img src="screenshots/reports_summary.png" alt="Reports and Fee Summary Output" width="700">

---

## 💻 How To Run

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/YOUR_USERNAME/smart-event-management-system.git](https://github.com/YOUR_USERNAME/smart-event-management-system.git)
   cd smart-event-management-system