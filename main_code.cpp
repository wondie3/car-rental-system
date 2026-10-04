// Car Rental Management System

#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip>
#include <sstream> // For stringstream
#include <vector>
#include <algorithm> // For sort() in sortCar()
#include <conio.h>   // For password masking
#include <cstdio>    // For rename() and remove()
using namespace std;

struct Car
{
    int carID;
    string carName;
    string brand;
    float rentPerDay;
    int available;
};

struct Customer
{
    string name;
    string phone;
    int rentedCarID;
    int days;
    float totalBill;
};

int nextCarID = 0;


void adminOrUserMenu();
void adminMenu();
void userMenu();

void initializeID(); // A helper function to increment ID

// For the Rental/Admin
void addCar();
void displayCars(); // Customers too can use it
void updateCar();
void deleteCar();
void returnCar();   // Makes sense to use it here since Admin would need to check the car first
                    // before updating its availability
void viewRentals(); // To see rented cars
bool isAdminAuthenticated();

// For the Customer/User
void rentCar();
void processRental(int); // To rent right from search (i.e., it's a helper function searchCar())
void searchCar();
void sortCars();

// Helper functions to sortCar()
bool compareLowToHigh(const Car &, const Car &);
bool compareHighToLow(const Car &, const Car &);

int main()
{
    initializeID();
    int userTypeChoice;

    while (true)
    {
        adminOrUserMenu();
        if (!(cin >> userTypeChoice))
            break;

        if (userTypeChoice == 1)
        { // Admin sub-menu
            if (isAdminAuthenticated())
            {
                bool inAdmin = true;
                while (inAdmin)
                { // Stay in this sub-menu until logout
                    adminMenu();
                    int adminChoice;
                    cin >> adminChoice;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch (adminChoice)
                    {
                    case 1:
                        addCar();
                        break;
                    case 2:
                        displayCars();
                        break;
                    case 3:
                        updateCar();
                        break;
                    case 4:
                        deleteCar();
                        break;
                    case 5:
                        returnCar();
                        break;
                    case 6:
                        viewRentals();
                        break;
                    case 7:
                        inAdmin = false;
                        break; // Log out to main screen
                    default:
                        cout << "Invalid option." << endl;
                        break;
                    }
                }
            }
        }
        else if (userTypeChoice == 2)
        { // Customer sub-menu
            bool inCust = true;
            while (inCust)
            { // Stay in this sub-menu until logout
                userMenu();
                int custChoice;
                cin >> custChoice;

                switch (custChoice)
                {
                case 1:
                    displayCars();
                    break;
                case 2:
                    searchCar();
                    break; // Search then rent
                case 3:
                    rentCar();
                    break; // Browse all available cars, then rent
                case 4:
                    sortCars();
                    break;
                case 5:
                    inCust = false;
                    break; // Log out
                default:
                    cout << "Invalid option." << endl;
                    break;
                }
            }
        }
        else if (userTypeChoice == 3)
        {
            break; // Exit program
        }
    }
    return 0;
}

void adminOrUserMenu()
{
    cout << "\nWho is using this?\n";
    cout << "1. Admin/Rental\n";
    cout << "2. Customer\n";
    cout << "3. Exit\n";
    cout << "Choose an option: ";
}

void adminMenu()
{
    cout << "\n1. Add Car\n";
    cout << "2. Display Cars\n";
    cout << "3. Update Car\n";
    cout << "4. Delete Car\n";
    cout << "5. Return Car\n";
    cout << "6. View rentals\n";
    cout << "7. Back to Main Menu:\n";
    cout << "Choose an option: ";
}

void userMenu()
{
    cout << "\n1. Display Cars\n";
    cout << "2. Search Car\n";
    cout << "3. Rent Car (Quick ID)\n";
    cout << "4. Sort Cars By Price\n";
    cout << "5. Back to Main Menu:\n";
    cout << "Choose an option: ";
}

void initializeID()
{
    ifstream file("cars.csv");
    string line;
    int count = 0;

    if (file.is_open())
    {
        getline(file, line); // Skip the header row
        while (getline(file, line))
        {
            count++; // Every time we find a car, add 1 to the count
        }
        file.close();
    }
    nextCarID = count; // Set our global variable to the number of cars found
}

void addCar()
{
    string carListFilename = "cars.csv";
    bool needsHeader = false;
    ifstream checkFile(carListFilename);
    if (checkFile.peek() == ifstream::traits_type::eof())
    {
        needsHeader = true;
    }
    checkFile.close();

    nextCarID++;
    Car c;
    c.carID = nextCarID;

    cout << "Enter Car Name: ";
    getline(cin, c.carName);
    cout << "Enter Brand: ";
    getline(cin, c.brand);
    cout << "Enter Rent per Day: ";
    cin >> c.rentPerDay;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    c.available = 1;

    ofstream outCarFile(carListFilename, ios::app);
    if (outCarFile.is_open())
    {
        if (needsHeader)
        {
            outCarFile << "ID,CarName,Brand,RentPerDay,Available" << endl;
        }

        outCarFile << setfill('0') << setw(3) << c.carID << ","
                   << c.carName << ","
                   << c.brand << ","
                   << c.rentPerDay << ","
                   << c.available << endl;

        outCarFile.close();
        cout << "\n[SUCCESS] Car added and saved to file!" << endl;
    }
    else
    {
        cout << "\n[ERROR] Could not open file for writing." << endl;
    }
}

void displayCars()
{
    ifstream carDisplayFile("cars.csv");
    string line;

    if (!carDisplayFile.is_open())
    {
        cout << "Error: Could not open database!" << endl;
        return;
    }

    // Print available cars in a table format
    cout << "\n"
         << setfill('=') << setw(60) << "" << endl;
    cout << setfill(' ') << left
         << setw(6) << "ID"
         << setw(15) << "Model"
         << setw(15) << "Brand"
         << setw(12) << "Price/Day"
         << "Status" << endl;
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;

    getline(carDisplayFile, line); // So that while loop below starts at the second line/row
                                   // Below the header

    // Read the rest of the data
    while (getline(carDisplayFile, line))
    {
        stringstream ss(line);
        string id, name, brand, price, available;

        // Split the line by commas
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, price, ',');
        getline(ss, available, ',');

        if (available == "1")
        {
            cout << left
                 << setw(6) << id
                 << setw(15) << name
                 << setw(15) << brand
                 << "$" << setw(11) << price
                 << "Available" << endl;
        }
    }
    cout << setfill('=') << setw(60) << "" << setfill(' ') << endl
         << endl;
    carDisplayFile.close();
}

void updateCar()
{
    ifstream origFile("cars.csv");
    ofstream tempFile("temp.csv");

    if (!origFile || !tempFile)
    {
        cout << "[ERROR] Could not open database." << endl;
        return;
    }

    int targetID;
    cout << "Enter the Car ID to update: ";
    cin >> targetID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string line;
    bool found = false;

    // Copy header
    if (getline(origFile, line))
    {
        tempFile << line << endl;
    }

    // Process records
    while (getline(origFile, line))
    {
        // Skip empty lines or carriage returns (Carriage return = the Enter key on the keyboard)
        if (line.empty() || line[0] == '\r')
            continue;

        stringstream ss(line);
        string idStr, name, brand, priceStr, avail;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, priceStr, ',');
        getline(ss, avail, ','); // Capture current availability

        // Clean up hidden \r from the last column if necessary
        if (!avail.empty() && avail.back() == '\r')
            avail.pop_back();

        if (stoi(idStr) == targetID)
        {
            found = true;

            cout << "\n>>> CURRENT DETAILS <<<" << endl;
            cout << "Model: " << name << endl;
            cout << "Brand: " << brand << endl;
            cout << "Price: $" << priceStr << endl;
            cout << "------------------------" << endl;

            cout << "\n--- Updating Car ID: " << idStr << " ---" << endl;

            cout << "New Model Name (Enter to skip): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty())
                name = newName;

            cout << "New Brand (Enter to skip): ";
            string newBrand;
            getline(cin, newBrand);
            if (!newBrand.empty())
                brand = newBrand;

            cout << "New Rent per Day: ";
            float newPrice;
            cin >> newPrice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer again

            // Write updated data back
            tempFile << setfill('0') << setw(3) << stoi(idStr) << ","
                     << name << "," << brand << "," << newPrice << "," << avail << endl;

            cout << "[SUCCESS] Car updated locally!" << endl;
        }
        else
        {
            // If it's not the target car, copy the original line exactly
            tempFile << line << endl;
        }
    }

    origFile.close();
    tempFile.close();

    // File swap
    if (found)
    {
        remove("cars.csv");
        rename("temp.csv", "cars.csv");
        cout << "[FINAL] Database updated successfully." << endl;
    }
    else
    {
        remove("temp.csv");
        cout << "[ERROR] Car ID " << targetID << " not found." << endl;
    }
}

void deleteCar()
{
    ifstream origFile("cars.csv");
    ofstream tempFile("temp.csv");

    if (!origFile || !tempFile)
    {
        cout << "[ERROR] Could not open database files." << endl;
        return;
    }

    int targetID;
    bool found = false;
    string line;

    cout << "Enter the Car ID you wish to DELETE: ";
    if (!(cin >> targetID))
    {
        cout << "[ERROR] Invalid ID format." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Handle the header
    if (getline(origFile, line))
    {
        tempFile << line << endl;
    }

    // Process Data
    while (getline(origFile, line))
    {
        stringstream ss(line);
        string idStr;
        getline(ss, idStr, ','); // Extract just the ID

        // Convert string ID from file to integer
        int currentID = stoi(idStr);

        if (currentID == targetID)
        {
            found = true;
            // We don't write this line to outFile, so it is "deleted"
            cout << "[SUCCESS] Car ID " << targetID << " has been removed from the queue." << endl;
        }
        else
        {
            // Write every other car back to the temp file
            tempFile << line << endl;
        }
    }

    origFile.close();
    tempFile.close();

    // Swap 'temp.csv' in for 'cars.csv'
    if (found)
    {
        remove("cars.csv");
        rename("temp.csv", "cars.csv");
    }
    else
    {
        remove("temp.csv");
        cout << "[ERROR] Car ID " << targetID << " not found." << endl;
    }
}

void rentCar()
{
    ifstream origFile("cars.csv");
    ofstream tempFile("temp.csv");

    if (!origFile || !tempFile)
    {
        cout << "[ERROR] Could not access database." << endl;
        return;
    }

    int targetID;
    bool found = false;
    string line;

    cout << "\n--- Rent a Car ---" << endl;
    cout << "Enter Car ID: ";
    cin >> targetID;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (getline(origFile, line))
        tempFile << line << endl; // Copy header

    while (getline(origFile, line))
    {
        stringstream ss(line);
        string idStr, name, brand, priceStr, availStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, priceStr, ',');
        getline(ss, availStr, ',');

        if (stoi(idStr) == targetID)
        {
            found = true;
            if (availStr == "1")
            {
                Customer cust;
                cust.rentedCarID = targetID;

                // Gather info
                cout << "Car found: " << name << " [" << brand << "]" << endl;
                cout << "Enter Customer Name: ";
                getline(cin, cust.name);
                cout << "Enter Phone Number: ";
                getline(cin, cust.phone);
                cout << "Enter Rental Days: ";
                cin >> cust.days;

                cust.totalBill = stof(priceStr) * cust.days;

                // Check if 'rentals.csv' has a header
                string rentalFilename = "rentals.csv";
                bool needsHeader = false;
                ifstream checkFile(rentalFilename);
                if (checkFile.peek() == ifstream::traits_type::eof())
                    needsHeader = true;
                checkFile.close();

                // If there's no header
                ofstream rentalFile(rentalFilename, ios::app);
                if (rentalFile.is_open())
                {
                    if (needsHeader)
                        rentalFile << "CustomerName,Phone,CarID,Days,TotalBill" << endl;
                    rentalFile << cust.name << "," << cust.phone << "," << targetID << ","
                               << cust.days << "," << cust.totalBill << endl;
                    rentalFile.close();
                }

                // Update the availability of the car from 1 to 0 since it's rented
                tempFile << idStr << "," << name << "," << brand << "," << priceStr << ",0" << endl;

                cout << "\n[SUCCESS] Total Bill: $" << fixed << setprecision(2) << cust.totalBill << endl;
                cout << "Rental processed successfully!" << endl;
            }
            else
            {
                cout << "\n[!] Sorry, this car is already rented out." << endl;
                tempFile << line << endl;
            }
        }
        else
        {
            tempFile << line << endl;
        }
    }

    origFile.close();
    tempFile.close();

    if (found)
    {
        remove("cars.csv");
        rename("temp.csv", "cars.csv");
    }
    else
    {
        remove("temp.csv");
        cout << "\n[ERROR] Car ID not found in system." << endl;
    }
}

void returnCar()
{
    ifstream origFile("cars.csv");
    ofstream tempFile("temp.csv");

    if (!origFile || !tempFile)
    {
        cout << "[ERROR] Could not open database!" << endl;
        return;
    }

    int targetID;
    bool found = false;
    string line;

    cout << "\n--- Return a Car ---" << endl;
    cout << "Enter Car ID to Return: ";
    cin >> targetID;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Handle Header
    if (getline(origFile, line))
    {
        tempFile << line << endl;
    }

    // Search and update
    while (getline(origFile, line))
    {
        stringstream ss(line);
        string idStr, name, brand, price, avail;

        // Split the CSV line by comma
        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, price, ',');
        getline(ss, avail, ',');

        if (stoi(idStr) == targetID)
        {
            found = true;
            if (avail == "0")
            {
                // Change status back to 1 (Available)
                tempFile << idStr << "," << name << "," << brand << "," << price << ",1" << endl;
                cout << "\n[SUCCESS] " << name << " (" << brand << ") has been returned." << endl;
                cout << "The car is now available for new customers." << endl;
            }
            else
            {
                // Car was already available
                cout << "\n[!] This car (ID: " << targetID << ") is already marked as available." << endl;
                tempFile << line << endl;
            }
        }
        else
        {
            // Not the car we are looking for, just copy it
            tempFile << line << endl;
        }
    }

    origFile.close();
    tempFile.close();

    // 3. Finalize File Swap
    if (found)
    {
        remove("cars.csv");
        rename("temp.csv", "cars.csv");
    }
    else
    {
        remove("temp.csv");
        cout << "\n[ERROR] Car ID " << targetID << " was not found in our records." << endl;
    }
}

void searchCar()
{
    ifstream file("cars.csv");
    string keyword, line;
    vector<int> foundIDs; // To map search results to real Car IDs
    int searchCount = 1;

    cout << "\n--- Search for a Car ---" << endl;
    cout << "Enter Brand or Model Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, keyword);

    // Convert keyword to lowercase (optional, for better matching)
    for (auto &c : keyword)
        c = tolower(c);

    cout << "\nResults for '" << keyword << "':" << endl;
    cout << left << setw(5) << "No." << setw(15) << "Model" << setw(15) << "Brand" << "Price/Day" << endl;
    cout << "--------------------------------------------" << endl;

    getline(file, line); // Skip header
    while (getline(file, line))
    {
        stringstream ss(line);
        string id, name, brand, price, avail;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, price, ',');
        getline(ss, avail, ',');

        // Prepare strings for comparison
        string lowerName = name;
        string lowerBrand = brand;
        for (auto &c : lowerName)
            c = tolower(c);
        for (auto &c : lowerBrand)
            c = tolower(c);

        // Check if keyword is in name or brand AND car is available
        if ((lowerName.find(keyword) != string::npos || lowerBrand.find(keyword) != string::npos) && avail == "1")
        {
            cout << left << setw(5) << searchCount
                 << setw(15) << name
                 << setw(15) << brand
                 << "$" << price << endl;

            foundIDs.push_back(stoi(id));
            searchCount++;
        }
    }
    file.close();

    if (foundIDs.empty())
    {
        cout << "No available cars found matching '" << keyword << "'." << endl;
        return;
    }

    // Customer convenience: Rent directly from search results
    cout << "\nWould you like to rent one of these? (Enter No. or 0 to go back): ";
    int choice;
    cin >> choice;

    if (choice > 0 && choice <= foundIDs.size())
    {
        int targetID = foundIDs[choice - 1];
        // Now call a helper function to process the rental
        processRental(targetID);
    }
}

void processRental(int targetID)
{
    ifstream origFile("cars.csv");
    ofstream tempFile("temp.csv");

    if (!origFile || !tempFile)
    {
        cout << "[ERROR] Could not access database." << endl;
        return;
    }

    string line;
    bool success = false;

    // Copy header
    if (getline(origFile, line))
        tempFile << line << endl;

    while (getline(origFile, line))
    {
        stringstream ss(line);
        string idStr, name, brand, priceStr, availStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, priceStr, ',');
        getline(ss, availStr, ',');

        if (stoi(idStr) == targetID)
        {
            Customer cust;
            cust.rentedCarID = targetID;

            // Gather customer info
            cout << "\n--- Finalizing Rental for: " << name << " ---" << endl;
            cout << "Enter Customer Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
            getline(cin, cust.name);
            cout << "Enter Phone Number: ";
            getline(cin, cust.phone);
            cout << "Enter Rental Days: ";
            cin >> cust.days;

            cust.totalBill = stof(priceStr) * cust.days;

            // Update 'rentals.csv' (with header check)
            string rFile = "rentals.csv";
            ifstream checkR(rFile);
            bool needsHeader = (checkR.peek() == ifstream::traits_type::eof());
            checkR.close();

            ofstream rentalOut(rFile, ios::app);
            if (needsHeader)
                rentalOut << "CustomerName,Phone,CarID,Days,TotalBill" << endl;
            rentalOut << cust.name << "," << cust.phone << "," << targetID << ","
                      << cust.days << "," << cust.totalBill << endl;
            rentalOut.close();

            // Write updated status to temp file
            tempFile << idStr << "," << name << "," << brand << "," << priceStr << ",0" << endl;

            cout << "\n[SUCCESS] Total Bill: $" << fixed << setprecision(2) << cust.totalBill << endl;
            cout << "Transaction Complete!" << endl;
            success = true;
        }
        else
        {
            tempFile << line << endl;
        }
    }

    origFile.close();
    tempFile.close();

    remove("cars.csv");
    rename("temp.csv", "cars.csv");
}

void viewRentals()
{
    ifstream file("rentals.csv");
    string line;

    if (!file.is_open())
    {
        cout << "\n[!] No rental records found yet." << endl;
        return;
    }

    cout << "\n======================== CURRENT RENTALS ========================\n";
    cout << left << setw(20) << "Customer" << setw(15) << "Phone"
         << setw(10) << "CarID" << setw(8) << "Days" << "Total Bill" << endl;
    cout << "-----------------------------------------------------------------\n";

    getline(file, line);

    while (getline(file, line))
    {
        if (line.empty() || line[0] == '\r')
            continue;

        stringstream ss(line);
        string name, phone, idStr, days, bill;

        getline(ss, name, ',');
        getline(ss, phone, ',');
        getline(ss, idStr, ',');
        getline(ss, days, ',');
        getline(ss, bill, ',');

        if (!bill.empty() && bill.back() == '\r')
            bill.pop_back();

        int idInt = stoi(idStr);

        cout << left << setw(20) << name.substr(0, 19)
             << setw(15) << phone;

        // ID in triple format
        cout << right << setfill('0') << setw(3) << idInt << setfill(' ') << "       ";

        cout << left << setw(8) << days << "$" << bill << endl;
    }
    file.close();
    cout << "=================================================================\n";
}

bool isAdminAuthenticated()
{
    string username;
    const string CORRECT_USER = "admin";
    const string CORRECT_PASS = "password";
    int attempts = 0;

    while (attempts < 3)
    {
        string password = ""; // Reset password string for each attempt
        char ch;

        cout << "\n--- Admin Login ---" << endl;
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";

        // Masking Logic:
        // _getch() reads a key press without displaying it on screen
        while ((ch = _getch()) != '\r') // '\r' is the Enter key
        {
            if (ch == '\b') // Handle Backspace
            {
                if (password.length() > 0)
                {
                    password.pop_back();
                    cout << "\b \b"; // Erase the asterisk from console
                }
            }
            else
            {
                password += ch;
                cout << '*'; // Show asterisk instead of the character
            }
        }
        cout << endl; // Move to next line after Enter

        if (username == CORRECT_USER && password == CORRECT_PASS)
        {
            cout << "\n[SUCCESS] Login granted." << endl;
            return true;
        }
        else
        {
            attempts++;
            cout << "[ERROR] Invalid credentials. (" << 3 - attempts << " attempts left)" << endl;
        }
    }
    return false;
}

bool compareLowToHigh(const Car &a, const Car &b)
{
    return a.rentPerDay < b.rentPerDay;
}

bool compareHighToLow(const Car &a, const Car &b)
{
    return a.rentPerDay > b.rentPerDay;
}

void sortCars()
{
    ifstream file("cars.csv");
    string line;
    vector<Car> carList;

    if (!file.is_open())
    {
        cout << "[ERROR] Could not open database." << endl;
        return;
    }

    getline(file, line); // Skip header
    while (getline(file, line))
    {
        stringstream ss(line);
        string id, name, brand, price, avail;
        Car temp;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, brand, ',');
        getline(ss, price, ',');
        getline(ss, avail, ',');

        temp.carID = stoi(id);
        temp.carName = name;
        temp.brand = brand;
        temp.rentPerDay = stof(price);
        temp.available = stoi(avail);

        carList.push_back(temp);
    }
    file.close();

    int choice;
    cout << "\nSort by Price:\n1. Low to High\n2. High to Low\nSelect: ";
    cin >> choice;

    if (choice == 1)
    {
        sort(carList.begin(), carList.end(), compareLowToHigh);
    }
    else
    {
        sort(carList.begin(), carList.end(), compareHighToLow);
    }

    // Display the sorted results with a selection number
    cout << "\n--- Sorted Results ---" << endl;
    cout << left << setw(5) << "No." << setw(15) << "Model" << setw(15) << "Brand" << "Price/Day" << endl;
    cout << "----------------------------------------------------" << endl;

    vector<int> sortedIDs;
    int displayCount = 1;

    for (const auto &car : carList)
    {
        if (car.available == 1)
        { // Only show available cars for renting
            cout << left << setw(5) << displayCount
                 << setw(15) << car.carName
                 << setw(15) << car.brand
                 << "$" << fixed << setprecision(2) << car.rentPerDay << endl;

            sortedIDs.push_back(car.carID);
            displayCount++;
        }
    }

    if (sortedIDs.empty())
    {
        cout << "No cars available to display." << endl;
        return;
    }

    cout << "\nWould you like to rent one of these? (Enter No. or 0 to go back): ";
    int rentChoice;
    cin >> rentChoice;

    if (rentChoice > 0 && rentChoice <= sortedIDs.size())
    {
        processRental(sortedIDs[rentChoice - 1]);
    }
}