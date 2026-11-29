
#include <iostream>
#include "expense.h"

using namespace std;

void displayExpenseSummary()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    double totalFuelExpense = 0;
    double totalMaintenanceExpense = 0;
    int unknownMaintenanceCount = 0;

    // Calculate total fuel expenses
    for (int i = 0; i < fuelRecordCount; i++)
    {
        totalFuelExpense +=
            fuelRecords[i].litres *
            fuelRecords[i].pricePerLitre;
    }

    // Calculate total maintenance expenses
    for (int i = 0; i < maintenanceRecordCount; i++)
    {
        if (maintenanceRecords[i].cost == 0)
        {
            unknownMaintenanceCount++;
        }
        else
        {
            totalMaintenanceExpense +=
                maintenanceRecords[i].cost;
        }
    }

    double totalExpense =
        totalFuelExpense + totalMaintenanceExpense;

    cout << "\n";
    cout << "============================================\n";
    cout << "             EXPENSE ANALYZER\n";
    cout << "============================================\n";

    cout << "\nTOTAL FUEL EXPENSE: Rs. "
        << totalFuelExpense << "\n";

    cout << "TOTAL MAINTENANCE EXPENSE: Rs. "
        << totalMaintenanceExpense << "\n";
    cout << "Unknown Maintenance Costs: "
        << unknownMaintenanceCount << "\n";

    cout << "--------------------------------------------\n";

    cout << "TOTAL VEHICLE EXPENSE: Rs. "
        << totalExpense << "\n";

    cout << "============================================\n";
}




void displayVehicleExpenses()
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

    double fuelExpense = 0;
    double maintenanceExpense = 0;
    int unknownMaintenanceCount = 0;

    // Calculate fuel expense for selected vehicle
    for (int i = 0; i < fuelRecordCount; i++)
    {
        if (fuelRecords[i].vehicleID == id)
        {
            fuelExpense +=
                fuelRecords[i].litres *
                fuelRecords[i].pricePerLitre;
        }
    }

    // Calculate maintenance expense for selected vehicle
    for (int i = 0; i < maintenanceRecordCount; i++)
    {
        if (maintenanceRecords[i].vehicleID == id)
        {
            if (maintenanceRecords[i].cost == 0)
            {
                unknownMaintenanceCount++;
            }
            else
            {
                maintenanceExpense +=
                    maintenanceRecords[i].cost;
            }
        }
    }

    double totalExpense = fuelExpense + maintenanceExpense;

    cout << "\n";
    cout << "============================================\n";
    cout << "          VEHICLE EXPENSE REPORT\n";
    cout << "============================================\n";

    cout << "Vehicle: "
        << vehicles[index].brand << " "
        << vehicles[index].model << "\n";

    cout << "Vehicle ID: " << id << "\n";

    cout << "--------------------------------------------\n";

    cout << "Fuel Expense: Rs. "
        << fuelExpense << "\n";

    cout << "Maintenance Expense: Rs. "
        << maintenanceExpense << "\n";
    cout << "Unknown Maintenance Costs: "
        << unknownMaintenanceCount << "\n";

    cout << "--------------------------------------------\n";

    cout << "Total Expense: Rs. "
        << totalExpense << "\n";

    cout << "============================================\n";
}




void compareVehicleExpenses()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    cout << "\n";
    cout << "====================================================\n";
    cout << "              VEHICLE EXPENSE COMPARISON\n";
    cout << "====================================================\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        double fuelExpense = 0;
        double maintenanceExpense = 0;
        int unknownMaintenanceCount = 0;

        int id = vehicles[i].vehicleID;

        // Calculate fuel expenses
        for (int j = 0; j < fuelRecordCount; j++)
        {
            if (fuelRecords[j].vehicleID == id)
            {
                fuelExpense +=
                    fuelRecords[j].litres *
                    fuelRecords[j].pricePerLitre;
            }
        }

        // Calculate maintenance expenses
        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (maintenanceRecords[j].vehicleID == id)
            {
                if (maintenanceRecords[j].cost == 0)
                {
                    unknownMaintenanceCount++;
                }
                else
                {
                    maintenanceExpense +=
                        maintenanceRecords[j].cost;
                }
            }
        }

        double totalExpense =
            fuelExpense + maintenanceExpense;

        cout << "\nVehicle: "
            << vehicles[i].brand << " "
            << vehicles[i].model << "\n";

        cout << "Vehicle ID: " << id << "\n";

        cout << "Fuel Expense: Rs. "
            << fuelExpense << "\n";

        cout << "Maintenance Expense: Rs. "
            << maintenanceExpense << "\n";
        cout << "Unknown Maintenance Costs: "
            << unknownMaintenanceCount << "\n";

        cout << "Total Expense: Rs. "
            << totalExpense << "\n";

        cout << "----------------------------------------------------\n";
    }

    cout << "====================================================\n";
}





void displayHighestExpenseVehicle()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    double highestExpense = -1;
    int highestIndex = 0;
    int highestUnknownCount = 0;

    for (int i = 0; i < vehicleCount; i++)
    {
        double fuelExpense = 0;
        double maintenanceExpense = 0;
        int unknownMaintenanceCount = 0;

        int id = vehicles[i].vehicleID;

        // Calculate fuel expenses
        for (int j = 0; j < fuelRecordCount; j++)
        {
            if (fuelRecords[j].vehicleID == id)
            {
                fuelExpense +=
                    fuelRecords[j].litres *
                    fuelRecords[j].pricePerLitre;
            }
        }

        // Calculate maintenance expenses
        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (maintenanceRecords[j].vehicleID == id)
            {
                if (maintenanceRecords[j].cost == 0)
                {
                    unknownMaintenanceCount++;
                }
                else
                {
                    maintenanceExpense +=
                        maintenanceRecords[j].cost;
                }
            }
        }

        double totalExpense =
            fuelExpense + maintenanceExpense;

        if (totalExpense > highestExpense)
        {
            highestExpense = totalExpense;
            highestIndex = i;
            highestUnknownCount = unknownMaintenanceCount;
        }
    }

    cout << "\n";
    cout << "============================================\n";
    cout << "          HIGHEST EXPENSE VEHICLE\n";
    cout << "============================================\n";

    cout << "Vehicle: "
        << vehicles[highestIndex].brand << " "
        << vehicles[highestIndex].model << "\n";

    cout << "Vehicle ID: "
        << vehicles[highestIndex].vehicleID << "\n";

    cout << "Recorded Expenses: Rs. "
        << highestExpense << "\n";

    cout << "Unknown Maintenance Costs: "
        << highestUnknownCount << "\n";

    cout << "\nNote: Comparison is based on recorded costs.\n";

    cout << "============================================\n";
}



void displayExpenseGraph()
{
    if (vehicleCount == 0)
    {
        cout << "\nNo registered vehicles available!\n";
        return;
    }

    double highestExpense = 0;

    // Find the highest recorded expense
    for (int i = 0; i < vehicleCount; i++)
    {
        double fuelExpense = 0;
        double maintenanceExpense = 0;

        int id = vehicles[i].vehicleID;

        for (int j = 0; j < fuelRecordCount; j++)
        {
            if (fuelRecords[j].vehicleID == id)
            {
                fuelExpense +=
                    fuelRecords[j].litres *
                    fuelRecords[j].pricePerLitre;
            }
        }

        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (maintenanceRecords[j].vehicleID == id &&
                maintenanceRecords[j].cost > 0)
            {
                maintenanceExpense +=
                    maintenanceRecords[j].cost;
            }
        }

        double totalExpense =
            fuelExpense + maintenanceExpense;

        if (totalExpense > highestExpense)
        {
            highestExpense = totalExpense;
        }
    }

    cout << "\n";
    cout << "============================================\n";
    cout << "       RECORDED VEHICLE EXPENSE GRAPH\n";
    cout << "============================================\n";

    // Display expense bars
    for (int i = 0; i < vehicleCount; i++)
    {
        double fuelExpense = 0;
        double maintenanceExpense = 0;
        int unknownMaintenanceCount = 0;

        int id = vehicles[i].vehicleID;

        for (int j = 0; j < fuelRecordCount; j++)
        {
            if (fuelRecords[j].vehicleID == id)
            {
                fuelExpense +=
                    fuelRecords[j].litres *
                    fuelRecords[j].pricePerLitre;
            }
        }

        for (int j = 0; j < maintenanceRecordCount; j++)
        {
            if (maintenanceRecords[j].vehicleID == id)
            {
                if (maintenanceRecords[j].cost == 0)
                {
                    unknownMaintenanceCount++;
                }
                else
                {
                    maintenanceExpense +=
                        maintenanceRecords[j].cost;
                }
            }
        }

        double totalExpense =
            fuelExpense + maintenanceExpense;

        int barLength = 0;

        if (highestExpense > 0)
        {
            barLength = (totalExpense / highestExpense) * 40;
        }

        cout << "\n" << vehicles[i].brand << " "
            << vehicles[i].model << " | ";

        for (int j = 0; j < barLength; j++)
        {
            cout << "#";
        }

        cout << " Rs. " << totalExpense
            << " (Unknown costs: "
            << unknownMaintenanceCount << ")\n";
    }

    cout << "\n--------------------------------------------\n";
    cout << "Note: Graph shows recorded expenses only.\n";
    cout << "Unknown maintenance costs are not included.\n";
    cout << "============================================\n";
}
