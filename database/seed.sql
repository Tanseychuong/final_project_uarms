-- =============================================================================
-- UARMS sample data. Run AFTER schema.sql:
--     mysql -u root -p uarms < database/seed.sql
--
-- Every table gets realistic rows so each screen and report has something to
-- show. Explicit ids are used so the relationships below are easy to follow.
--
-- Demo logins (change before any real use):
--   Admin     admin (Registrar), yboakye (Finance), equaye (Admissions)  / admin123
--   Lecturer  kmensah (head CS), kampofo (head ENG), afrimpong (head BA),
--             sagbeko (head HSS), easante, dtetteh                       / faculty123
--   Student   aowusu, kadjei, ndarko, asarpong, kappiah, fibrahim, eosei,
--             gnkrumah (suspended, login disabled), squartey (graduated) / student123
--
-- Enrollment life-cycle demo (2026/2027 Spring, registration OPEN):
--   * aowusu: CS415 Registered, MATH221 Approved (can register), ECON101 Pending
--   * every head of department has Pending requests to approve or reject
--   * ndarko has a Rejected request (ECON101); kadjei has a Withdrawn one (BA202)
-- =============================================================================
USE uarms;

-- Tells trg_grades_before_insert not to write audit rows for historic grades.
SET @uarms_seeding = 1;

-- -----------------------------------------------------------------------------
-- Grading rules
-- -----------------------------------------------------------------------------
INSERT INTO grading_scale (letter, min_score, max_score, grade_point) VALUES
('A+', 90.00, 100.00, 4.00),
('A',  80.00,  89.99, 4.00),
('B+', 75.00,  79.99, 3.50),
('B',  70.00,  74.99, 3.00),
('C+', 65.00,  69.99, 2.50),
('C',  60.00,  64.99, 2.00),
('D+', 55.00,  59.99, 1.50),
('D',  50.00,  54.99, 1.00),
('E',  45.00,  49.99, 0.50),
('F',   0.00,  44.99, 0.00);

INSERT INTO degree_classes (class_name, min_cgpa, max_cgpa, rank_order) VALUES
('First Class',        3.60, 4.00, 1),
('Second Class Upper', 3.00, 3.59, 2),
('Second Class Lower', 2.50, 2.99, 3),
('Third Class',        2.00, 2.49, 4),
('Pass',               1.00, 1.99, 5);

-- -----------------------------------------------------------------------------
-- Organisation (heads of department are set after the lecturers exist)
-- -----------------------------------------------------------------------------
INSERT INTO departments (department_id, code, name) VALUES
(1, 'CS',  'Computer Science and Information Systems'),
(2, 'ENG', 'Engineering'),
(3, 'BA',  'Business Administration'),
(4, 'HSS', 'Humanities and Social Sciences');

-- NOTE: required_credits is set low (8) so the sample students who finished
-- their courses appear on the graduating list. Use the real value (e.g. 40)
-- in production.
INSERT INTO programmes (programme_id, code, name, degree_awarded, duration_years, required_credits, department_id) VALUES
(1, 'BSCS',  'Computer Science',               'BSc', 4, 8.0, 1),
(2, 'BSMIS', 'Management Information Systems', 'BSc', 4, 8.0, 1),
(3, 'BSCE',  'Computer Engineering',           'BSc', 4, 8.0, 2),
(4, 'BSBA',  'Business Administration',        'BSc', 4, 8.0, 3),
(5, 'BAECO', 'Economics',                      'BA',  4, 8.0, 4);

-- -----------------------------------------------------------------------------
-- People
-- -----------------------------------------------------------------------------
INSERT INTO admin_staff (admin_id, staff_id, title, first_name, middle_name, last_name, gender, date_of_birth, nationality,
                         email, phone, street, city, region, country, job_title, unit, date_employed, highest_qualification) VALUES
(1, 'ADM-001', 'Mrs', 'Ama',  NULL, 'Boateng', 'Female', '1982-03-14', 'Ghanaian', 'registry@uarms.local',   '+233200000001',
    'Registry Block',    'Berekuso', 'Eastern', 'Ghana', 'Registrar',          'Registry',   '2018-08-01', 'MA Higher Education'),
(2, 'ADM-002', 'Mr',  'Yaw',  NULL, 'Boakye',  'Male',   '1985-09-30', 'Ghanaian', 'finance@uarms.local',    '+233200000007',
    'Finance Office',    'Berekuso', 'Eastern', 'Ghana', 'Finance Officer',    'Finance',    '2019-02-11', 'BSc Accounting'),
(3, 'ADM-003', 'Ms',  'Efua', NULL, 'Quaye',   'Female', '1990-01-25', 'Ghanaian', 'admissions@uarms.local', '+233200000008',
    'Admissions Office', 'Berekuso', 'Eastern', 'Ghana', 'Admissions Officer', 'Admissions', '2022-06-20', 'BA Communication');

INSERT INTO faculty (faculty_id, staff_id, title, first_name, middle_name, last_name, gender, date_of_birth, nationality,
                     email, phone, street, city, region, country, academic_rank, department_id,
                     highest_qualification, specialization, employment_type, date_employed, office) VALUES
(1, 'FAC-001', 'Dr',   'Kwame',  'Asare',  'Mensah',   'Male',   '1978-07-02', 'Ghanaian', 'kmensah@uarms.local',   '+233200000002',
    'Faculty Housing 4', 'Berekuso', 'Eastern',       'Ghana', 'Senior Lecturer',     1, 'PhD Computer Science',        'Software Engineering',   'Full-time', '2015-01-10', 'Engineering Block 201'),
(2, 'FAC-002', 'Ms',   'Esi',    NULL,     'Asante',   'Female', '1989-11-20', 'Ghanaian', 'easante@uarms.local',   '+233200000003',
    '12 Oak Street',     'Accra',    'Greater Accra', 'Ghana', 'Lecturer',            1, 'MSc Data Science',            'Databases',              'Full-time', '2020-09-01', 'Engineering Block 105'),
(3, 'FAC-003', 'Prof', 'Kojo',   NULL,     'Ampofo',   'Male',   '1975-04-11', 'Ghanaian', 'kampofo@uarms.local',   '+233200000009',
    'Faculty Housing 1', 'Berekuso', 'Eastern',       'Ghana', 'Associate Professor', 2, 'PhD Electrical Engineering',  'Digital Systems',        'Full-time', '2012-08-15', 'Engineering Block 301'),
(4, 'FAC-004', 'Prof', 'Akosua', NULL,     'Frimpong', 'Female', '1972-08-19', 'Ghanaian', 'afrimpong@uarms.local', '+233200000010',
    '7 Ring Road',       'Accra',    'Greater Accra', 'Ghana', 'Professor',           3, 'PhD Business Administration', 'Strategy and Marketing', 'Full-time', '2010-01-05', 'Business Block 12'),
(5, 'FAC-005', 'Dr',   'Selorm', NULL,     'Agbeko',   'Male',   '1981-06-06', 'Togolese', 'sagbeko@uarms.local',   '+233200000011',
    'Faculty Housing 9', 'Berekuso', 'Eastern',       'Ghana', 'Senior Lecturer',     4, 'PhD Economics',               'Development Economics',  'Full-time', '2016-08-22', 'Humanities Block 4'),
(6, 'FAC-006', 'Mr',   'Daniel', 'Nii',    'Tetteh',   'Male',   '1991-10-15', 'Ghanaian', 'dtetteh@uarms.local',   '+233200000012',
    '3 Palm Avenue',     'Tema',     'Greater Accra', 'Ghana', 'Lecturer',            2, 'MPhil Mathematics',           'Applied Mathematics',    'Part-time', '2021-01-11', 'Engineering Block 110');

INSERT INTO faculty_qualifications (faculty_id, degree, institution, year_awarded) VALUES
(1, 'PhD Computer Science',          'University of Ghana',                 2012),
(1, 'MSc Computer Science',          'KNUST',                               2006),
(1, 'BSc Computer Science',          'KNUST',                               2001),
(2, 'MSc Data Science',              'University of Edinburgh',             2018),
(2, 'BSc Computer Science',          'Ashesi University',                   2011),
(3, 'PhD Electrical Engineering',    'Imperial College London',             2008),
(3, 'BSc Electrical Engineering',    'KNUST',                               1998),
(4, 'PhD Business Administration',   'University of Cape Town',             2005),
(4, 'MBA',                           'University of Ghana Business School', 1999),
(5, 'PhD Economics',                 'University of Lome',                  2013),
(6, 'MPhil Mathematics',             'University of Cape Coast',            2019),
(6, 'BSc Mathematics',               'University of Cape Coast',            2014);

-- Heads of department approve the course requests lecturers make for students.
UPDATE departments SET head_faculty_id = 1 WHERE department_id = 1;  -- CS : Kwame Mensah
UPDATE departments SET head_faculty_id = 3 WHERE department_id = 2;  -- ENG: Kojo Ampofo
UPDATE departments SET head_faculty_id = 4 WHERE department_id = 3;  -- BA : Akosua Frimpong
UPDATE departments SET head_faculty_id = 5 WHERE department_id = 4;  -- HSS: Selorm Agbeko

INSERT INTO students (student_id, index_number, title, first_name, middle_name, last_name, gender, date_of_birth, nationality,
                      email, phone, street, city, region, country, programme_id, admission_year, expected_graduation_year,
                      current_level, status, entry_qualification, previous_school, sponsorship,
                      guardian_name, guardian_relationship, guardian_phone, guardian_email, guardian_occupation) VALUES
(1, '2025-0001', 'Ms', 'Abena',    'Serwaa', 'Owusu',   'Female', '2006-05-09', 'Ghanaian', 'aowusu@uarms.local',   '+233200000004',
    'Hostel A, Room 12',   'Berekuso', 'Eastern',       'Ghana', 1, 2025, 2029, 200, 'Active',    'WASSCE',    'Wesley Girls High School',  'Parent',
    'Kwabena Owusu',  'Father',   '+233240000004', 'k.owusu@mail.com',   'Civil Engineer'),
(2, '2025-0002', 'Mr', 'Kofi',     NULL,     'Adjei',   'Male',   '2005-12-01', 'Ghanaian', 'kadjei@uarms.local',   '+233200000005',
    'Hostel B, Room 3',    'Berekuso', 'Eastern',       'Ghana', 1, 2025, 2029, 200, 'Active',    'WASSCE',    'Achimota School',           'Parent',
    'Akua Adjei',     'Mother',   '+233240000005', 'a.adjei@mail.com',   'Nurse'),
(3, '2025-0003', 'Mr', 'Nana',     'Kwaku',  'Darko',   'Male',   '2006-02-17', 'Nigerian', 'ndarko@uarms.local',   '+233200000006',
    'Hostel C, Room 21',   'Berekuso', 'Eastern',       'Ghana', 2, 2025, 2029, 200, 'Active',    'WAEC SSCE', 'Kings College Lagos',       'Self',
    'Kweku Darko',    'Father',   '+234800000006', NULL,                 'Trader'),
(4, '2025-0004', 'Ms', 'Adwoa',    NULL,     'Sarpong', 'Female', '2006-07-23', 'Ghanaian', 'asarpong@uarms.local', '+233200000013',
    'Hostel A, Room 30',   'Berekuso', 'Eastern',       'Ghana', 3, 2025, 2029, 200, 'Active',    'WASSCE',    'Mfantsipim School',         'Scholarship',
    'Ama Sarpong',    'Mother',   '+233240000013', 'ama.s@mail.com',     'Teacher'),
(5, '2024-0001', 'Mr', 'Kwesi',    NULL,     'Appiah',  'Male',   '2005-03-03', 'Ghanaian', 'kappiah@uarms.local',  '+233200000014',
    'Hostel D, Room 8',    'Berekuso', 'Eastern',       'Ghana', 4, 2024, 2028, 300, 'Active',    'WASSCE',    'Prempeh College',           'Parent',
    'Yaw Appiah',     'Father',   '+233240000014', NULL,                 'Pharmacist'),
(6, '2026-0001', 'Ms', 'Fatima',   NULL,     'Ibrahim', 'Female', '2007-09-12', 'Ghanaian', 'fibrahim@uarms.local', '+233200000015',
    'Hostel B, Room 17',   'Berekuso', 'Eastern',       'Ghana', 1, 2026, 2030, 100, 'Active',    'WASSCE',    'Tamale Senior High School', 'Scholarship',
    'Alhaji Ibrahim', 'Father',   '+233240000015', NULL,                 'Business Owner'),
(7, '2022-0001', 'Mr', 'Emmanuel', NULL,     'Osei',    'Male',   '2003-11-28', 'Ghanaian', 'eosei@uarms.local',    '+233200000016',
    'Off-campus',          'Kwabenya', 'Greater Accra', 'Ghana', 2, 2022, 2026, 400, 'Active',    'WASSCE',    'Presbyterian Boys SHS',     'Parent',
    'Grace Osei',     'Mother',   '+233240000016', 'g.osei@mail.com',    'Banker'),
(8, '2025-0005', 'Ms', 'Grace',    'Afua',   'Nkrumah', 'Female', '2006-04-14', 'Ghanaian', 'gnkrumah@uarms.local', '+233200000017',
    'Hostel C, Room 5',    'Berekuso', 'Eastern',       'Ghana', 4, 2025, 2029, 200, 'Suspended', 'WASSCE',    'Aburi Girls SHS',           'Parent',
    'Kofi Nkrumah',   'Father',   '+233240000017', NULL,                 'Farmer'),
(9, '2022-0002', 'Mr', 'Samuel',   NULL,     'Quartey', 'Male',   '2002-12-09', 'Ghanaian', 'squartey@uarms.local', '+233200000018',
    'Off-campus',          'Madina',   'Greater Accra', 'Ghana', 1, 2022, 2026, 400, 'Graduated', 'WASSCE',    'St. Augustine''s College',  'Parent',
    'Esther Quartey', 'Mother',   '+233240000018', 'e.quartey@mail.com', 'Lawyer');

-- -----------------------------------------------------------------------------
-- Accounts: hash = SHA2(CONCAT(salt, password), 256)
-- (The app generates random salts; fixed ones are used here so the script is
-- repeatable.) user_id order: 1-3 admins, 4-9 lecturers, 10-18 students.
-- -----------------------------------------------------------------------------
INSERT INTO user_accounts (user_id, username, password_salt, password_hash, role, admin_id, faculty_id, student_id, is_active, last_login) VALUES
( 1, 'admin',     MD5('salt-admin'),     SHA2(CONCAT(MD5('salt-admin'),     'admin123'),   256), 'Admin',    1, NULL, NULL, TRUE,  '2026-12-05 09:12:00'),
( 2, 'yboakye',   MD5('salt-yboakye'),   SHA2(CONCAT(MD5('salt-yboakye'),   'admin123'),   256), 'Admin',    2, NULL, NULL, TRUE,  '2026-12-04 14:30:00'),
( 3, 'equaye',    MD5('salt-equaye'),    SHA2(CONCAT(MD5('salt-equaye'),    'admin123'),   256), 'Admin',    3, NULL, NULL, TRUE,  NULL),
( 4, 'kmensah',   MD5('salt-kmensah'),   SHA2(CONCAT(MD5('salt-kmensah'),   'faculty123'), 256), 'Lecturer', NULL, 1, NULL, TRUE,  '2026-12-05 11:02:00'),
( 5, 'easante',   MD5('salt-easante'),   SHA2(CONCAT(MD5('salt-easante'),   'faculty123'), 256), 'Lecturer', NULL, 2, NULL, TRUE,  '2026-12-03 08:45:00'),
( 6, 'kampofo',   MD5('salt-kampofo'),   SHA2(CONCAT(MD5('salt-kampofo'),   'faculty123'), 256), 'Lecturer', NULL, 3, NULL, TRUE,  NULL),
( 7, 'afrimpong', MD5('salt-afrimpong'), SHA2(CONCAT(MD5('salt-afrimpong'), 'faculty123'), 256), 'Lecturer', NULL, 4, NULL, TRUE,  NULL),
( 8, 'sagbeko',   MD5('salt-sagbeko'),   SHA2(CONCAT(MD5('salt-sagbeko'),   'faculty123'), 256), 'Lecturer', NULL, 5, NULL, TRUE,  NULL),
( 9, 'dtetteh',   MD5('salt-dtetteh'),   SHA2(CONCAT(MD5('salt-dtetteh'),   'faculty123'), 256), 'Lecturer', NULL, 6, NULL, TRUE,  NULL),
(10, 'aowusu',    MD5('salt-aowusu'),    SHA2(CONCAT(MD5('salt-aowusu'),    'student123'), 256), 'Student',  NULL, NULL, 1, TRUE,  '2026-12-02 19:20:00'),
(11, 'kadjei',    MD5('salt-kadjei'),    SHA2(CONCAT(MD5('salt-kadjei'),    'student123'), 256), 'Student',  NULL, NULL, 2, TRUE,  NULL),
(12, 'ndarko',    MD5('salt-ndarko'),    SHA2(CONCAT(MD5('salt-ndarko'),    'student123'), 256), 'Student',  NULL, NULL, 3, TRUE,  NULL),
(13, 'asarpong',  MD5('salt-asarpong'),  SHA2(CONCAT(MD5('salt-asarpong'),  'student123'), 256), 'Student',  NULL, NULL, 4, TRUE,  NULL),
(14, 'kappiah',   MD5('salt-kappiah'),   SHA2(CONCAT(MD5('salt-kappiah'),   'student123'), 256), 'Student',  NULL, NULL, 5, TRUE,  NULL),
(15, 'fibrahim',  MD5('salt-fibrahim'),  SHA2(CONCAT(MD5('salt-fibrahim'),  'student123'), 256), 'Student',  NULL, NULL, 6, TRUE,  NULL),
(16, 'eosei',     MD5('salt-eosei'),     SHA2(CONCAT(MD5('salt-eosei'),     'student123'), 256), 'Student',  NULL, NULL, 7, TRUE,  NULL),
(17, 'gnkrumah',  MD5('salt-gnkrumah'),  SHA2(CONCAT(MD5('salt-gnkrumah'),  'student123'), 256), 'Student',  NULL, NULL, 8, FALSE, NULL),
(18, 'squartey',  MD5('salt-squartey'),  SHA2(CONCAT(MD5('salt-squartey'),  'student123'), 256), 'Student',  NULL, NULL, 9, TRUE,  NULL);

-- -----------------------------------------------------------------------------
-- Catalogue
-- -----------------------------------------------------------------------------
INSERT INTO courses (course_id, code, title, credits, level, description, department_id, is_active) VALUES
( 1, 'CS112',   'Computer Programming for CS',       1.0, 100, 'Problem solving and programming in Python.',        1, TRUE),
( 2, 'CS213',   'Object-Oriented Programming',       1.0, 200, 'Classes, inheritance and polymorphism in Java.',    1, TRUE),
( 3, 'CS313',   'Intermediate Computer Programming', 1.0, 300, 'C++, memory management, templates and databases.',  1, TRUE),
( 4, 'CS341',   'Database Systems',                  1.0, 300, 'Relational design, SQL and transactions.',          1, TRUE),
( 5, 'MATH141', 'Calculus I',                        1.0, 100, 'Limits, derivatives and integrals.',                2, TRUE),
( 6, 'BA101',   'Foundations of Business',           1.0, 100, 'How organisations create value.',                   3, TRUE),
( 7, 'CS221',   'Data Structures and Algorithms',    1.0, 200, 'Lists, trees, graphs, sorting and complexity.',     1, TRUE),
( 8, 'ENG211',  'Digital Logic Design',              1.0, 200, 'Boolean algebra, gates and sequential circuits.',   2, TRUE),
( 9, 'MATH221', 'Linear Algebra',                    1.0, 200, 'Vectors, matrices and linear transformations.',     2, TRUE),
(10, 'BA202',   'Principles of Accounting',          1.0, 200, 'Financial statements and bookkeeping.',             3, TRUE),
(11, 'BA305',   'Marketing Management',              1.0, 300, 'Markets, customers and the marketing mix.',         3, TRUE),
(12, 'SOC101',  'Leadership Seminar I',              0.5, 100, 'Ethics, citizenship and leadership.',               4, TRUE),
(13, 'ECON101', 'Principles of Microeconomics',      1.0, 100, 'Supply, demand and market structures.',             4, TRUE),
(14, 'WRIT111', 'Written and Oral Communication',    1.0, 100, 'Academic writing and public speaking.',             4, TRUE),
(15, 'CS415',   'Software Engineering',              1.0, 400, 'Team projects, requirements, testing and design.',  1, TRUE),
(16, 'CS199',   'Introduction to Visual Basic',      1.0, 100, 'Retired course kept for old transcripts.',          1, FALSE);

-- A student must have passed (or be taking) the prerequisite first.
INSERT INTO course_prerequisites (course_id, prerequisite_id) VALUES
( 2,  1),   -- CS213   needs CS112
( 7,  1),   -- CS221   needs CS112
( 4,  1),   -- CS341   needs CS112
( 9,  5),   -- MATH221 needs MATH141
(11,  6);   -- BA305   needs BA101

INSERT INTO programme_courses (programme_id, course_id, is_required) VALUES
-- BSc Computer Science
(1, 1, TRUE), (1, 5, TRUE), (1, 14, TRUE), (1, 2, TRUE), (1, 7, TRUE),
(1, 9, TRUE), (1, 3, TRUE), (1, 4, TRUE), (1, 15, TRUE), (1, 12, FALSE),
-- BSc Management Information Systems
(2, 1, TRUE), (2, 6, TRUE), (2, 14, TRUE), (2, 2, TRUE), (2, 7, FALSE),
(2, 10, TRUE), (2, 4, TRUE), (2, 13, FALSE), (2, 12, FALSE),
-- BSc Computer Engineering
(3, 1, TRUE), (3, 5, TRUE), (3, 8, TRUE), (3, 9, TRUE), (3, 2, TRUE),
(3, 7, TRUE), (3, 4, FALSE),
-- BSc Business Administration
(4, 6, TRUE), (4, 14, TRUE), (4, 13, TRUE), (4, 10, TRUE), (4, 11, TRUE),
-- BA Economics
(5, 13, TRUE), (5, 14, TRUE), (5, 5, TRUE), (5, 9, FALSE), (5, 6, FALSE);

INSERT INTO semesters (semester_id, academic_year, term, start_date, end_date, registration_open) VALUES
(1, '2024/2025', 'Fall',   '2024-08-26', '2024-12-13', FALSE),
(2, '2024/2025', 'Spring', '2025-01-20', '2025-05-16', FALSE),
(3, '2025/2026', 'Fall',   '2025-08-25', '2025-12-15', FALSE),
(4, '2025/2026', 'Spring', '2026-01-19', '2026-05-15', FALSE),
(5, '2026/2027', 'Fall',   '2026-08-24', '2026-12-14', FALSE),  -- current semester (in progress)
(6, '2026/2027', 'Spring', '2027-01-18', '2027-05-14', TRUE);   -- registration open now

INSERT INTO course_offerings (offering_id, course_id, semester_id, lecturer_id, section, capacity) VALUES
-- 2024/2025 Fall
( 1,  1, 1, 1, 'A', 60), ( 2,  5, 1, 6, 'A', 80), ( 3, 14, 1, 5, 'A', 60), ( 4,  6, 1, 4, 'A', 60),
-- 2024/2025 Spring
( 5,  2, 2, 1, 'A', 60), ( 6,  9, 2, 3, 'A', 60), ( 7, 13, 2, 5, 'A', 70), ( 8, 10, 2, 4, 'A', 60),
-- 2025/2026 Fall
( 9,  1, 3, 2, 'A', 60), (10,  5, 3, 6, 'A', 80), (11,  7, 3, 1, 'A', 50), (12,  6, 3, 4, 'A', 60),
(13,  8, 3, 3, 'A', 40),
-- 2025/2026 Spring
(14,  2, 4, 1, 'A', 60), (15,  4, 4, 2, 'A', 50), (16, 12, 4, 5, 'A', 90), (17, 11, 4, 4, 'A', 60),
(18,  9, 4, 6, 'A', 60),
-- 2026/2027 Fall (current)
(19,  3, 5, 1, 'A', 60), (20,  6, 5, 4, 'A', 60), (21,  7, 5, 2, 'A', 50), (22,  8, 5, 3, 'A', 40),
(23, 14, 5, 5, 'A', 60), (24,  1, 5, 2, 'A', 60),
-- 2026/2027 Spring (registration open; CS213 has two sections)
(25,  4, 6, 2, 'A', 50), (26, 15, 6, 1, 'A', 40), (27,  9, 6, 6, 'A', 60), (28, 10, 6, 4, 'A', 60),
(29, 13, 6, 5, 'A', 70), (30,  2, 6, 1, 'A', 40), (31,  2, 6, 2, 'B', 30), (32,  5, 6, NULL, 'A', 80);

-- -----------------------------------------------------------------------------
-- Enrollments (Figure 7 life cycle)
--   Earlier semesters: registered directly by the Registry (requested and
--   decided by user 1). 2026/2027: requested by a lecturer and decided by the
--   head of the course's department (user ids: 4 kmensah CS, 6 kampofo ENG,
--   7 afrimpong BA, 8 sagbeko HSS).
-- -----------------------------------------------------------------------------
INSERT INTO enrollments (enrollment_id, student_id, offering_id, status, requested_by, decided_by, requested_at, decided_at, rejection_reason) VALUES
-- Abena Owusu (BSCS)
( 1, 1,  9, 'Registered', 1, 1, '2025-08-20 10:00:00', '2025-08-20 10:00:00', NULL),
( 2, 1, 10, 'Registered', 1, 1, '2025-08-20 10:01:00', '2025-08-20 10:01:00', NULL),
( 3, 1, 14, 'Registered', 1, 1, '2026-01-14 09:00:00', '2026-01-14 09:00:00', NULL),
( 4, 1, 15, 'Registered', 1, 1, '2026-01-14 09:01:00', '2026-01-14 09:01:00', NULL),
( 5, 1, 19, 'Registered', 5, 4, '2026-07-20 10:00:00', '2026-07-22 09:00:00', NULL),
( 6, 1, 21, 'Registered', 5, 4, '2026-07-20 10:05:00', '2026-07-22 09:01:00', NULL),
( 7, 1, 26, 'Registered', 5, 4, '2026-11-20 10:00:00', '2026-11-22 09:00:00', NULL),
-- Kofi Adjei (BSCS)
( 8, 2,  9, 'Registered', 1, 1, '2025-08-21 10:00:00', '2025-08-21 10:00:00', NULL),
( 9, 2, 10, 'Registered', 1, 1, '2025-08-21 10:01:00', '2025-08-21 10:01:00', NULL),
(10, 2, 14, 'Registered', 1, 1, '2026-01-15 09:00:00', '2026-01-15 09:00:00', NULL),
(11, 2, 15, 'Registered', 1, 1, '2026-01-15 09:01:00', '2026-01-15 09:01:00', NULL),
(12, 2, 19, 'Registered', 5, 4, '2026-07-20 10:10:00', '2026-07-22 09:02:00', NULL),
(13, 2, 23, 'Registered', 4, 8, '2026-07-21 11:00:00', '2026-07-23 14:00:00', NULL),
-- Nana Darko (BSMIS)
(14, 3,  9, 'Registered', 1, 1, '2025-08-21 11:00:00', '2025-08-21 11:00:00', NULL),
(15, 3, 12, 'Registered', 1, 1, '2025-08-21 11:01:00', '2025-08-21 11:01:00', NULL),
(16, 3, 16, 'Registered', 1, 1, '2026-01-15 11:00:00', '2026-01-15 11:00:00', NULL),
(17, 3, 23, 'Registered', 5, 8, '2026-07-21 11:05:00', '2026-07-23 14:01:00', NULL),
(18, 3, 21, 'Dropped',    5, 4, '2026-07-21 11:06:00', '2026-07-22 09:05:00', NULL),
-- Adwoa Sarpong (BSCE)
(19, 4, 10, 'Registered', 1, 1, '2025-08-22 10:00:00', '2025-08-22 10:00:00', NULL),
(20, 4, 13, 'Registered', 1, 1, '2025-08-22 10:01:00', '2025-08-22 10:01:00', NULL),
(21, 4,  9, 'Registered', 1, 1, '2025-08-22 10:02:00', '2025-08-22 10:02:00', NULL),
(22, 4, 18, 'Registered', 1, 1, '2026-01-16 10:00:00', '2026-01-16 10:00:00', NULL),
(23, 4, 21, 'Registered', 6, 4, '2026-07-21 12:00:00', '2026-07-22 09:06:00', NULL),
-- Kwesi Appiah (BSBA)
(24, 5,  4, 'Registered', 1, 1, '2024-08-20 09:00:00', '2024-08-20 09:00:00', NULL),
(25, 5,  3, 'Registered', 1, 1, '2024-08-20 09:01:00', '2024-08-20 09:01:00', NULL),
(26, 5,  8, 'Registered', 1, 1, '2025-01-15 09:00:00', '2025-01-15 09:00:00', NULL),
(27, 5,  7, 'Registered', 1, 1, '2025-01-15 09:01:00', '2025-01-15 09:01:00', NULL),
(28, 5, 17, 'Registered', 1, 1, '2026-01-16 09:00:00', '2026-01-16 09:00:00', NULL),
-- Fatima Ibrahim (BSCS, first year)
(29, 6, 24, 'Registered', 4, 4, '2026-08-10 09:00:00', '2026-08-10 15:00:00', NULL),
(30, 6, 23, 'Registered', 4, 8, '2026-08-10 09:01:00', '2026-08-11 10:00:00', NULL),
-- Emmanuel Osei (BSMIS, finished: on the graduating list)
(31, 7,  1, 'Registered', 1, 1, '2024-08-19 09:00:00', '2024-08-19 09:00:00', NULL),
(32, 7,  2, 'Registered', 1, 1, '2024-08-19 09:01:00', '2024-08-19 09:01:00', NULL),
(33, 7,  3, 'Registered', 1, 1, '2024-08-19 09:02:00', '2024-08-19 09:02:00', NULL),
(34, 7,  4, 'Registered', 1, 1, '2024-08-19 09:03:00', '2024-08-19 09:03:00', NULL),
(35, 7,  5, 'Registered', 1, 1, '2025-01-14 09:00:00', '2025-01-14 09:00:00', NULL),
(36, 7,  7, 'Registered', 1, 1, '2025-01-14 09:01:00', '2025-01-14 09:01:00', NULL),
(37, 7,  8, 'Registered', 1, 1, '2025-01-14 09:02:00', '2025-01-14 09:02:00', NULL),
(38, 7, 11, 'Registered', 1, 1, '2025-08-19 09:00:00', '2025-08-19 09:00:00', NULL),
(39, 7, 15, 'Registered', 1, 1, '2026-01-13 09:00:00', '2026-01-13 09:00:00', NULL),
-- Grace Nkrumah (BSBA, suspended after registering)
(40, 8, 20, 'Registered', 7, 7, '2026-08-12 08:30:00', '2026-08-12 08:35:00', NULL),
-- Samuel Quartey (BSCS, graduated)
(41, 9,  1, 'Registered', 1, 1, '2024-08-19 10:00:00', '2024-08-19 10:00:00', NULL),
(42, 9,  2, 'Registered', 1, 1, '2024-08-19 10:01:00', '2024-08-19 10:01:00', NULL),
(43, 9,  5, 'Registered', 1, 1, '2025-01-14 10:00:00', '2025-01-14 10:00:00', NULL),
(44, 9,  6, 'Registered', 1, 1, '2025-01-14 10:01:00', '2025-01-14 10:01:00', NULL),
(45, 9, 11, 'Registered', 1, 1, '2025-08-19 10:00:00', '2025-08-19 10:00:00', NULL),
(46, 9, 13, 'Registered', 1, 1, '2025-08-19 10:01:00', '2025-08-19 10:01:00', NULL),
(47, 9, 15, 'Registered', 1, 1, '2026-01-13 10:00:00', '2026-01-13 10:00:00', NULL),
(48, 9, 16, 'Registered', 1, 1, '2026-01-13 10:01:00', '2026-01-13 10:01:00', NULL),
(49, 9,  3, 'Registered', 1, 1, '2024-08-19 10:02:00', '2024-08-19 10:02:00', NULL),
-- 2026/2027 Spring requests (registration open now)
(50, 1, 27, 'Approved',   4, 6,    '2026-11-20 10:02:00', '2026-11-24 13:00:00', NULL),
(51, 1, 29, 'Pending',    4, NULL, '2026-11-25 16:00:00', NULL,                  NULL),
(52, 2, 26, 'Approved',   5, 4,    '2026-11-20 10:05:00', '2026-11-22 09:02:00', NULL),
(53, 2, 27, 'Pending',    4, NULL, '2026-11-26 09:30:00', NULL,                  NULL),
(54, 2, 28, 'Withdrawn',  5, NULL, '2026-11-21 13:00:00', '2026-11-21 15:30:00', NULL),
(55, 3, 28, 'Approved',   5, 7,    '2026-11-21 14:00:00', '2026-11-23 10:00:00', NULL),
(56, 3, 30, 'Approved',   5, 4,    '2026-11-21 14:01:00', '2026-11-22 09:10:00', NULL),
(57, 3, 29, 'Rejected',   5, 8,    '2026-11-21 14:02:00', '2026-11-24 11:00:00', 'Complete WRIT111 first'),
(58, 4, 31, 'Approved',   6, 4,    '2026-11-22 08:00:00', '2026-11-22 15:00:00', NULL),
(59, 4, 25, 'Pending',    6, NULL, '2026-11-27 12:00:00', NULL,                  NULL),
(60, 6, 30, 'Approved',   4, 4,    '2026-11-23 09:00:00', '2026-11-23 09:30:00', NULL),
(61, 6, 29, 'Pending',    5, NULL, '2026-11-28 10:00:00', NULL,                  NULL),
(62, 6, 28, 'Pending',    4, NULL, '2026-11-28 10:05:00', NULL,                  NULL);

-- Letter and grade point are filled in by trg_grades_before_insert.
-- entered_by = user id of the lecturer who graded (4..9).
INSERT INTO grades (enrollment_id, score, entered_by) VALUES
( 1, 92, 5), ( 2, 85, 9), ( 3, 88, 4), ( 4, 79, 5),
( 8, 71, 5), ( 9, 66, 9), (10, 74, 4), (11, 62, 5),
(14, 58, 5), (15, 77, 7), (16, 81, 8),
(19, 90, 9), (20, 83, 6), (21, 76, 5), (22, 68, 9),
(24, 72, 7), (25, 65, 8), (26, 70, 7), (27, 58, 8), (28, 44, 7),
(31, 88, 4), (32, 81, 9), (33, 79, 8), (34, 86, 7), (35, 84, 4),
(36, 77, 8), (37, 91, 7), (38, 80, 4), (39, 87, 5),
(41, 75, 4), (42, 70, 9), (43, 68, 4), (44, 72, 6), (45, 66, 4),
(46, 64, 6), (47, 74, 5), (48, 80, 8), (49, 78, 8);

-- -----------------------------------------------------------------------------
-- Fees: every programme is billed tuition + student services each semester;
-- computing programmes add a lab fee, business adds case materials.
-- -----------------------------------------------------------------------------
INSERT INTO fee_items (programme_id, semester_id, description, amount)
SELECT p.programme_id, s.semester_id, 'Tuition',
       CASE WHEN s.semester_id <= 2 THEN 23000.00 WHEN s.semester_id <= 4 THEN 24000.00 ELSE 25000.00 END
FROM programmes p CROSS JOIN semesters s;

INSERT INTO fee_items (programme_id, semester_id, description, amount)
SELECT p.programme_id, s.semester_id, 'Student services',
       CASE WHEN s.semester_id <= 2 THEN 1300.00 WHEN s.semester_id <= 4 THEN 1400.00 ELSE 1500.00 END
FROM programmes p CROSS JOIN semesters s;

INSERT INTO fee_items (programme_id, semester_id, description, amount)
SELECT p.programme_id, s.semester_id, 'Computing lab fee', IF(s.semester_id <= 4, 750.00, 800.00)
FROM programmes p CROSS JOIN semesters s
WHERE p.programme_id IN (1, 2, 3) AND s.semester_id >= 3;

INSERT INTO fee_items (programme_id, semester_id, description, amount)
SELECT 4, s.semester_id, 'Business case materials', 600.00
FROM semesters s WHERE s.semester_id >= 5;

-- Totals per semester: sem 1-2 = 24,300; sem 3-4 = 26,150 (computing) / 25,400 (others);
-- sem 5-6 = 27,300 (computing) / 27,100 (business) / 26,500 (economics).
-- recorded_by: 2 = yboakye (Finance), 1 = admin (Registrar)
INSERT INTO fee_payments (student_id, semester_id, amount, payment_date, method, receipt_no, recorded_by) VALUES
(7, 1, 24300.00, '2024-08-15', 'Bank',        'BNK-24001', 2),
(9, 1, 24300.00, '2024-08-16', 'Bank',        'BNK-24002', 2),
(5, 1, 24300.00, '2024-08-18', 'MobileMoney', 'MOMO-2401', 2),
(7, 2, 24300.00, '2025-01-10', 'Bank',        'BNK-25001', 2),
(9, 2, 12150.00, '2025-01-10', 'Scholarship', 'SCH-0007',  2),
(9, 2, 12150.00, '2025-01-12', 'Cash',        'RCPT-1102', 2),
(5, 2, 24300.00, '2025-01-13', 'MobileMoney', 'MOMO-2502', 2),
(1, 3, 26150.00, '2025-08-14', 'Bank',        'BNK-25101', 2),
(2, 3, 26150.00, '2025-08-15', 'Card',        'CARD-5521', 2),
(3, 3, 26150.00, '2025-08-15', 'Bank',        'BNK-25102', 2),
(4, 3, 26150.00, '2025-08-16', 'MobileMoney', 'MOMO-2531', 2),
(5, 3, 25400.00, '2025-08-16', 'MobileMoney', 'MOMO-2532', 2),
(7, 3, 26150.00, '2025-08-17', 'Bank',        'BNK-25103', 2),
(9, 3, 26150.00, '2025-08-17', 'Bank',        'BNK-25104', 2),
(8, 3, 25400.00, '2025-08-18', 'Bank',        'BNK-25105', 2),
(1, 4, 26150.00, '2026-01-12', 'Bank',        'BNK-26001', 2),
(2, 4, 26150.00, '2026-01-12', 'Card',        'CARD-6011', 2),
(3, 4, 26150.00, '2026-01-13', 'Bank',        'BNK-26002', 2),
(4, 4, 26150.00, '2026-01-13', 'MobileMoney', 'MOMO-2641', 2),
(5, 4, 25400.00, '2026-01-14', 'MobileMoney', 'MOMO-2642', 2),
(7, 4, 26150.00, '2026-01-14', 'Bank',        'BNK-26003', 2),
(9, 4, 26150.00, '2026-01-15', 'Bank',        'BNK-26004', 2),
(8, 4, 20000.00, '2026-01-15', 'Cash',        'RCPT-2207', 2),
(1, 5, 27300.00, '2026-08-12', 'Bank',        'BNK-88231', 1),
(2, 5, 15000.00, '2026-08-13', 'MobileMoney', 'MOMO-5521', 1),
(3, 5, 27300.00, '2026-08-13', 'Bank',        'BNK-88240', 2),
(4, 5, 20000.00, '2026-08-14', 'MobileMoney', 'MOMO-5530', 2),
(5, 5, 27100.00, '2026-08-14', 'Card',        'CARD-7120', 2),
(6, 5, 27300.00, '2026-08-15', 'Scholarship', 'SCH-0031',  2),
(7, 5, 27300.00, '2026-08-15', 'Bank',        'BNK-88251', 2),
(1, 6, 10000.00, '2026-12-01', 'MobileMoney', 'MOMO-6001', 2),
(6, 6,  5000.00, '2026-12-02', 'Cash',        'RCPT-3001', 2);

-- -----------------------------------------------------------------------------
-- Audit trail (a few historical entries; the app and triggers add more)
-- -----------------------------------------------------------------------------
INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value, logged_at) VALUES
( 1, 'CREATE',   'students',     6,  NULL,         'Fatima Ibrahim (2026-0001)', '2026-08-05 09:00:00'),
( 1, 'UPDATE',   'semesters',    5,  'closed',     'registration open',          '2026-08-01 08:00:00'),
( 1, 'UPDATE',   'semesters',    5,  'open',       'registration closed',        '2026-09-07 17:00:00'),
( 1, 'UPDATE',   'students',     8,  'Active',     'Suspended',                  '2026-10-02 10:30:00'),
( 1, 'UPDATE',   'semesters',    6,  'closed',     'registration open',          '2026-11-15 08:00:00'),
( 5, 'REQUEST',  'enrollments',  7,  NULL,         'Pending: 2025-0001 CS415',   '2026-11-20 10:00:00'),
( 4, 'APPROVE',  'enrollments',  7,  'Pending',    'Approved',                   '2026-11-22 09:00:00'),
( 8, 'REJECT',   'enrollments',  57, 'Pending',    'Rejected: Complete WRIT111 first', '2026-11-24 11:00:00'),
(10, 'REGISTER', 'enrollments',  7,  'Approved',   'Registered',                 '2026-12-01 08:00:00'),
( 2, 'CREATE',   'fee_payments', 31, NULL,         'MOMO-6001 GHS 10000.00',     '2026-12-01 09:00:00'),
( 4, 'CREATE',   'grades',       3,  NULL,         '88.00 (A)',                  '2026-05-20 16:00:00');

SET @uarms_seeding = 0;
