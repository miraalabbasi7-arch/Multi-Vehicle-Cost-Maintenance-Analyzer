#include <iostream>
#include "maintenance.h"
#include "charts.h"

using namespace std;

// Convert DD/MM/YYYY into a number that can be compared chronologically.
int maintenanceDateKey(const string& date)
{
    if (date.length() != 10 || date[2] != '/' || date[5] != '/')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 &&
            (date[i] < '0' || date[i] > '9'))
        {
            return 0;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 +
        (date[7] - '0') * 100 +
        (date[8] - '0') * 10 +
        (date[9] - '0');

    return year * 10000 + month * 100 + day;
}


void addMaintenanceRecord()
{
    if (maintenanceRecordCount >= MAX_RECORDS)
    {
        cout << "Maintenance record limit reached!\n";
        return;
    }

    if (vehicleCount == 0)
    {
        cout << "No registered vehicles available!\n";
        return;
    }

    cout << "\n--- REGISTERED VEHICLES ---\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        cout << i + 1 << ". "
            << vehicles[i].brand << " "
            << vehicles[i].model
            << " (ID: " << vehicles[i].vehicleID << ")\n";
    }

    int choice;

    cout << "\nSelect vehicle: ";
    cin >> choice;

    if (choice < 1 || choice > vehicleCount)
    {
        cout << "Invalid selection!\n";
        return;
    }

    int index = choice - 1;

    MaintenanceRecord& record =
        maintenanceRecords[maintenanceRecordCount];

    record.vehicleID = vehicles[index].vehicleID;

    int typeChoice;

    cout << "\n--- MAINTENANCE TYPE ---\n";
    cout << "1. Engine Oil Change\n";
    cout << "2. Oil Filter\n";
    cout << "3. Air Filter\n";
    cout << "4. Brake Inspection\n";
    cout << "5. General Service\n";

    cout << "Select maintenance type: ";
    cin >> typeChoice;

    switch (typeChoice)
    {
    case 1:
        record.maintenanceType = "Engine Oil Change";
        break;

    case 2:
        record.maintenanceType = "Oil Filter";
        break;

    case 3:
        record.maintenanceType = "Air Filter";
        break;

    case 4:
        record.maintenanceType = "Brake Inspection";
        break;

    case 5:
        record.maintenanceType = "General Service";
        break;

    default:
        cout << "Invalid maintenance type!\n";
        return;
    }

    // Enter actual maintenance date

    bool validDate = false;

    do
    {
        cout << "\nEnter actual service date (DD/MM/YYYY): ";
        cin >> record.date;

        validDate = true;

        // Check date length
        if (record.date.length() != 10)
        {
            validDate = false;
        }

        // Check slashes and numeric characters
        if (validDate)
        {
            if (record.date[2] != '/' || record.date[5] != '/')
            {
                validDate = false;
            }

            for (int i = 0; i < 10; i++)
            {
                if (i != 2 && i != 5)
                {
                    if (record.date[i] < '0' ||
                        record.date[i] > '9')
                    {
                        validDate = false;
                    }
                }
            }
        }

        if (validDate)
        {
            int day =
                (record.date[0] - '0') * 10 +
                (record.date[1] - '0');

            int month =
                (record.date[3] - '0') * 10 +
                (record.date[4] - '0');

            int year =
                (record.date[6] - '0') * 1000 +
                (record.date[7] - '0') * 100 +
                (record.date[8] - '0') * 10 +
                (record.date[9] - '0');

            int daysInMonth = 31;

            if (month == 4 || month == 6 ||
                month == 9 || month == 11)
            {
                daysInMonth = 30;
            }
            else if (month == 2)
            {
                daysInMonth = 28;

                // Check leap year
                if (year % 400 == 0 ||
                    (year % 4 == 0 && year % 100 != 0))
                {
                    daysInMonth = 29;
                }
            }

            if (year < 1 || month < 1 || month > 12 ||
                day < 1 || day > daysInMonth)
            {
                validDate = false;
            }
        }

        if (!validDate)
        {
            cout << "Invalid date! Please use DD/MM/YYYY format.\n";
        }

    } while (!validDate);


    // Enter the vehicle's actual current odometer reading
    double currentReading;

    cout << "\nEnter current vehicle odometer (km): ";
    cin >> currentReading;

    if (currentReading < vehicles[index].currentOdometer)
    {
        cout << "\nInvalid reading!\n";
        cout << "Current odometer cannot be less than the "
            << "previously recorded reading ("
            << vehicles[index].currentOdometer << " km).\n";
        return;
    }

    // Enter odometer reading at the time of this service
    cout << "\nEnter odometer reading at service (km): ";
    cin >> record.odometer;

    if (record.odometer < 0 || record.odometer > currentReading)
    {
        cout << "\nInvalid service odometer reading!\n";
        cout << "Service odometer must be between 0 and "
            << currentReading << " km.\n";
        return;
    }

    cout << "\nEnter recommended service interval (in km): ";
    cin >> record.interval;

    if (record.interval <= 0)
    {
        cout << "Invalid service interval!\n";
        return;
    }

    cout << "\nEnter maintenance cost (0 if unknown): ";
    cin >> record.cost;

    if (record.cost < 0)
    {
        cout << "Invalid cost!\n";
        return;
    }

    // Save the separately entered actual current odometer reading
    vehicles[index].currentOdometer = currentReading;

    maintenanceRecordCount++;

    cout << "\nMaintenance record added successfully!\n";
}



void displayMaintenanceRecords()
{
    if (maintenanceRecordCount == 0)
    {
        cout << "\nNo maintenance records available!\n";
        return;
    }

    cout << "\n";
    cout << "============================================\n";
    cout << "          MAINTENANCE HISTORY\n";
    cout << "============================================\n";

    for (int i = 0; i < maintenanceRecordCount; i++)
    {
        cout << "\nRecord #" << i + 1 << "\n";
        cout << "--------------------------------------------\n";

        // Find the vehicle details using its ID
        bool vehicleFound = false;

        for (int j = 0; j < vehicleCount; j++)
        {
            if (vehicles[j].vehicleID ==
                maintenanceRecords[i].vehicleID)
            {
                cout << "Vehicle: "
                    << vehicles[j].brand << " "
                    << vehicles[j].model << "\n";

                cout << "Vehicle ID: "
                    << vehicles[j].vehicleID << "\n";

                vehicleFound = true;
                break;
            }
        }

        if (!vehicleFound)
        {
            cout << "Vehicle ID: "
                << maintenanceRecords[i].vehicleID
                << " (Vehicle details unavailable)\n";
        }

        cout << "Maintenance Type: "
            << maintenanceRecords[i].maintenanceType << "\n";

        cout << "Service Date: "
            << maintenanceRecords[i].date << "\n";

        cout << "Odometer Reading: "
            << maintenanceRecords[i].odometer << " km\n";

        cout << "Service Interval: "
            << maintenanceRecords[i].interval << " km\n";

        if (maintenanceRecords[i].cost == 0)
        {
            cout << "Maintenance Cost: Not provided\n";
        }
        else
        {
            cout << "Maintenance Cost: "
                << maintenanceRecords[i].cost << "\n";
        }

        cout << "--------------------------------------------\n";
    }
}



void viewNextMaintenanceAndStatus()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    cout << "\n--- REGISTERED VEHICLES ---\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        cout << i + 1 << ". "
            << vehicles[i].brand << " "
            << vehicles[i].model
            << " (ID: " << vehicles[i].vehicleID << ")\n";
    }

    int choice;

    cout << "\nSelect vehicle: ";
    cin >> choice;

    if (choice < 1 || choice > vehicleCount)
    {
        cout << "Invalid selection!\n";
        return;
    }

    int index = choice - 1;
    int id = vehicles[index].vehicleID;

    if (maintenanceRecordCount == 0)
    {
        cout << "\nNo maintenance records available!\n";
        return;
    }

    cout << "\n====================================\n";
    cout << "  NEXT MAINTENANCE & SERVICE STATUS\n";
    cout << "====================================\n";

    bool recordFound = false;

    for (int i = maintenanceRecordCount - 1; i >= 0; i--)
    {
        if (maintenanceRecords[i].vehicleID != id)
            continue;

        // Find the newest service record by odometer reading,
        // not by entry order (older forgotten records may be added later).
        bool hasNewerRecord = false;

        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (j == i ||
                maintenanceRecords[j].vehicleID != id ||
                maintenanceRecords[j].maintenanceType !=
                maintenanceRecords[i].maintenanceType)
            {
                continue;
            }

            if (maintenanceRecords[j].odometer >
                maintenanceRecords[i].odometer ||
                (maintenanceRecords[j].odometer ==
                    maintenanceRecords[i].odometer &&
                    maintenanceDateKey(maintenanceRecords[j].date) >
                    maintenanceDateKey(maintenanceRecords[i].date)) ||
                (maintenanceRecords[j].odometer ==
                    maintenanceRecords[i].odometer &&
                    maintenanceDateKey(maintenanceRecords[j].date) ==
                    maintenanceDateKey(maintenanceRecords[i].date) &&
                    j > i))
            {
                hasNewerRecord = true;
                break;
            }
        }

        if (hasNewerRecord)
            continue;

        double nextDue =
            maintenanceRecords[i].odometer +
            maintenanceRecords[i].interval;

        double remaining =
            nextDue - vehicles[index].currentOdometer;

        cout << "\nMaintenance: "
            << maintenanceRecords[i].maintenanceType;

        cout << "\nLast Service At: "
            << maintenanceRecords[i].odometer << " km";

        cout << "\nService Interval: "
            << maintenanceRecords[i].interval << " km";

        cout << "\nNext Due At: "
            << nextDue << " km";

        cout << "\nCurrent Odometer: "
            << vehicles[index].currentOdometer << " km";

        cout << "\nRemaining Distance: "
            << remaining << " km";

        if (remaining <= 0)
            cout << "\nStatus: OVERDUE\n";
        else if (remaining <= 500)
            cout << "\nStatus: UPCOMING\n";
        else
            cout << "\nStatus: NORMAL\n";

        cout << "------------------------------------\n";

        recordFound = true;
    }

    if (!recordFound)
    {
        cout << "\nNo maintenance records found for this vehicle!\n";
    }
}



void displayMaintenanceSummary()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    cout << "\n--- REGISTERED VEHICLES ---\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        cout << i + 1 << ". "
            << vehicles[i].brand << " "
            << vehicles[i].model
            << " (ID: " << vehicles[i].vehicleID << ")\n";
    }

    int choice;

    cout << "\nSelect vehicle: ";
    cin >> choice;

    if (choice < 1 || choice > vehicleCount)
    {
        cout << "Invalid selection!\n";
        return;
    }

    int index = choice - 1;
    int id = vehicles[index].vehicleID;

    int normal = 0;
    int upcoming = 0;
    int overdue = 0;
    int total = 0;

    for (int i = maintenanceRecordCount - 1; i >= 0; i--)
    {
        if (maintenanceRecords[i].vehicleID != id)
            continue;

        // Find the newest service record by odometer reading,
        // not by entry order (older forgotten records may be added later).
        bool hasNewerRecord = false;

        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (j == i ||
                maintenanceRecords[j].vehicleID != id ||
                maintenanceRecords[j].maintenanceType !=
                maintenanceRecords[i].maintenanceType)
            {
                continue;
            }

            if (maintenanceRecords[j].odometer >
                maintenanceRecords[i].odometer ||
                (maintenanceRecords[j].odometer ==
                    maintenanceRecords[i].odometer &&
                    maintenanceDateKey(maintenanceRecords[j].date) >
                    maintenanceDateKey(maintenanceRecords[i].date)) ||
                (maintenanceRecords[j].odometer ==
                    maintenanceRecords[i].odometer &&
                    maintenanceDateKey(maintenanceRecords[j].date) ==
                    maintenanceDateKey(maintenanceRecords[i].date) &&
                    j > i))
            {
                hasNewerRecord = true;
                break;
            }
        }

        if (hasNewerRecord)
            continue;

        double nextDue =
            maintenanceRecords[i].odometer +
            maintenanceRecords[i].interval;

        double remaining =
            nextDue - vehicles[index].currentOdometer;

        if (remaining <= 0)
            overdue++;
        else if (remaining <= 500)
            upcoming++;
        else
            normal++;

        total++;
    }

    cout << "\n====================================\n";
    cout << "       MAINTENANCE SUMMARY\n";
    cout << "====================================\n";

    cout << "Vehicle: "
        << vehicles[index].brand << " "
        << vehicles[index].model << "\n";

    cout << "Total Maintenance Types: "
        << total << "\n";

    cout << "Normal Services: "
        << normal << "\n";

    cout << "Upcoming Services: "
        << upcoming << "\n";

    cout << "Overdue Services: "
        << overdue << "\n";

    cout << "====================================\n";
}

void displayMaintenanceGraph()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo vehicles available to display a graph.\n";
        return;
    }

    ChartData data;

    for (int i = 0; i < vehicleCount; i++)
    {
        double totalMaintenanceCost = 0.0;

        // Calculate maintenance expenses for each vehicle
        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (maintenanceRecords[j].vehicleID == vehicles[i].vehicleID &&
                maintenanceRecords[j].cost > 0)
            {
                totalMaintenanceCost += maintenanceRecords[j].cost;
            }
        }

        data.labels.push_back(vehicles[i].name);
        data.values.push_back(totalMaintenanceCost);
    }

    drawBarChart(
        "Maintenance Expenses Per Vehicle",
        data,
        "Vehicles",
        "Maintenance Expenses (PKR)"
    );
}