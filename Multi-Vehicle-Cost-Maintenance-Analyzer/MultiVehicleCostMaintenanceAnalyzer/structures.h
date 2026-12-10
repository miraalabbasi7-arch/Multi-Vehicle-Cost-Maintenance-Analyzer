
#pragma once

#include <string>
using namespace std;

const int MAX_VEHICLES = 50;
const int MAX_RECORDS = 200;

struct Vehicle
{
    int vehicleID = 0;
    string name = "";
    string company = "";
    string model = "";
    string type = "";
    double currentOdometer = 0.0;
};

struct FuelRecord
{
    int vehicleID = 0;
    string date = "";
    double litres = 0.0;
    double pricePerLitre = 0.0;
    double odometer = 0.0;
    bool fullTank = false;
};

struct MaintenanceRecord
{
    int vehicleID = 0;
    string date = "";
    string maintenanceType = "";
    double cost = 0.0;
    double odometer = 0.0;
    double interval = 0.0;
};

// Shared arrays
extern Vehicle vehicles[MAX_VEHICLES];
extern FuelRecord fuelRecords[MAX_RECORDS];
extern MaintenanceRecord maintenanceRecords[MAX_RECORDS];

// Record counts
extern int vehicleCount;
extern int fuelRecordCount;
extern int maintenanceRecordCount;
