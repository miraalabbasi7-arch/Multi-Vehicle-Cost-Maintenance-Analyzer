#include "structures.h"
#include "menu.h"

Vehicle vehicles[MAX_VEHICLES];
FuelRecord fuelRecords[MAX_RECORDS];
MaintenanceRecord maintenanceRecords[MAX_RECORDS];

int vehicleCount = 0;
int fuelRecordCount = 0;
int maintenanceRecordCount = 0;

int main()
{
    return menu();
}