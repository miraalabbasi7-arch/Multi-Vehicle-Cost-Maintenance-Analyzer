#include <iostream>
#include "menu.h"
#include "structures.h"
#include "charts.h"

using namespace std;

Vehicle vehicles[MAX_VEHICLES];
FuelRecord fuelRecords[MAX_RECORDS];
MaintenanceRecord maintenanceRecords[MAX_RECORDS];

int vehicleCount = 0;
int fuelRecordCount = 0;
int maintenanceRecordCount = 0;

int main()
{
    ChartData testData;

    testData.labels = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul" };
    testData.values = { 120.5, 150.0, 98.0, 175.5, 140.0, 160.0, 180.0 };

    drawLineGraph("Monthly Fuel Spending", testData, "Month", "Cost (Rs)");

    return 0;
}