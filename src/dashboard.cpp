#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

#include "../include/dashboard.h"
#include "../include/config.h"
#include "../include/parser.h"

using namespace std;

void displayDashboard()
{
  int totalOwners = 0;
  int totalPets = 0;
  int totalAppointments = 0;
  int pendingAppointments = 0;
  int completedAppointments = 0;
  int todayAppointments = 0;

  string line;

  // Get today's date
  time_t currentTime = time(nullptr);
  tm *localTime = localtime(&currentTime);

  char dateBuffer[11];
  strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", localTime);

  string todayDate = dateBuffer;

  // Count owners
  ifstream ownerFile(OWNERS_FILE);

  while (getline(ownerFile, line))
  {
    if (!line.empty())
    {
      totalOwners++;
    }
  }

  // Count pets
  ifstream petFile(PETS_FILE);

  while (getline(petFile, line))
  {
    if (!line.empty())
    {
      totalPets++;
    }
  }

  // Count appointments and their statuses
  ifstream appointmentFile(APPOINTMENTS_FILE);

  while (getline(appointmentFile, line))
  {
    if (line.empty())
    {
      continue;
    }

    Appointment appointment = parseAppointment(line);

    totalAppointments++;

    if (appointment.appointmentStatus == "Pending")
    {
      pendingAppointments++;
    }
    else if (appointment.appointmentStatus == "Completed")
    {
      completedAppointments++;
    }

    if (appointment.appointmentDate == todayDate)
    {
      todayAppointments++;
    }
  }

  // Display dashboard
  cout << "\n============================================" << endl;
  cout << "          PET CARE DASHBOARD" << endl;
  cout << "============================================" << endl;

  cout << "\nToday's Date: " << todayDate << endl;

  cout << "\n--------------- Overview ------------------" << endl;
  cout << "Total Owners             : " << totalOwners << endl;
  cout << "Total Pets               : " << totalPets << endl;
  cout << "Total Appointments       : " << totalAppointments << endl;

  cout << "\n----------- Appointment Summary ------------" << endl;
  cout << "Pending Appointments     : " << pendingAppointments << endl;
  cout << "Completed Appointments   : " << completedAppointments << endl;
  cout << "Today's Appointments     : " << todayAppointments << endl;

  cout << "============================================" << endl;
}
