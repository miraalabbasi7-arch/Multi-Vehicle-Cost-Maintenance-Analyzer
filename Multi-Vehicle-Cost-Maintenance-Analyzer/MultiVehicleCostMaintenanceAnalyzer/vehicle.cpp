
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include "vehicle.h"

using namespace std;

void addVehicle(Vehicle* vehicles, int& vehicleCount)
{
    if (vehicleCount >= MAX_VEHICLES)
    {
        cout << "\n[Error] Maximum vehicle limit reached!\n";
        return;
    }

    Vehicle newV;

    cout << "\n--- Register New Vehicle ---\n";

    // 1. Vehicle Type
    while (true)
    {
        cout << "Enter Vehicle Type (Car/Motorcycle): ";
        getline(cin >> ws, newV.type);

        if (newV.type == "Car" || newV.type == "car")
        {
            newV.type = "Car";
            break;
        }
        else if (newV.type == "Motorcycle" ||
            newV.type == "motorcycle")
        {
            newV.type = "Motorcycle";
            break;
        }
        else
        {
            cout << "[Error] Only Car or Motorcycle is allowed!\n";
        }
    }

    // 2. Brand
    cout << "Enter Brand: ";
    getline(cin, newV.brand);

    // 3. Vehicle Company
    cout << "Enter Vehicle Company: ";
    getline(cin, newV.company);

    // 4. Vehicle ID
    cout << "Enter Vehicle ID (positive number): ";
    cin >> newV.vehicleID;

    if (cin.fail() || newV.vehicleID <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Invalid ID! Must be a positive number.\n";
        return;
    }

    // Check duplicate ID
    for (int i = 0; i < vehicleCount; i++)
    {
        if (vehicles[i].vehicleID == newV.vehicleID)
        {
            cout << "[Error] Vehicle ID already exists!\n";
            return;
        }
    }

    // 5. Vehicle Name
    cout << "Enter Vehicle Name (e.g. Civic): ";
    getline(cin >> ws, newV.name);

    // 6. Model Year
    cout << "Enter Model Year (e.g. 2022): ";
    getline(cin, newV.model);

    // 7. Current Odometer
    cout << "Enter Current Odometer (km): ";
    cin >> newV.currentOdometer;

    if (cin.fail() || newV.currentOdometer < 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Odometer reading cannot be negative!\n";
        return;
    }

    cin.ignore(1000, '\n');

    vehicles[vehicleCount] = newV;
    vehicleCount++;

    cout << "\n[Success] Vehicle added successfully!\n";
}


void viewAllVehicles(const Vehicle* vehicles, int vehicleCount)
{
    if (vehicleCount == 0)
    {
        cout << "\nNo vehicles registered yet.\n";
        return;
    }

    cout << "\n===============================================================================================\n";

    cout << left
        << setw(7) << "ID"
        << setw(14) << "Name"
        << setw(13) << "Brand"
        << setw(20) << "Company"
        << setw(10) << "Model"
        << setw(14) << "Type"
        << "Odometer (km)\n";

    cout << "===============================================================================================\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        cout << left
            << setw(7) << vehicles[i].vehicleID
            << setw(14) << vehicles[i].name
            << setw(13) << vehicles[i].brand
            << setw(20) << vehicles[i].company
            << setw(10) << vehicles[i].model
            << setw(14) << vehicles[i].type
            << vehicles[i].currentOdometer << "\n";
    }

    cout << "===============================================================================================\n";
}


void searchVehicleByID(const Vehicle* vehicles, int vehicleCount)
{
    if (vehicleCount == 0)
    {
        cout << "\nNo vehicles available to search.\n";
        return;
    }

    int searchID;

    cout << "\nEnter Vehicle ID to search: ";
    cin >> searchID;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Please enter a valid numeric ID.\n";
        return;
    }

    for (int i = 0; i < vehicleCount; i++)
    {
        if (vehicles[i].vehicleID == searchID)
        {
            cout << "\n--- Vehicle Found ---\n";

            cout << "ID: " << vehicles[i].vehicleID << "\n";
            cout << "Type: " << vehicles[i].type << "\n";
            cout << "Brand: " << vehicles[i].brand << "\n";
            cout << "Company: " << vehicles[i].company << "\n";
            cout << "Name: " << vehicles[i].name << "\n";
            cout << "Model: " << vehicles[i].model << "\n";
            cout << "Odometer: " << vehicles[i].currentOdometer << " km\n";

            return;
        }
    }

    cout << "[Not Found] No vehicle with ID " << searchID << ".\n";
}


// Save vehicle records
void saveVehiclesToFile(const Vehicle* vehicles, int vehicleCount)
{
    ofstream outFile("vehicles.txt");

    if (!outFile)
    {
        cout << "[Error] Unable to save vehicle data!\n";
        return;
    }

    // V2 identifies the new file format
    outFile << "V2\n";
    outFile << vehicleCount << "\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        outFile << vehicles[i].vehicleID << "\n"
            << vehicles[i].name << "\n"
            << vehicles[i].brand << "\n"
            << vehicles[i].company << "\n"
            << vehicles[i].model << "\n"
            << vehicles[i].type << "\n"
            << vehicles[i].currentOdometer << "\n";
    }

    outFile.close();
}


// Load vehicle records
void loadVehiclesFromFile(Vehicle* vehicles, int& vehicleCount)
{
    ifstream inFile("vehicles.txt");

    if (!inFile)
        return;

    string firstLine;
    getline(inFile, firstLine);

    bool newFormat = (firstLine == "V2");

    try
    {
        if (newFormat)
        {
            inFile >> vehicleCount;
            inFile.ignore(1000, '\n');
        }
        else
        {
            vehicleCount = stoi(firstLine);
        }
    }
    catch (...)
    {
        vehicleCount = 0;
        return;
    }

    if (vehicleCount < 0)
        vehicleCount = 0;

    if (vehicleCount > MAX_VEHICLES)
        vehicleCount = MAX_VEHICLES;

    for (int i = 0; i < vehicleCount; i++)
    {
        inFile >> vehicles[i].vehicleID;
        inFile.ignore(1000, '\n');

        getline(inFile, vehicles[i].name);
        getline(inFile, vehicles[i].brand);

        if (newFormat)
        {
            getline(inFile, vehicles[i].company);
        }
        else
        {
            vehicles[i].company = "";
        }

        getline(inFile, vehicles[i].model);
        getline(inFile, vehicles[i].type);

        inFile >> vehicles[i].currentOdometer;
        inFile.ignore(1000, '\n');

        if (!inFile)
        {
            vehicleCount = i;
            break;
        }
    }

    inFile.close();
}


// Vehicle Menu
void vehicleMenu(Vehicle* vehicles, int& vehicleCount)
{
    int subChoice = 0;

    while (subChoice != 4)
    {
        cout << "\n--- VEHICLE PROFILE MANAGEMENT ---\n";
        cout << "1. Add New Vehicle\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Search Vehicle by ID\n";
        cout << "4. Back to Main Menu\n";
        cout << "Select option (1-4): ";

        cin >> subChoice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "[Error] Please enter a number (1-4)!\n";
            continue;
        }

        if (subChoice == 1)
            addVehicle(vehicles, vehicleCount);

        else if (subChoice == 2)
            viewAllVehicles(vehicles, vehicleCount);

        else if (subChoice == 3)
            searchVehicleByID(vehicles, vehicleCount);

        else if (subChoice != 4)
            cout << "Invalid choice!\n";
    }
}
