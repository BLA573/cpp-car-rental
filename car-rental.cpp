#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <limits>
#include <algorithm>
#include <cstdlib>
#include <typeinfo>

using namespace std;

// Struct definitions
struct Customer {
    int customerID;
    string firstName;
    string lastName;
    string phone;
    string email;
};

struct Car {
    int carID;
    string make;
    string model;
    int year;
    bool isAvailable;
    int branchID;
};

struct Branch {
    int branchID;
    string branchName;
    string location;
};

struct Rental {
    int rentalID;
    int customerID;
    int carID;
    string startDate;
    string endDate;
    bool isReturned;
};

struct Payment {
    int paymentID;
    int rentalID;
    double amount;
    string paymentDate;
};

struct Penalty {
    int penaltyID;
    int rentalID;
    double amount;
    string reason;
};

struct Employee {
    int employeeID;
    string firstName;
    string lastName;
    string position;
    int branchID;
};

// Global variables
vector<Customer> customers;
vector<Car> cars;
vector<Branch> branches;
vector<Employee> employees;
vector<Rental> rentals;
vector<Payment> payments;
vector<Penalty> penalties;

// Function prototypes
void saveData();
void loadData();
void displayMenu();
string getCurrentDate();
int getValidatedInt(const string& prompt);
string sanitizeForCsv(const string& input);
string buildCsvLine(const Customer& item);
string buildCsvLine(const Car& item);
string buildCsvLine(const Branch& item);
string buildCsvLine(const Employee& item);
string buildCsvLine(const Rental& item);
string buildCsvLine(const Payment& item);
string buildCsvLine(const Penalty& item);
Customer* findByID(vector<Customer>& items, int id);
Car* findByID(vector<Car>& items, int id);
Branch* findByID(vector<Branch>& items, int id);
Employee* findByID(vector<Employee>& items, int id);
Rental* findByID(vector<Rental>& items, int id);
Payment* findByID(vector<Payment>& items, int id);
Penalty* findByID(vector<Penalty>& items, int id);

// Helper functions
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << (1900 + ltm->tm_year) << "-"
       << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
       << setw(2) << setfill('0') << ltm->tm_mday;
    return ss.str();
}

int getValidatedInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

string sanitizeForCsv(const string& input) {
    string result = input;
    size_t pos = 0;
    while ((pos = result.find("\"", pos)) != string::npos) {
        result.insert(pos, "\"");
        pos += 2;
    }
    if (result.find(",") != string::npos || result.find("\"") != string::npos || result.find("\n") != string::npos) {
        result = "\"" + result + "\"";
    }
    return result;
}

string buildCsvLine(const Customer& item) {
    stringstream ss;
    ss << item.customerID << ","
       << sanitizeForCsv(item.firstName) << ","
       << sanitizeForCsv(item.lastName) << ","
       << sanitizeForCsv(item.phone) << ","
       << sanitizeForCsv(item.email);
    return ss.str();
}

string buildCsvLine(const Car& item) {
    stringstream ss;
    ss << item.carID << ","
       << sanitizeForCsv(item.make) << ","
       << sanitizeForCsv(item.model) << ","
       << item.year << ","
       << item.isAvailable << ","
       << item.branchID;
    return ss.str();
}

string buildCsvLine(const Branch& item) {
    stringstream ss;
    ss << item.branchID << ","
       << sanitizeForCsv(item.branchName) << ","
       << sanitizeForCsv(item.location);
    return ss.str();
}

string buildCsvLine(const Employee& item) {
    stringstream ss;
    ss << item.employeeID << ","
       << sanitizeForCsv(item.firstName) << ","
       << sanitizeForCsv(item.lastName) << ","
       << sanitizeForCsv(item.position) << ","
       << item.branchID;
    return ss.str();
}

string buildCsvLine(const Rental& item) {
    stringstream ss;
    ss << item.rentalID << ","
       << item.customerID << ","
       << item.carID << ","
       << sanitizeForCsv(item.startDate) << ","
       << sanitizeForCsv(item.endDate) << ","
       << item.isReturned;
    return ss.str();
}

string buildCsvLine(const Payment& item) {
    stringstream ss;
    ss << item.paymentID << ","
       << item.rentalID << ","
       << item.amount << ","
       << sanitizeForCsv(item.paymentDate);
    return ss.str();
}

string buildCsvLine(const Penalty& item) {
    stringstream ss;
    ss << item.penaltyID << ","
       << item.rentalID << ","
       << item.amount << ","
       << sanitizeForCsv(item.reason);
    return ss.str();
}

Customer* findByID(vector<Customer>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].customerID == id) return &items[i];
    return NULL;
}

Car* findByID(vector<Car>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].carID == id) return &items[i];
    return NULL;
}

Branch* findByID(vector<Branch>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].branchID == id) return &items[i];
    return NULL;
}

Employee* findByID(vector<Employee>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].employeeID == id) return &items[i];
    return NULL;
}

Rental* findByID(vector<Rental>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].rentalID == id) return &items[i];
    return NULL;
}

Payment* findByID(vector<Payment>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].paymentID == id) return &items[i];
    return NULL;
}

Penalty* findByID(vector<Penalty>& items, int id) {
    for (size_t i = 0; i < items.size(); i++)
        if (items[i].penaltyID == id) return &items[i];
    return NULL;
}

void loadData() {
    ifstream file("data.csv");
    if (!file.is_open()) {
        cout << "No existing data file found.\n";
        return;
    }

    // Clear existing data
    customers.clear();
    cars.clear();
    branches.clear();
    employees.clear();
    rentals.clear();
    payments.clear();
    penalties.clear();

    string line;
    string currentSection;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == '#') {
            currentSection = line.substr(1);
            continue;
        }

        stringstream ss(line);
        string field;
        vector<string> fields;
        while (getline(ss, field, ',')) {
            fields.push_back(field);
        }

        if (currentSection == "Customers" && fields.size() >= 5) {
            Customer c;
            c.customerID = stoi(fields[0]);
            c.firstName = fields[1];
            c.lastName = fields[2];
            c.phone = fields[3];
            c.email = fields[4];
            customers.push_back(c);
        } else if (currentSection == "Cars" && fields.size() >= 6) {
            Car c;
            c.carID = stoi(fields[0]);
            c.make = fields[1];
            c.model = fields[2];
            c.year = stoi(fields[3]);
            c.isAvailable = fields[4] == "1";
            c.branchID = stoi(fields[5]);
            cars.push_back(c);
        } else if (currentSection == "Branches" && fields.size() >= 3) {
            Branch b;
            b.branchID = stoi(fields[0]);
            b.branchName = fields[1];
            b.location = fields[2];
            branches.push_back(b);
        } else if (currentSection == "Employees" && fields.size() >= 5) {
            Employee e;
            e.employeeID = stoi(fields[0]);
            e.firstName = fields[1];
            e.lastName = fields[2];
            e.position = fields[3];
            e.branchID = stoi(fields[4]);
            employees.push_back(e);
        } else if (currentSection == "Rentals" && fields.size() >= 6) {
            Rental r;
            r.rentalID = stoi(fields[0]);
            r.customerID = stoi(fields[1]);
            r.carID = stoi(fields[2]);
            r.startDate = fields[3];
            r.endDate = fields[4];
            r.isReturned = fields[5] == "1";
            rentals.push_back(r);
        } else if (currentSection == "Payments" && fields.size() >= 4) {
            Payment p;
            p.paymentID = stoi(fields[0]);
            p.rentalID = stoi(fields[1]);
            p.amount = stod(fields[2]);
            p.paymentDate = fields[3];
            payments.push_back(p);
        } else if (currentSection == "Penalties" && fields.size() >= 4) {
            Penalty p;
            p.penaltyID = stoi(fields[0]);
            p.rentalID = stoi(fields[1]);
            p.amount = stod(fields[2]);
            p.reason = fields[3];
            penalties.push_back(p);
        }
    }
    file.close();
}

void saveData() {
    ofstream file("data.csv");
    if (!file.is_open()) {
        cout << "Error opening file for writing.\n";
        return;
    }

    // Write headers and data for each section
    file << "#Customers\n";
    for (size_t i = 0; i < customers.size(); i++) {
        file << buildCsvLine(customers[i]) << "\n";
    }

    file << "\n#Cars\n";
    for (size_t i = 0; i < cars.size(); i++) {
        file << buildCsvLine(cars[i]) << "\n";
    }

    file << "\n#Branches\n";
    for (size_t i = 0; i < branches.size(); i++) {
        file << buildCsvLine(branches[i]) << "\n";
    }

    file << "\n#Employees\n";
    for (size_t i = 0; i < employees.size(); i++) {
        file << buildCsvLine(employees[i]) << "\n";
    }

    file << "\n#Rentals\n";
    for (size_t i = 0; i < rentals.size(); i++) {
        file << buildCsvLine(rentals[i]) << "\n";
    }

    file << "\n#Payments\n";
    for (size_t i = 0; i < payments.size(); i++) {
        file << buildCsvLine(payments[i]) << "\n";
    }

    file << "\n#Penalties\n";
    for (size_t i = 0; i < penalties.size(); i++) {
        file << buildCsvLine(penalties[i]) << "\n";
    }

    file.close();
}

void displayCustomers() {
    if (customers.empty()) {
        cout << "No customers found.\n";
        return;
    }
    cout << "\nCustomer List:\n";
    cout << "ID\tName\t\tPhone\t\tEmail\n";
    cout << "------------------------------------------------\n";
    for (size_t i = 0; i < customers.size(); i++) {
        cout << customers[i].customerID << "\t"
             << customers[i].firstName << " " << customers[i].lastName << "\t"
             << customers[i].phone << "\t"
             << customers[i].email << "\n";
    }
}

void displayCars() {
    if (cars.empty()) {
        cout << "No cars found.\n";
        return;
    }
    cout << "\nCar List:\n";
    cout << "ID\tMake\tModel\tYear\tAvailable\n";
    cout << "----------------------------------------\n";
    for (size_t i = 0; i < cars.size(); i++) {
        cout << cars[i].carID << "\t"
             << cars[i].make << "\t"
             << cars[i].model << "\t"
             << cars[i].year << "\t"
             << (cars[i].isAvailable ? "Yes" : "No") << "\n";
    }
}

void displayPenalties() {
    if (penalties.empty()) {
        cout << "No penalties found.\n";
        return;
    }
    cout << "\nPenalty List:\n";
    cout << "ID\tRental ID\tAmount\tReason\n";
    cout << "----------------------------------------\n";
    for (size_t i = 0; i < penalties.size(); i++) {
        cout << penalties[i].penaltyID << "\t"
             << penalties[i].rentalID << "\t"
             << penalties[i].amount << "\t"
             << penalties[i].reason << "\n";
    }
}

void generateRentalReport() {
    if (rentals.empty()) {
        cout << "No rentals found.\n";
        return;
    }
    cout << "\nRental Report:\n";
    cout << "ID\tCustomer\tCar\tStart Date\tEnd Date\tReturned\n";
    cout << "--------------------------------------------------------\n";
    for (size_t i = 0; i < rentals.size(); i++) {
        cout << rentals[i].rentalID << "\t"
             << rentals[i].customerID << "\t"
             << rentals[i].carID << "\t"
             << rentals[i].startDate << "\t"
             << rentals[i].endDate << "\t"
             << (rentals[i].isReturned ? "Yes" : "No") << "\n";
    }
}

void displayAvailableCars() {
    bool found = false;
    cout << "\nAvailable Cars:\n";
    cout << "ID\tMake\tModel\tYear\n";
    cout << "------------------------\n";
    for (size_t i = 0; i < cars.size(); i++) {
        if (cars[i].isAvailable) {
            cout << cars[i].carID << "\t"
                 << cars[i].make << "\t"
                 << cars[i].model << "\t"
                 << cars[i].year << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No available cars found.\n";
    }
}

void displayBranches() {
    if (branches.empty()) {
        cout << "No branches found.\n";
        return;
    }
    cout << "\nBranch List:\n";
    cout << "ID\tName\t\tLocation\n";
    cout << "--------------------------------\n";
    for (size_t i = 0; i < branches.size(); i++) {
        cout << branches[i].branchID << "\t"
             << branches[i].branchName << "\t"
             << branches[i].location << "\n";
    }
}

void assignCarToBranch() {
    int carID = getValidatedInt("Enter car ID: ");
    int branchID = getValidatedInt("Enter branch ID: ");

    Car* car = findByID(cars, carID);
    if (!car) {
        cout << "Car not found.\n";
        return;
    }

    Branch* branch = findByID(branches, branchID);
    if (!branch) {
        cout << "Branch not found.\n";
        return;
    }

    car->branchID = branchID;
    cout << "Car assigned to branch successfully.\n";
}

void displayEmployees() {
    if (employees.empty()) {
        cout << "No employees found.\n";
        return;
    }
    cout << "\nEmployee List:\n";
    cout << "ID\tName\t\tPosition\tBranch\n";
    cout << "----------------------------------------\n";
    for (size_t i = 0; i < employees.size(); i++) {
        cout << employees[i].employeeID << "\t"
             << employees[i].firstName << " " << employees[i].lastName << "\t"
             << employees[i].position << "\t"
             << employees[i].branchID << "\n";
    }
}

void generateRevenueReport() {
    double totalRevenue = 0;
    for (size_t i = 0; i < payments.size(); i++) {
        totalRevenue += payments[i].amount;
    }
    cout << "\nRevenue Report:\n";
    cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << "\n";
}

void generatePenaltyReport() {
    double totalPenalties = 0;
    for (size_t i = 0; i < penalties.size(); i++) {
        totalPenalties += penalties[i].amount;
    }
    cout << "\nPenalty Report:\n";
    cout << "Total Penalties: $" << fixed << setprecision(2) << totalPenalties << "\n";
}

void generateRentalSummary() {
    int totalRentals = rentals.size();
    int activeRentals = 0;
    for (size_t i = 0; i < rentals.size(); i++) {
        if (!rentals[i].isReturned) {
            activeRentals++;
        }
    }
    cout << "\nRental Summary:\n";
    cout << "Total Rentals: " << totalRentals << "\n";
    cout << "Active Rentals: " << activeRentals << "\n";
    cout << "Completed Rentals: " << (totalRentals - activeRentals) << "\n";
}

void displayMenu() {
    cout << "\nCar Rental Management System\n";
    cout << "1. Add Customer\n";
    cout << "2. Add Car\n";
    cout << "3. Add Branch\n";
    cout << "4. Add Employee\n";
    cout << "5. Add Rental\n";
    cout << "6. Return Car\n";
    cout << "7. Add Payment\n";
    cout << "8. Add Penalty\n";
    cout << "9. Display Customers\n";
    cout << "10. Display Cars\n";
    cout << "11. Display Branches\n";
    cout << "12. Display Employees\n";
    cout << "13. Display Available Cars\n";
    cout << "14. Generate Rental Report\n";
    cout << "15. Generate Revenue Report\n";
    cout << "16. Generate Penalty Report\n";
    cout << "17. Generate Rental Summary\n";
    cout << "18. Assign Car to Branch\n";
    cout << "19. Save Data\n";
    cout << "20. Load Data\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        displayMenu();
        choice = getValidatedInt("");
        switch (choice) {
            case 1:
                // Add Customer
                break;
            case 2:
                // Add Car
                break;
            case 3:
                // Add Branch
                break;
            case 4:
                // Add Employee
                break;
            case 5:
                // Add Rental
                break;
            case 6:
                // Return Car
                break;
            case 7:
                // Add Payment
                break;
            case 8:
                // Add Penalty
                break;
            case 9:
                displayCustomers();
                break;
            case 10:
                displayCars();
                break;
            case 11:
                displayBranches();
                break;
            case 12:
                displayEmployees();
                break;
            case 13:
                displayAvailableCars();
                break;
            case 14:
                generateRentalReport();
                break;
            case 15:
                generateRevenueReport();
                break;
            case 16:
                generatePenaltyReport();
                break;
            case 17:
                generateRentalSummary();
                break;
            case 18:
                assignCarToBranch();
                break;
            case 19:
                saveData();
                break;
            case 20:
                loadData();
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
    return 0;
}