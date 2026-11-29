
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
        totalMaintenanceExpense +=
            maintenanceRecords[i].cost;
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

    cout << "--------------------------------------------\n";

    cout << "TOTAL VEHICLE EXPENSE: Rs. "
        << totalExpense << "\n";

    cout << "============================================\n";
}


