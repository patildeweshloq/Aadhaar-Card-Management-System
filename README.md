Aadhaar Card Management System
A simple console-based Aadhaar Card Management System developed using C programming and MySQL. The project is designed to manage citizen records through basic database operations.
Project Overview
The system provides options to register a citizen, search for an existing record, update citizen details, delete a record, and generate reports. MySQL is used to store and manage the records.
Technologies Used
- Programming Language: C
- Database: MySQL
- MySQL Connector: MariaDB/MySQL C client library
- IDE: Visual Studio Code
- Compiler: GCC
Project Files
File	Description
main.c	Main program and menu
registration.c	Adds/registers a citizen record
search.c	Searches for a citizen record
update.c	Updates an existing record
delete.c	Deletes a citizen record
reports.c	Displays reports/records
AadhaarManagement.h	Shared declarations (if used in the project)
database.sql	SQL commands to create the database and tables (if provided)
Keep only the files that are actually present in your project folder. Update the SQL filename above if your file has a different name.

Main Features
1. Citizen Registration – Add a new citizen record to the database.
2. Search Record – Find a citizen record using the search option implemented in the program.
3. Update Record – Modify details of an existing citizen.
4. Delete Record – Remove a citizen record from the database.
5. Reports – View stored citizen records or report information.
Requirements
- Windows computer
- GCC compiler (MSYS2 MinGW-w64 UCRT64 recommended)
- MySQL Server or a compatible MariaDB server
- MySQL C client development library
- Visual Studio Code (optional)
Database Setup
1. Start your MySQL/MariaDB server.
2. Open MySQL Workbench or the MySQL command line.
3. Create the database and tables using the SQL file supplied with the project.
4. Check the database connection settings in the C source/header files.
5. Use your own local database username and password. Do not upload real passwords to GitHub.
Compile and Run
If all source files use the same MySQL/MariaDB C client library and the project has main.c, compile them together from the project folder:
gcc main.c registration.c search.c update.c delete.c reports.c -IC:/msys64/ucrt64/include/mysql -LC:/msys64/ucrt64/lib -lmariadb -o AadhaarManagement.exe
Run the program in PowerShell:
.\AadhaarManagement.exe
If your project uses additional .c files or different header/library paths, include or adjust them in the compile command.
Important Note
This is an academic project created for learning C programming and database connectivity. Use dummy/sample citizen data for testing. Do not store or share real Aadhaar numbers or other sensitive personal information in an unsecured environment.
Author / Team
Add your name and team member details here.
Disclaimer
This project is intended for educational purposes only. It is not an official UIDAI application and is not affiliated with UIDAI or the Government of India.
