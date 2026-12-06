UARMS - University Academic Record Management System
CS313 Intermediate Computer Programming - semester project
C++/CLI Windows Forms (.NET Framework 4.7.2) + MySQL
=====================================================================

1. WHAT YOU NEED
   - Visual Studio 2026 with "Desktop development with C++",
     ".NET desktop development" and the "C++/CLI support" component.
   - A MySQL server: XAMPP (MariaDB) or Ampps (MySQL 8).
   - MySql.Data.dll is already included in the lib folder.

2. CREATE THE DATABASE
   Run the two scripts IN THIS ORDER (phpMyAdmin > SQL tab, or a terminal):

     mysql -u root -p < database\schema.sql        (creates the "uarms" database)
     mysql -u root -p uarms < database\seed.sql    (demo data and logins)

   schema.sql drops and recreates the database, so running it again
   resets everything.

   Ampps / MySQL 8 only - run this once, or the login fails with
   "Authentication method 'caching_sha2_password' not supported":

     ALTER USER 'root'@'localhost' IDENTIFIED WITH mysql_native_password BY 'mysql';

3. CONNECT THE APP TO YOUR DATABASE
   Copy  config\db.example.ini  to  config\db.ini
   and enter your MySQL password on the "password=" line
   (XAMPP: empty password; Ampps: mysql).
   config\db.ini is git-ignored, so your password is never committed.

4. BUILD AND RUN
   1. Open UARMS.slnx in Visual Studio (the solution file, not the folder).
   2. Choose Debug and x64 in the toolbar.
   3. Press F5. The Sign In window opens first.

5. DEMO LOGINS
     Role       Username   Password
     Admin      admin      admin123
     Lecturer   kmensah    faculty123   (also Head of the CS department)
     Student    aowusu     student123

   Every seeded admin uses admin123, every lecturer faculty123 and every
   student student123.

6. WHAT THE ADMIN CAN DO (main menus)
   Administration > Register Students   add / edit / delete students + logins
   Administration > Register Faculty    add / edit / delete lecturers + logins
   Administration > Fee Payments        record / correct / delete payments
   System Setup   > Departments, Programmes, Courses,
                    Semesters & Course Offerings
   Students / Teaching menus            register students for courses,
                                        approve courses, grades, transcripts, fees
   Reports                              transcript, graduating list

   More detail (project layout, how the team works) is in README.md.
