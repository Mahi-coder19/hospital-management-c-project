# Hospital Management System

A simple, clean, and easy-to-understand Hospital Management System written in C.

## Features

### Patient Management
- ✓ Add new patients with complete details
- ✓ View all registered patients
- ✓ Search patients by ID or name
- ✓ Update patient information
- ✓ Delete patient records

### Doctor Management
- ✓ Add new doctors with specialization
- ✓ View all registered doctors
- ✓ Search doctors by ID or specialization

### Appointment Management
- ✓ Schedule appointments between patients and doctors
- ✓ View all scheduled appointments
- ✓ Cancel appointments

### Data Persistence
- ✓ Automatic data saving to files
- ✓ Data loaded on program startup
- ✓ Three separate data files for patients, doctors, and appointments

## File Structure

```
hospital_management/
├── main.c                    # Main program file
├── patients.dat              # Patient data (auto-generated)
├── doctors.dat               # Doctor data (auto-generated)
├── appointments.dat          # Appointment data (auto-generated)
└── README.md                 # This file
```

## How to Compile

### Option 1: Using GCC/MinGW (Windows)
If you have MinGW or GCC installed:
```bash
gcc main.c -o hospital_management.exe
```

### Option 2: Using Visual Studio (Windows)
If you have Visual Studio installed:
```bash
cl main.c /Fe:hospital_management.exe
```

### Option 3: Using Online Compiler
If you don't have a compiler installed:
1. Go to https://www.onlinegdb.com/online_c_compiler
2. Copy the contents of `main.c`
3. Paste and click "Run"

### Option 4: Install MinGW (Recommended for Windows)
1. Download MinGW from: https://sourceforge.net/projects/mingw/
2. Install and add to PATH
3. Run: `gcc main.c -o hospital_management.exe`

### On Linux/Mac
```bash
gcc main.c -o hospital_management
```

## How to Run

### On Windows
```bash
hospital_management.exe
```

### On Linux/Mac
```bash
./hospital_management
```

## Usage Guide

### First Time Setup
1. Compile the program using the commands above
2. Run the executable
3. Start by adding doctors (option 6)
4. Then add patients (option 1)
5. Finally, schedule appointments (option 9)

### Main Menu Options

**Patient Management:**
- **1** - Add New Patient: Register a new patient with personal and medical details
- **2** - View All Patients: Display list of all registered patients
- **3** - Search Patient: Find patient by ID or name
- **4** - Update Patient: Modify existing patient information
- **5** - Delete Patient: Remove patient from system

**Doctor Management:**
- **6** - Add New Doctor: Register a new doctor with specialization
- **7** - View All Doctors: Display list of all registered doctors
- **8** - Search Doctor: Find doctor by ID or specialization

**Appointment Management:**
- **9** - Schedule New Appointment: Book appointment for patient with doctor
- **10** - View All Appointments: Display all scheduled appointments
- **11** - Cancel Appointment: Cancel an existing appointment

**System:**
- **0** - Exit & Save: Save all data and exit the program

## Code Structure Explanation

### Data Structures
- **Patient**: Stores patient information (ID, name, age, gender, contact, address, disease)
- **Doctor**: Stores doctor information (ID, name, specialization, contact, experience)
- **Appointment**: Links patients with doctors (ID, patient ID, doctor ID, date, time, status)

### Key Functions

#### File Operations
- `loadData()`: Loads all data from files at program startup
- `saveData()`: Saves all data to files (called automatically after changes)

#### Patient Functions
- `addPatient()`: Adds new patient to the system
- `viewAllPatients()`: Displays all active patients in table format
- `searchPatient()`: Searches for patients by ID or name
- `updatePatient()`: Updates existing patient information
- `deletePatient()`: Soft-deletes a patient (marks as inactive)

#### Doctor Functions
- `addDoctor()`: Adds new doctor to the system
- `viewAllDoctors()`: Displays all active doctors
- `searchDoctor()`: Searches for doctors by ID or specialization

#### Appointment Functions
- `scheduleAppointment()`: Creates new appointment
- `viewAllAppointments()`: Displays all appointments with patient and doctor names
- `cancelAppointment()`: Cancels an appointment

#### Utility Functions
- `clearScreen()`: Clears console (cross-platform)
- `pauseScreen()`: Waits for user input
- `getNextPatientId()`: Generates unique patient ID
- `getNextDoctorId()`: Generates unique doctor ID
- `getNextAppointmentId()`: Generates unique appointment ID
- `findPatientById()`: Finds patient by ID
- `findDoctorById()`: Finds doctor by ID

## Features Explained

### Auto-Generated IDs
The system automatically generates unique IDs for patients, doctors, and appointments. You don't need to manually assign IDs.

### Data Persistence
All data is automatically saved to binary files (`.dat` files) whenever you make changes. When you restart the program, all your data is automatically loaded.

### Soft Delete
When you delete a patient, the record is not permanently removed. It's marked as inactive, which allows for data recovery if needed.

### Input Validation
The program validates patient and doctor IDs when scheduling appointments to ensure data integrity.

## Example Workflow

1. **Add a Doctor**
   - Select option 6
   - Enter doctor details (name, specialization, contact, experience)
   - Doctor is saved with auto-generated ID

2. **Add a Patient**
   - Select option 1
   - Enter patient details (name, age, gender, contact, address, disease)
   - Patient is saved with auto-generated ID

3. **Schedule Appointment**
   - Select option 9
   - Enter patient ID and doctor ID
   - Enter appointment date and time
   - Appointment is scheduled

4. **View Appointments**
   - Select option 10
   - See all scheduled appointments with patient and doctor names

## Technical Details

- **Language**: C (ANSI C compatible)
- **Compiler**: GCC or any standard C compiler
- **Platform**: Cross-platform (Windows, Linux, Mac)
- **Data Storage**: Binary files for efficient storage
- **Memory Management**: Static arrays (no dynamic allocation)

## Limitations

- Maximum 100 patients
- Maximum 50 doctors
- Maximum 200 appointments
- (These limits can be increased by modifying the constants in the code)

## Tips

- Always use option 0 to exit the program to ensure data is saved
- Data files are created automatically in the same directory as the executable
- Keep backup copies of `.dat` files for data safety
- The program uses soft delete, so deleted records still occupy space

## Troubleshooting

**Problem**: Program doesn't save data
- **Solution**: Make sure you exit using option 0, not by closing the window

**Problem**: Cannot find patient/doctor when scheduling appointment
- **Solution**: First add doctors and patients, then schedule appointments

**Problem**: Compilation errors
- **Solution**: Make sure you have GCC installed and in your system PATH

## Future Enhancements (Optional)

- Add billing system
- Add medical history tracking
- Add prescription management
- Add report generation
- Add user authentication
- Convert to database storage (SQLite)

---

**Developed with clean code practices and extensive comments for easy understanding!**
