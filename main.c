/*
 * ========================================
 * HOSPITAL MANAGEMENT SYSTEM
 * ========================================
 * A simple and clean hospital management system
 * Features: Patient Management, Doctor Management, Appointments
 * Author: Hospital Management Team
 * ========================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ========================================
// CONSTANTS AND CONFIGURATIONS
// ========================================
#define MAX_NAME_LENGTH 50
#define MAX_PATIENTS 100
#define MAX_DOCTORS 50
#define MAX_APPOINTMENTS 200
#define DATA_FILE_PATIENTS "patients.dat"
#define DATA_FILE_DOCTORS "doctors.dat"
#define DATA_FILE_APPOINTMENTS "appointments.dat"

// ========================================
// DATA STRUCTURES
// ========================================

// Patient structure to store patient information
typedef struct {
    int id;                          // Unique patient ID
    char name[MAX_NAME_LENGTH];      // Patient name
    int age;                         // Patient age
    char gender;                     // M/F/O
    char contact[15];                // Phone number
    char address[100];               // Address
    char disease[100];               // Current disease/condition
    int isActive;                    // 1 = active, 0 = deleted
} Patient;

// Doctor structure to store doctor information
typedef struct {
    int id;                          // Unique doctor ID
    char name[MAX_NAME_LENGTH];      // Doctor name
    char specialization[50];         // Medical specialization
    char contact[15];                // Phone number
    int experience;                  // Years of experience
    int isActive;                    // 1 = active, 0 = deleted
} Doctor;

// Appointment structure to link patients with doctors
typedef struct {
    int id;                          // Unique appointment ID
    int patientId;                   // Reference to patient
    int doctorId;                    // Reference to doctor
    char date[11];                   // Format: DD-MM-YYYY
    char time[6];                    // Format: HH:MM
    char status[20];                 // Scheduled/Completed/Cancelled
    int isActive;                    // 1 = active, 0 = deleted
} Appointment;

// ========================================
// GLOBAL VARIABLES
// ========================================
Patient patients[MAX_PATIENTS];
Doctor doctors[MAX_DOCTORS];
Appointment appointments[MAX_APPOINTMENTS];

int patientCount = 0;
int doctorCount = 0;
int appointmentCount = 0;

// ========================================
// FUNCTION DECLARATIONS
// ========================================

// File operations
void loadData();
void saveData();

// Patient management
void addPatient();
void viewAllPatients();
void searchPatient();
void updatePatient();
void deletePatient();

// Doctor management
void addDoctor();
void viewAllDoctors();
void searchDoctor();

// Appointment management
void scheduleAppointment();
void viewAllAppointments();
void cancelAppointment();

// Utility functions
void clearScreen();
void pauseScreen();
int getNextPatientId();
int getNextDoctorId();
int getNextAppointmentId();
Patient* findPatientById(int id);
Doctor* findDoctorById(int id);

// ========================================
// MAIN FUNCTION - Program Entry Point
// ========================================
int main() {
    int choice;
    
    // Load existing data from files at startup
    loadData();
    
    // Main program loop
    while (1) {
        clearScreen();
        
        // Display main menu
        printf("\n");
        printf("╔════════════════════════════════════════════╗\n");
        printf("║   HOSPITAL MANAGEMENT SYSTEM - MAIN MENU   ║\n");
        printf("╚════════════════════════════════════════════╝\n");
        printf("\n");
        printf("┌─────────────────────────────────────────────┐\n");
        printf("│  PATIENT MANAGEMENT                         │\n");
        printf("├─────────────────────────────────────────────┤\n");
        printf("│  1. Add New Patient                         │\n");
        printf("│  2. View All Patients                       │\n");
        printf("│  3. Search Patient                          │\n");
        printf("│  4. Update Patient Information              │\n");
        printf("│  5. Delete Patient                          │\n");
        printf("└─────────────────────────────────────────────┘\n");
        printf("\n");
        printf("┌─────────────────────────────────────────────┐\n");
        printf("│  DOCTOR MANAGEMENT                          │\n");
        printf("├─────────────────────────────────────────────┤\n");
        printf("│  6. Add New Doctor                          │\n");
        printf("│  7. View All Doctors                        │\n");
        printf("│  8. Search Doctor                           │\n");
        printf("└─────────────────────────────────────────────┘\n");
        printf("\n");
        printf("┌─────────────────────────────────────────────┐\n");
        printf("│  APPOINTMENT MANAGEMENT                     │\n");
        printf("├─────────────────────────────────────────────┤\n");
        printf("│  9. Schedule New Appointment                │\n");
        printf("│ 10. View All Appointments                   │\n");
        printf("│ 11. Cancel Appointment                      │\n");
        printf("└─────────────────────────────────────────────┘\n");
        printf("\n");
        printf("┌─────────────────────────────────────────────┐\n");
        printf("│  0. Exit & Save                             │\n");
        printf("└─────────────────────────────────────────────┘\n");
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer
        
        // Process user choice using switch statement
        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                viewAllPatients();
                break;
            case 3:
                searchPatient();
                break;
            case 4:
                updatePatient();
                break;
            case 5:
                deletePatient();
                break;
            case 6:
                addDoctor();
                break;
            case 7:
                viewAllDoctors();
                break;
            case 8:
                searchDoctor();
                break;
            case 9:
                scheduleAppointment();
                break;
            case 10:
                viewAllAppointments();
                break;
            case 11:
                cancelAppointment();
                break;
            case 0:
                // Save all data before exiting
                saveData();
                printf("\n✓ Data saved successfully!\n");
                printf("Thank you for using Hospital Management System!\n");
                return 0;
            default:
                printf("\n✗ Invalid choice! Please try again.\n");
                pauseScreen();
        }
    }
    
    return 0;
}

// ========================================
// FILE OPERATIONS
// ========================================

// Load all data from files into memory
void loadData() {
    FILE *fp;
    
    // Load patients
    fp = fopen(DATA_FILE_PATIENTS, "rb");
    if (fp != NULL) {
        fread(&patientCount, sizeof(int), 1, fp);
        fread(patients, sizeof(Patient), patientCount, fp);
        fclose(fp);
    }
    
    // Load doctors
    fp = fopen(DATA_FILE_DOCTORS, "rb");
    if (fp != NULL) {
        fread(&doctorCount, sizeof(int), 1, fp);
        fread(doctors, sizeof(Doctor), doctorCount, fp);
        fclose(fp);
    }
    
    // Load appointments
    fp = fopen(DATA_FILE_APPOINTMENTS, "rb");
    if (fp != NULL) {
        fread(&appointmentCount, sizeof(int), 1, fp);
        fread(appointments, sizeof(Appointment), appointmentCount, fp);
        fclose(fp);
    }
}

// Save all data from memory to files
void saveData() {
    FILE *fp;
    
    // Save patients
    fp = fopen(DATA_FILE_PATIENTS, "wb");
    if (fp != NULL) {
        fwrite(&patientCount, sizeof(int), 1, fp);
        fwrite(patients, sizeof(Patient), patientCount, fp);
        fclose(fp);
    }
    
    // Save doctors
    fp = fopen(DATA_FILE_DOCTORS, "wb");
    if (fp != NULL) {
        fwrite(&doctorCount, sizeof(int), 1, fp);
        fwrite(doctors, sizeof(Doctor), doctorCount, fp);
        fclose(fp);
    }
    
    // Save appointments
    fp = fopen(DATA_FILE_APPOINTMENTS, "wb");
    if (fp != NULL) {
        fwrite(&appointmentCount, sizeof(int), 1, fp);
        fwrite(appointments, sizeof(Appointment), appointmentCount, fp);
        fclose(fp);
    }
}

// ========================================
// PATIENT MANAGEMENT FUNCTIONS
// ========================================

// Add a new patient to the system
void addPatient() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          ADD NEW PATIENT                   ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    // Check if we have space for more patients
    if (patientCount >= MAX_PATIENTS) {
        printf("✗ Error: Maximum patient limit reached!\n");
        pauseScreen();
        return;
    }
    
    Patient newPatient;
    newPatient.id = getNextPatientId();
    newPatient.isActive = 1;
    
    printf("Patient ID: %d (Auto-generated)\n\n", newPatient.id);
    
    // Get patient details from user
    printf("Enter Patient Name: ");
    fgets(newPatient.name, MAX_NAME_LENGTH, stdin);
    newPatient.name[strcspn(newPatient.name, "\n")] = 0; // Remove newline
    
    printf("Enter Age: ");
    scanf("%d", &newPatient.age);
    getchar();
    
    printf("Enter Gender (M/F/O): ");
    scanf("%c", &newPatient.gender);
    getchar();
    
    printf("Enter Contact Number: ");
    fgets(newPatient.contact, 15, stdin);
    newPatient.contact[strcspn(newPatient.contact, "\n")] = 0;
    
    printf("Enter Address: ");
    fgets(newPatient.address, 100, stdin);
    newPatient.address[strcspn(newPatient.address, "\n")] = 0;
    
    printf("Enter Disease/Condition: ");
    fgets(newPatient.disease, 100, stdin);
    newPatient.disease[strcspn(newPatient.disease, "\n")] = 0;
    
    // Add patient to array
    patients[patientCount++] = newPatient;
    
    // Auto-save after adding
    saveData();
    
    printf("\n✓ Patient added successfully!\n");
    pauseScreen();
}

// Display all active patients
void viewAllPatients() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                              ALL PATIENTS                                          ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    if (patientCount == 0) {
        printf("No patients found in the system.\n");
        pauseScreen();
        return;
    }
    
    // Display table header
//      The `printf` function is used to print formatted output to the console.
// The first `printf` statement prints a header row for a table
// - `%-5s`: Prints a string, left-aligned, in a field of 5 characters.
// - `%-25s`: Prints a string, left-aligned, in a field of 25 characters.
// - This pattern continues for "ID", "Name", "Age", "Gender", "Contact", and "Disease".
// - `\n`: Adds a newline character at the end.

// The second `printf` statement prints a separator line made of hyphens, matching the width of the header, to visually separate the header from the data rows.
    
    printf("%-5s %-25s %-5s %-8s %-15s %-25s\n", 
           "ID", "Name", "Age", "Gender", "Contact", "Disease");
    printf("─────────────────────────────────────────────────────────────────────────────────────\n");
    
    int found = 0;
    // Loop through all patients and display active ones
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].isActive) {
            printf("%-5d %-25s %-5d %-8c %-15s %-25s\n",
                   patients[i].id,
                   patients[i].name,
                   patients[i].age,
                   patients[i].gender,
                   patients[i].contact,
                   patients[i].disease);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No active patients found.\n");
    } else {
        printf("\nTotal Active Patients: %d\n", found);
    }
    
    pauseScreen();
}

// Search for a patient by ID or name
void searchPatient() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          SEARCH PATIENT                    ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    if (choice == 1) {
        // Search by ID
        int id;
        printf("Enter Patient ID: ");
        scanf("%d", &id);
        getchar();
        
        Patient *p = findPatientById(id);
        if (p != NULL && p->isActive) {
            printf("\n✓ Patient Found!\n");
            printf("─────────────────────────────────────\n");
            printf("ID          : %d\n", p->id);
            printf("Name        : %s\n", p->name);
            printf("Age         : %d\n", p->age);
            printf("Gender      : %c\n", p->gender);
            printf("Contact     : %s\n", p->contact);
            printf("Address     : %s\n", p->address);
            printf("Disease     : %s\n", p->disease);
        } else {
            printf("\n✗ Patient not found!\n");
        }
    } else if (choice == 2) {
        // Search by name
        char searchName[MAX_NAME_LENGTH];
        printf("Enter Patient Name: ");
        fgets(searchName, MAX_NAME_LENGTH, stdin);
        searchName[strcspn(searchName, "\n")] = 0;
        
        int found = 0;
        for (int i = 0; i < patientCount; i++) {
            // Case-insensitive search using strstr
            if (patients[i].isActive && strstr(patients[i].name, searchName) != NULL) {
                if (found == 0) {
                    printf("\n✓ Patients Found:\n");
                    printf("─────────────────────────────────────\n");
                }
                printf("\nID          : %d\n", patients[i].id);
                printf("Name        : %s\n", patients[i].name);
                printf("Age         : %d\n", patients[i].age);
                printf("Gender      : %c\n", patients[i].gender);
                printf("Contact     : %s\n", patients[i].contact);
                printf("Disease     : %s\n", patients[i].disease);
                printf("─────────────────────────────────────\n");
                found++;
            }
        }
        
        if (found == 0) {
            printf("\n✗ No patients found with that name!\n");
        }
    }
    
    pauseScreen();
}

// Update patient information
void updatePatient() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          UPDATE PATIENT                    ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    int id;
    printf("Enter Patient ID to update: ");
    scanf("%d", &id);
    getchar();
    
    Patient *p = findPatientById(id);
    if (p == NULL || !p->isActive) {
        printf("\n✗ Patient not found!\n");
        pauseScreen();
        return;
    }
    
    // Display current information
    printf("\nCurrent Information:\n");
    printf("─────────────────────────────────────\n");
    printf("Name        : %s\n", p->name);
    printf("Age         : %d\n", p->age);
    printf("Contact     : %s\n", p->contact);
    printf("Disease     : %s\n", p->disease);
    printf("─────────────────────────────────────\n\n");
    
    // Get updated information
    printf("Enter new information (press Enter to keep current):\n\n");
    
    char temp[100];
    
    printf("New Name [%s]: ", p->name);
    fgets(temp, MAX_NAME_LENGTH, stdin);
    if (strlen(temp) > 1) {
        temp[strcspn(temp, "\n")] = 0;
        strcpy(p->name, temp);
    }
    
    printf("New Age [%d]: ", p->age);
    fgets(temp, 10, stdin);
    if (strlen(temp) > 1) {
        p->age = atoi(temp);
    }
    
    printf("New Contact [%s]: ", p->contact);
    fgets(temp, 15, stdin);
    if (strlen(temp) > 1) {
        temp[strcspn(temp, "\n")] = 0;
        strcpy(p->contact, temp);
    }
    
    printf("New Disease [%s]: ", p->disease);
    fgets(temp, 100, stdin);
    if (strlen(temp) > 1) {
        temp[strcspn(temp, "\n")] = 0;
        strcpy(p->disease, temp);
    }
    
    // Auto-save after updating
    saveData();
    
    printf("\n✓ Patient information updated successfully!\n");
    pauseScreen();
}

// Delete (deactivate) a patient
void deletePatient() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          DELETE PATIENT                    ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    int id;
    printf("Enter Patient ID to delete: ");
    scanf("%d", &id);
    getchar();
    
    Patient *p = findPatientById(id);
    if (p == NULL || !p->isActive) {
        printf("\n✗ Patient not found!\n");
        pauseScreen();
        return;
    }
    
    // Display patient info and confirm deletion
    printf("\nPatient Details:\n");
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("\nAre you sure you want to delete this patient? (Y/N): ");
    
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'Y' || confirm == 'y') {
        p->isActive = 0; // Soft delete
        saveData();
        printf("\n✓ Patient deleted successfully!\n");
    } else {
        printf("\n✗ Deletion cancelled.\n");
    }
    
    pauseScreen();
}

// ========================================
// DOCTOR MANAGEMENT FUNCTIONS
// ========================================

// Add a new doctor to the system
void addDoctor() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          ADD NEW DOCTOR                    ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    if (doctorCount >= MAX_DOCTORS) {
        printf("✗ Error: Maximum doctor limit reached!\n");
        pauseScreen();
        return;
    }
    
    Doctor newDoctor;
    newDoctor.id = getNextDoctorId();
    newDoctor.isActive = 1;
    
    printf("Doctor ID: %d (Auto-generated)\n\n", newDoctor.id);
    
    printf("Enter Doctor Name: ");
    fgets(newDoctor.name, MAX_NAME_LENGTH, stdin);
    newDoctor.name[strcspn(newDoctor.name, "\n")] = 0;
    
    printf("Enter Specialization: ");
    fgets(newDoctor.specialization, 50, stdin);
    newDoctor.specialization[strcspn(newDoctor.specialization, "\n")] = 0;
    
    printf("Enter Contact Number: ");
    fgets(newDoctor.contact, 15, stdin);
    newDoctor.contact[strcspn(newDoctor.contact, "\n")] = 0;
    
    printf("Enter Years of Experience: ");
    scanf("%d", &newDoctor.experience);
    getchar();
    
    doctors[doctorCount++] = newDoctor;
    saveData();
    
    printf("\n✓ Doctor added successfully!\n");
    pauseScreen();
}

// Display all active doctors
void viewAllDoctors() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                              ALL DOCTORS                                           ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    if (doctorCount == 0) {
        printf("No doctors found in the system.\n");
        pauseScreen();
        return;
    }
    
    printf("%-5s %-25s %-20s %-15s %-10s\n", 
           "ID", "Name", "Specialization", "Contact", "Experience");
    printf("─────────────────────────────────────────────────────────────────────────────────────\n");
    
    int found = 0;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].isActive) {
            printf("%-5d %-25s %-20s %-15s %-10d yrs\n",
                   doctors[i].id,
                   doctors[i].name,
                   doctors[i].specialization,
                   doctors[i].contact,
                   doctors[i].experience);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No active doctors found.\n");
    } else {
        printf("\nTotal Active Doctors: %d\n", found);
    }
    
    pauseScreen();
}

// Search for a doctor by ID or name
void searchDoctor() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║          SEARCH DOCTOR                     ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    printf("1. Search by ID\n");
    printf("2. Search by Specialization\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    if (choice == 1) {
        int id;
        printf("Enter Doctor ID: ");
        scanf("%d", &id);
        getchar();
        
        Doctor *d = findDoctorById(id);
        if (d != NULL && d->isActive) {
            printf("\n✓ Doctor Found!\n");
            printf("─────────────────────────────────────\n");
            printf("ID              : %d\n", d->id);
            printf("Name            : %s\n", d->name);
            printf("Specialization  : %s\n", d->specialization);
            printf("Contact         : %s\n", d->contact);
            printf("Experience      : %d years\n", d->experience);
        } else {
            printf("\n✗ Doctor not found!\n");
        }
    } else if (choice == 2) {
        char searchSpec[50];
        printf("Enter Specialization: ");
        fgets(searchSpec, 50, stdin);
        searchSpec[strcspn(searchSpec, "\n")] = 0;
        
        int found = 0;
        for (int i = 0; i < doctorCount; i++) {
            if (doctors[i].isActive && strstr(doctors[i].specialization, searchSpec) != NULL) {
                if (found == 0) {
                    printf("\n✓ Doctors Found:\n");
                    printf("─────────────────────────────────────\n");
                }
                printf("\nID              : %d\n", doctors[i].id);
                printf("Name            : %s\n", doctors[i].name);
                printf("Specialization  : %s\n", doctors[i].specialization);
                printf("Contact         : %s\n", doctors[i].contact);
                printf("Experience      : %d years\n", doctors[i].experience);
                printf("─────────────────────────────────────\n");
                found++;
            }
        }
        
        if (found == 0) {
            printf("\n✗ No doctors found with that specialization!\n");
        }
    }
    
    pauseScreen();
}

// ========================================
// APPOINTMENT MANAGEMENT FUNCTIONS
// ========================================

// Schedule a new appointment
void scheduleAppointment() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║       SCHEDULE NEW APPOINTMENT             ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    if (appointmentCount >= MAX_APPOINTMENTS) {
        printf("✗ Error: Maximum appointment limit reached!\n");
        pauseScreen();
        return;
    }
    
    Appointment newAppt;
    newAppt.id = getNextAppointmentId();
    newAppt.isActive = 1;
    strcpy(newAppt.status, "Scheduled");
    
    printf("Appointment ID: %d (Auto-generated)\n\n", newAppt.id);
    
    // Get patient ID
    printf("Enter Patient ID: ");
    scanf("%d", &newAppt.patientId);
    getchar();
    
    Patient *p = findPatientById(newAppt.patientId);
    if (p == NULL || !p->isActive) {
        printf("\n✗ Invalid Patient ID!\n");
        pauseScreen();
        return;
    }
    printf("Patient: %s\n\n", p->name);
    
    // Get doctor ID
    printf("Enter Doctor ID: ");
    scanf("%d", &newAppt.doctorId);
    getchar();
    
    Doctor *d = findDoctorById(newAppt.doctorId);
    if (d == NULL || !d->isActive) {
        printf("\n✗ Invalid Doctor ID!\n");
        pauseScreen();
        return;
    }
    printf("Doctor: %s (%s)\n\n", d->name, d->specialization);
    
    // Get appointment date and time
    printf("Enter Date (DD-MM-YYYY): ");
    fgets(newAppt.date, 11, stdin);
    newAppt.date[strcspn(newAppt.date, "\n")] = 0;
    
    printf("Enter Time (HH:MM): ");
    fgets(newAppt.time, 6, stdin);
    newAppt.time[strcspn(newAppt.time, "\n")] = 0;
    
    appointments[appointmentCount++] = newAppt;
    saveData();
    
    printf("\n✓ Appointment scheduled successfully!\n");
    pauseScreen();
}

// Display all appointments
void viewAllAppointments() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                           ALL APPOINTMENTS                                         ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    if (appointmentCount == 0) {
        printf("No appointments found in the system.\n");
        pauseScreen();
        return;
    }
    
    printf("%-5s %-20s %-20s %-12s %-8s %-12s\n", 
           "ID", "Patient", "Doctor", "Date", "Time", "Status");
    printf("─────────────────────────────────────────────────────────────────────────────────────\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].isActive) {
            Patient *p = findPatientById(appointments[i].patientId);
            Doctor *d = findDoctorById(appointments[i].doctorId);
            
            if (p != NULL && d != NULL) {
                printf("%-5d %-20s %-20s %-12s %-8s %-12s\n",
                       appointments[i].id,
                       p->name,
                       d->name,
                       appointments[i].date,
                       appointments[i].time,
                       appointments[i].status);
                found++;
            }
        }
    }
    
    if (found == 0) {
        printf("No active appointments found.\n");
    } else {
        printf("\nTotal Active Appointments: %d\n", found);
    }
    
    pauseScreen();
}

// Cancel an appointment
void cancelAppointment() {
    clearScreen();
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║        CANCEL APPOINTMENT                  ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");
    
    int id;
    printf("Enter Appointment ID to cancel: ");
    scanf("%d", &id);
    getchar();
    
    // Find appointment
    Appointment *appt = NULL;
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id && appointments[i].isActive) {
            appt = &appointments[i];
            break;
        }
    }
    
    if (appt == NULL) {
        printf("\n✗ Appointment not found!\n");
        pauseScreen();
        return;
    }
    
    // Display appointment details
    Patient *p = findPatientById(appt->patientId);
    Doctor *d = findDoctorById(appt->doctorId);
    
    printf("\nAppointment Details:\n");
    printf("Patient: %s\n", p ? p->name : "Unknown");
    printf("Doctor: %s\n", d ? d->name : "Unknown");
    printf("Date: %s\n", appt->date);
    printf("Time: %s\n", appt->time);
    printf("\nAre you sure you want to cancel? (Y/N): ");
    
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'Y' || confirm == 'y') {
        strcpy(appt->status, "Cancelled");
        saveData();
        printf("\n✓ Appointment cancelled successfully!\n");
    } else {
        printf("\n✗ Cancellation aborted.\n");
    }
    
    pauseScreen();
}

// ========================================
// UTILITY FUNCTIONS
// ========================================

// Clear the console screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Pause and wait for user to press Enter
void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}

// Generate next available patient ID
int getNextPatientId() {
    int maxId = 0;
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id > maxId) {
            maxId = patients[i].id;
        }
    }
    return maxId + 1;
}

// Generate next available doctor ID
int getNextDoctorId() {
    int maxId = 0;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id > maxId) {
            maxId = doctors[i].id;
        }
    }
    return maxId + 1;
}

// Generate next available appointment ID
int getNextAppointmentId() {
    int maxId = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id > maxId) {
            maxId = appointments[i].id;
        }
    }
    return maxId + 1;
}

// Find patient by ID (returns pointer to patient or NULL)
Patient* findPatientById(int id) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            return &patients[i];
        }
    }
    return NULL;
}

// Find doctor by ID (returns pointer to doctor or NULL)
Doctor* findDoctorById(int id) {
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            return &doctors[i];
        }
    }
    return NULL;
}
