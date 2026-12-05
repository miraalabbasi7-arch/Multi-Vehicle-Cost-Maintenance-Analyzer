#include <iostream>
#include <iomanip>
#include <fstream>
#include "menu.h"
#include "vehicle.h"
#include "maintenance.h"
#include "expense.h"
#include "fuel.h"
#include "structures.h"

using namespace std;

extern Vehicle vehicles[MAX_VEHICLES];
extern FuelRecord fuelRecords[MAX_RECORDS];
extern MaintenanceRecord maintenanceRecords[MAX_RECORDS];

extern int vehicleCount;
extern int fuelRecordCount;
extern int maintenanceRecordCount;

void saveMaintenanceRecords() {
    ofstream maintFile("maintenance.txt");
    if (maintFile) {
        maintFile << maintenanceRecordCount << "\n";
        for (int i = 0; i < maintenanceRecordCount; i++) {
            maintFile << maintenanceRecords[i].vehicleID << "\n"
                << maintenanceRecords[i].date << "\n"
                << maintenanceRecords[i].maintenanceType << "\n"
                << maintenanceRecords[i].cost << "\n"
                << maintenanceRecords[i].odometer << "\n"
                << maintenanceRecords[i].interval << "\n";
        }
        maintFile.close();
    }
}

void loadMaintenanceRecords() {
    ifstream maintFile("maintenance.txt");
    if (maintFile) {
        maintFile >> maintenanceRecordCount;
        maintFile.ignore(1000, '\n');
        for (int i = 0; i < maintenanceRecordCount && i < MAX_RECORDS; i++) {
            maintFile >> maintenanceRecords[i].vehicleID;
            maintFile.ignore(1000, '\n');
            getline(maintFile, maintenanceRecords[i].date);
            getline(maintFile, maintenanceRecords[i].maintenanceType);
            maintFile >> maintenanceRecords[i].cost
                >> maintenanceRecords[i].odometer
                >> maintenanceRecords[i].interval;
            maintFile.ignore(1000, '\n');
        }
        maintFile.close();
    }
}

int menu() {
    double totalExpenses = 0.0;
    int choice = 0;
    int skippedFuelRecords = 0;

    loadVehiclesFromFile(vehicles, vehicleCount);
    fuelRecordCount = loadFuelRecords(fuelRecords, MAX_RECORDS, vehicles, vehicleCount, skippedFuelRecords);
    loadMaintenanceRecords();

    while (choice != 8) {
        totalExpenses = 0.0;
        for (int i = 0; i < fuelRecordCount; i++) {
            totalExpenses += (fuelRecords[i].litres * fuelRecords[i].pricePerLitre);
        }
        for (int i = 0; i < maintenanceRecordCount; i++) {
            totalExpenses += maintenanceRecords[i].cost;
        }

        cout << "\n+==========================================================================+\n"
            << "|                             VEHICLE ANALYZER                             |\n"
            << "|                       COST  *  FUEL  *  MAINTENANCE                      |\n"
            << "+==========================================================================+\n"
            << "|  REGISTERED VEHICLES: " << left << setw(15) << vehicleCount
            << "TOTAL EXPENSES: PKR " << setw(17) << fixed << setprecision(2) << totalExpenses << "|\n"
            << "+==========================================================================+\n"
            << "|                                MAIN MENU                                 |\n"
            << "+--------------------------------------------------------------------------+\n"
            << "|                                                                          |\n"
            << "|    [ 01 ]   Vehicle Profiles                                             |\n"
            << "|    [ 02 ]   Fuel Tracking                                                |\n"
            << "|    [ 03 ]   Fuel Efficiency Analysis                                     |\n"
            << "|    [ 04 ]   Maintenance Analyzer                                         |\n"
            << "|    [ 05 ]   Expense Analysis                                             |\n"
            << "|    [ 06 ]   Graphical Reports                                            |\n"
            << "|    [ 07 ]   Save / Load Data                                             |\n"
            << "|    [ 08 ]   Exit                                                         |\n"
            << "|                                                                          |\n"
            << "+==========================================================================+\n"
            << "Select an option (1-8): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "-> Invalid input! Please enter a number (1-8).\n";
            continue;
        }

        if (choice == 1) {
            vehicleMenu(vehicles, vehicleCount);
        }
        else if (choice == 2) {
            fuelTrackingMenu(vehicles, vehicleCount, fuelRecords, fuelRecordCount, MAX_RECORDS);
        }
        else if (choice == 3) {
            fuelEfficiencyMenu(vehicles, vehicleCount, fuelRecords, fuelRecordCount);
        }
        else if (choice == 4) {
            int sub = 0;
            while (sub != 6) {
                cout << "\n--- MAINTENANCE ANALYZER ---\n1. Add Record\n2. Display Records\n3. Next Maintenance\n4. Check Status\n5. Summary\n6. Back\nSelect (1-6): ";
                cin >> sub;
                if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }
                if (sub == 1) addMaintenanceRecord();
                else if (sub == 2) displayMaintenanceRecords();
                else if (sub == 3) calculateNextMaintenance();
                else if (sub == 4) checkMaintenanceStatus();
                else if (sub == 5) displayMaintenanceSummary();
            }
        }
        else if (choice == 5) {
            int sub = 0;
            while (sub != 5) {
                cout << "\n--- EXPENSE ANALYSIS ---\n1. Expense Summary\n2. Vehicle Expenses\n3. Compare Vehicles\n4. Highest Expense Vehicle\n5. Back\nSelect (1-5): ";
                cin >> sub;
                if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }
                if (sub == 1) displayExpenseSummary();
                else if (sub == 2) displayVehicleExpenses();
                else if (sub == 3) compareVehicleExpenses();
                else if (sub == 4) displayHighestExpenseVehicle();
            }
        }
        else if (choice == 6) {
            displayExpenseGraph();
        }
        else if (choice == 7) {
            saveVehiclesToFile(vehicles, vehicleCount);
            saveFuelRecords(fuelRecords, fuelRecordCount);
            saveMaintenanceRecords();
            cout << "-> All Vehicle, Fuel, and Maintenance data saved successfully!\n";
        }
        else if (choice == 8) {
            saveVehiclesToFile(vehicles, vehicleCount);
            saveFuelRecords(fuelRecords, fuelRecordCount);
            saveMaintenanceRecords();
            cout << "-> All data saved. Exiting...\n";
        }
        else {
            cout << "-> Invalid option! Choose 1 to 8.\n";
        }
    }

    return 0;
}