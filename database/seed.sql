-- =============================================================================
-- UARMS sample data. Run AFTER schema.sql:
--     mysql -u root -p uarms < database/seed.sql
--
-- Every table gets realistic rows so each screen and report has something to
-- show. Explicit ids are used so the relationships below are easy to follow.
--
-- Demo logins (change before any real use):
--   Admin    admin, yboakye, equaye                                  / admin123
--   Faculty  kmensah (head CS), kampofo (head ENG), afrimpong (head BA),
--            sagbeko (head HSS), easante, dtetteh                    / faculty123
--   Student  aowusu, kadjei, ndarko, asarpong, kappiah, fibrahim,
--            eosei, gnkrumah (suspended), squartey (graduated)        / student123
--
-- Course approval demo (Spring 2027, registration OPEN):
--   * aowusu has CS415 (registered) and MATH221 (approved, not yet registered)
--   * every head of department has Pending requests to approve or reject
--   * ndarko has a Rejected request (ECON101)
-- =============================================================================
USE uarms;

-- -----------------------------------------------------------------------------
-- Grading rules
-- -----------------------------------------------------------------------------
INSERT INTO grade_scale (letter, min_score, max_score, grade_point) VALUES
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
('First Class',          3.60, 4.00, 1),
('Second Class Upper',   3.00, 3.59, 2),
('Second Class Lower',   2.50, 2.99, 3),
('Third Class',          2.00, 2.49, 4),
('Pass',                 1.00, 1.99, 5);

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
INSERT INTO programmes (programme_id, department_id, code, name, degree_type, duration_years, required_credits) VALUES
(1, 1, 'BSCS',  'Computer Science',               'BSc', 4, 8.0),
(2, 1, 'BSMIS', 'Management Information Systems', 'BSc', 4, 8.0),
(3, 2, 'BSCE',  'Computer Engineering',           'BSc', 4, 8.0),
(4, 3, 'BSBA',  'Business Administration',        'BSc', 4, 8.0),
(5, 4, 'BAECO', 'Economics',                      'BA',  4, 8.0);

-- -----------------------------------------------------------------------------
-- People
-- -----------------------------------------------------------------------------
INSERT INTO persons (person_id, first_name, middle_name, last_name, date_of_birth, gender, nationality, email, phone, address, person_type) VALUES
( 1, 'Ama',     NULL,     'Boateng',  '1982-03-14', 'Female', 'Ghanaian', 'registry@uarms.local',  '+233200000001', 'Registry Block, Berekuso',      'Admin'),
( 2, 'Kwame',   'Asare',  'Mensah',   '1978-07-02', 'Male',   'Ghanaian', 'kmensah@uarms.local',   '+233200000002', 'Faculty Housing 4, Berekuso',   'Faculty'),
( 3, 'Esi',     NULL,     'Asante',   '1989-11-20', 'Female', 'Ghanaian', 'easante@uarms.local',   '+233200000003', '12 Oak Street, Accra',          'Faculty'),
( 4, 'Abena',   'Serwaa', 'Owusu',    '2006-05-09', 'Female', 'Ghanaian', 'aowusu@uarms.local',    '+233200000004', 'Hostel A, Room 12',             'Student'),
( 5, 'Kofi',    NULL,     'Adjei',    '2005-12-01', 'Male',   'Ghanaian', 'kadjei@uarms.local',    '+233200000005', 'Hostel B, Room 3',              'Student'),
( 6, 'Nana',    'Kwaku',  'Darko',    '2006-02-17', 'Male',   'Nigerian', 'ndarko@uarms.local',    '+233200000006', 'Hostel C, Room 21',             'Student'),
( 7, 'Yaw',     NULL,     'Boakye',   '1985-09-30', 'Male',   'Ghanaian', 'finance@uarms.local',   '+233200000007', 'Finance Office, Berekuso',      'Admin'),
( 8, 'Efua',    NULL,     'Quaye',    '1990-01-25', 'Female', 'Ghanaian', 'admissions@uarms.local','+233200000008', 'Admissions Office, Berekuso',   'Admin'),
( 9, 'Kojo',    NULL,     'Ampofo',   '1975-04-11', 'Male',   'Ghanaian', 'kampofo@uarms.local',   '+233200000009', 'Faculty Housing 1, Berekuso',   'Faculty'),
(10, 'Akosua',  NULL,     'Frimpong', '1972-08-19', 'Female', 'Ghanaian', 'afrimpong@uarms.local', '+233200000010', '7 Ring Road, Accra',            'Faculty'),
(11, 'Selorm',  NULL,     'Agbeko',   '1981-06-06', 'Male',   'Togolese', 'sagbeko@uarms.local',   '+233200000011', 'Faculty Housing 9, Berekuso',   'Faculty'),
(12, 'Daniel',  'Nii',    'Tetteh',   '1991-10-15', 'Male',   'Ghanaian', 'dtetteh@uarms.local',   '+233200000012', '3 Palm Avenue, Tema',           'Faculty'),
(13, 'Adwoa',   NULL,     'Sarpong',  '2006-07-23', 'Female', 'Ghanaian', 'asarpong@uarms.local',  '+233200000013', 'Hostel A, Room 30',             'Student'),
(14, 'Kwesi',   NULL,     'Appiah',   '2005-03-03', 'Male',   'Ghanaian', 'kappiah@uarms.local',   '+233200000014', 'Hostel D, Room 8',              'Student'),
(15, 'Fatima',  NULL,     'Ibrahim',  '2007-09-12', 'Female', 'Ghanaian', 'fibrahim@uarms.local',  '+233200000015', 'Hostel B, Room 17',             'Student'),
(16, 'Emmanuel',NULL,     'Osei',     '2003-11-28', 'Male',   'Ghanaian', 'eosei@uarms.local',     '+233200000016', 'Off-campus, Kwabenya',          'Student'),
(17, 'Grace',   'Afua',   'Nkrumah',  '2006-04-14', 'Female', 'Ghanaian', 'gnkrumah@uarms.local',  '+233200000017', 'Hostel C, Room 5',              'Student'),
(18, 'Samuel',  NULL,     'Quartey',  '2002-12-09', 'Male',   'Ghanaian', 'squartey@uarms.local',  '+233200000018', 'Off-campus, Madina',            'Student');

INSERT INTO admin_staff (person_id, staff_number, office, position, hire_date) VALUES
(1, 'ADM-001', 'Registry',   'Registrar',           '2018-08-01'),
(7, 'ADM-002', 'Finance',    'Finance Officer',     '2019-02-11'),
(8, 'ADM-003', 'Admissions', 'Admissions Officer',  '2022-06-20');

INSERT INTO faculty (person_id, staff_number, department_id, academic_rank, highest_qualification, specialization, hire_date) VALUES
( 2, 'FAC-001', 1, 'Senior Lecturer',     'PhD Computer Science',     'Software Engineering',   '2015-01-10'),
( 3, 'FAC-002', 1, 'Lecturer',            'MSc Data Science',         'Databases',              '2020-09-01'),
( 9, 'FAC-003', 2, 'Associate Professor', 'PhD Electrical Engineering','Digital Systems',       '2012-08-15'),
(10, 'FAC-004', 3, 'Professor',           'PhD Business Administration','Strategy and Marketing','2010-01-05'),
(11, 'FAC-005', 4, 'Senior Lecturer',     'PhD Economics',            'Development Economics',  '2016-08-22'),
(12, 'FAC-006', 2, 'Lecturer',            'MPhil Mathematics',        'Applied Mathematics',    '2021-01-11');

-- Heads of department approve the courses lecturers assign to students.
UPDATE departments SET head_faculty_id =  2 WHERE department_id = 1;  -- CS : Kwame Mensah
UPDATE departments SET head_faculty_id =  9 WHERE department_id = 2;  -- ENG: Kojo Ampofo
UPDATE departments SET head_faculty_id = 10 WHERE department_id = 3;  -- BA : Akosua Frimpong
UPDATE departments SET head_faculty_id = 11 WHERE department_id = 4;  -- HSS: Selorm Agbeko

INSERT INTO students (person_id, student_number, programme_id, admission_year, expected_grad_year, previous_school, guardian_name, guardian_phone, status) VALUES
( 4, '2025-0001', 1, 2025, 2029, 'Wesley Girls High School',  'Mr. Owusu',     '+233240000004', 'Active'),
( 5, '2025-0002', 1, 2025, 2029, 'Achimota School',           'Mrs. Adjei',    '+233240000005', 'Active'),
( 6, '2025-0003', 2, 2025, 2029, 'Kings College Lagos',       'Mr. Darko',     '+234800000006', 'Active'),
(13, '2025-0004', 3, 2025, 2029, 'Mfantsipim School',         'Mrs. Sarpong',  '+233240000013', 'Active'),
(14, '2024-0001', 4, 2024, 2028, 'Prempeh College',           'Mr. Appiah',    '+233240000014', 'Active'),
(15, '2026-0001', 1, 2026, 2030, 'Tamale Senior High School', 'Alhaji Ibrahim','+233240000015', 'Active'),
(16, '2022-0001', 2, 2022, 2026, 'Presbyterian Boys SHS',     'Mrs. Osei',     '+233240000016', 'Active'),
(17, '2025-0005', 4, 2025, 2029, 'Aburi Girls SHS',           'Mr. Nkrumah',   '+233240000017', 'Suspended'),
(18, '2022-0002', 1, 2022, 2026, 'St. Augustine''s College',  'Mrs. Quartey',  '+233240000018', 'Graduated');

-- Accounts: hash = SHA2(CONCAT(salt, password), 256)
-- (The app generates random salts; fixed ones are used here so the script is repeatable.)
INSERT INTO user_accounts (person_id, username, password_salt, password_hash, role, is_active, last_login) VALUES
( 1, 'admin',     MD5('salt-admin'),     SHA2(CONCAT(MD5('salt-admin'),     'admin123'),   256), 'Admin',   TRUE,  '2026-12-05 09:12:00'),
( 7, 'yboakye',   MD5('salt-yboakye'),   SHA2(CONCAT(MD5('salt-yboakye'),   'admin123'),   256), 'Admin',   TRUE,  '2026-12-04 14:30:00'),
( 8, 'equaye',    MD5('salt-equaye'),    SHA2(CONCAT(MD5('salt-equaye'),    'admin123'),   256), 'Admin',   TRUE,  NULL),
( 2, 'kmensah',   MD5('salt-kmensah'),   SHA2(CONCAT(MD5('salt-kmensah'),   'faculty123'), 256), 'Faculty', TRUE,  '2026-12-05 11:02:00'),
( 3, 'easante',   MD5('salt-easante'),   SHA2(CONCAT(MD5('salt-easante'),   'faculty123'), 256), 'Faculty', TRUE,  '2026-12-03 08:45:00'),
( 9, 'kampofo',   MD5('salt-kampofo'),   SHA2(CONCAT(MD5('salt-kampofo'),   'faculty123'), 256), 'Faculty', TRUE,  NULL),
(10, 'afrimpong', MD5('salt-afrimpong'), SHA2(CONCAT(MD5('salt-afrimpong'), 'faculty123'), 256), 'Faculty', TRUE,  NULL),
(11, 'sagbeko',   MD5('salt-sagbeko'),   SHA2(CONCAT(MD5('salt-sagbeko'),   'faculty123'), 256), 'Faculty', TRUE,  NULL),
(12, 'dtetteh',   MD5('salt-dtetteh'),   SHA2(CONCAT(MD5('salt-dtetteh'),   'faculty123'), 256), 'Faculty', TRUE,  NULL),
( 4, 'aowusu',    MD5('salt-aowusu'),    SHA2(CONCAT(MD5('salt-aowusu'),    'student123'), 256), 'Student', TRUE,  '2026-12-02 19:20:00'),
( 5, 'kadjei',    MD5('salt-kadjei'),    SHA2(CONCAT(MD5('salt-kadjei'),    'student123'), 256), 'Student', TRUE,  NULL),
( 6, 'ndarko',    MD5('salt-ndarko'),    SHA2(CONCAT(MD5('salt-ndarko'),    'student123'), 256), 'Student', TRUE,  NULL),
(13, 'asarpong',  MD5('salt-asarpong'),  SHA2(CONCAT(MD5('salt-asarpong'),  'student123'), 256), 'Student', TRUE,  NULL),
(14, 'kappiah',   MD5('salt-kappiah'),   SHA2(CONCAT(MD5('salt-kappiah'),   'student123'), 256), 'Student', TRUE,  NULL),
(15, 'fibrahim',  MD5('salt-fibrahim'),  SHA2(CONCAT(MD5('salt-fibrahim'),  'student123'), 256), 'Student', TRUE,  NULL),
(16, 'eosei',     MD5('salt-eosei'),     SHA2(CONCAT(MD5('salt-eosei'),     'student123'), 256), 'Student', TRUE,  NULL),
(17, 'gnkrumah',  MD5('salt-gnkrumah'),  SHA2(CONCAT(MD5('salt-gnkrumah'),  'student123'), 256), 'Student', FALSE, NULL),
(18, 'squartey',  MD5('salt-squartey'),  SHA2(CONCAT(MD5('salt-squartey'),  'student123'), 256), 'Student', TRUE,  NULL);

-- -----------------------------------------------------------------------------
-- Catalogue
-- -----------------------------------------------------------------------------
INSERT INTO courses (course_id, code, title, credits, department_id, description, is_active) VALUES
( 1, 'CS112',   'Computer Programming for CS',        1.0, 1, 'Problem solving and programming in Python.', TRUE),
( 2, 'CS213',   'Object-Oriented Programming',        1.0, 1, 'Classes, inheritance and polymorphism in Java.', TRUE),
( 3, 'CS313',   'Intermediate Computer Programming',  1.0, 1, 'C++, memory management, templates and databases.', TRUE),
( 4, 'CS341',   'Database Systems',                   1.0, 1, 'Relational design, SQL and transactions.', TRUE),
( 5, 'MATH141', 'Calculus I',                         1.0, 2, 'Limits, derivatives and integrals.', TRUE),
( 6, 'BA101',   'Foundations of Business',            1.0, 3, 'How organisations create value.', TRUE),
( 7, 'CS221',   'Data Structures and Algorithms',     1.0, 1, 'Lists, trees, graphs, sorting and complexity.', TRUE),
( 8, 'ENG211',  'Digital Logic Design',               1.0, 2, 'Boolean algebra, gates and sequential circuits.', TRUE),
( 9, 'MATH221', 'Linear Algebra',                     1.0, 2, 'Vectors, matrices and linear transformations.', TRUE),
(10, 'BA202',   'Principles of Accounting',           1.0, 3, 'Financial statements and bookkeeping.', TRUE),
(11, 'BA305',   'Marketing Management',               1.0, 3, 'Markets, customers and the marketing mix.', TRUE),
(12, 'SOC101',  'Leadership Seminar I',               0.5, 4, 'Ethics, citizenship and leadership.', TRUE),
(13, 'ECON101', 'Principles of Microeconomics',       1.0, 4, 'Supply, demand and market structures.', TRUE),
(14, 'WRIT111', 'Written and Oral Communication',     1.0, 4, 'Academic writing and public speaking.', TRUE),
(15, 'CS415',   'Software Engineering',               1.0, 1, 'Team projects, requirements, testing and design.', TRUE),
(16, 'CS199',   'Introduction to Visual Basic',       1.0, 1, 'Retired course kept for old transcripts.', FALSE);

INSERT INTO programme_courses (programme_id, course_id, is_core, recommended_year) VALUES
-- BSc Computer Science
(1, 1, TRUE, 1), (1, 5, TRUE, 1), (1, 14, TRUE, 1), (1, 2, TRUE, 2), (1, 7, TRUE, 2),
(1, 9, TRUE, 2), (1, 3, TRUE, 3), (1, 4, TRUE, 3), (1, 15, TRUE, 4), (1, 12, FALSE, 1),
-- BSc Management Information Systems
(2, 1, TRUE, 1), (2, 6, TRUE, 1), (2, 14, TRUE, 1), (2, 2, TRUE, 2), (2, 7, FALSE, 2),
(2, 10, TRUE, 2), (2, 4, TRUE, 3), (2, 13, FALSE, 2), (2, 12, FALSE, 1),
-- BSc Computer Engineering
(3, 1, TRUE, 1), (3, 5, TRUE, 1), (3, 8, TRUE, 2), (3, 9, TRUE, 2), (3, 2, TRUE, 2),
(3, 7, TRUE, 2), (3, 4, FALSE, 3),
-- BSc Business Administration
(4, 6, TRUE, 1), (4, 14, TRUE, 1), (4, 13, TRUE, 1), (4, 10, TRUE, 2), (4, 11, TRUE, 3),
-- BA Economics
(5, 13, TRUE, 1), (5, 14, TRUE, 1), (5, 5, TRUE, 1), (5, 9, FALSE, 2), (5, 6, FALSE, 1);

INSERT INTO semesters (semester_id, academic_year, term, start_date, end_date, registration_open) VALUES
(1, '2024/2025', 'Fall',   '2024-08-26', '2024-12-13', FALSE),
(2, '2024/2025', 'Spring', '2025-01-20', '2025-05-16', FALSE),
(3, '2025/2026', 'Fall',   '2025-08-25', '2025-12-15', FALSE),
(4, '2025/2026', 'Spring', '2026-01-19', '2026-05-15', FALSE),
(5, '2026/2027', 'Fall',   '2026-08-24', '2026-12-14', FALSE),  -- current semester (in progress)
(6, '2026/2027', 'Spring', '2027-01-18', '2027-05-14', TRUE);   -- registration open now

INSERT INTO course_offerings (offering_id, course_id, semester_id, faculty_id, section, capacity) VALUES
-- 2024/2025 Fall
( 1,  1, 1,  2, 'A', 60), ( 2,  5, 1, 12, 'A', 80), ( 3, 14, 1, 11, 'A', 60), ( 4,  6, 1, 10, 'A', 60),
-- 2024/2025 Spring
( 5,  2, 2,  2, 'A', 60), ( 6,  9, 2,  9, 'A', 60), ( 7, 13, 2, 11, 'A', 70), ( 8, 10, 2, 10, 'A', 60),
-- 2025/2026 Fall
( 9,  1, 3,  3, 'A', 60), (10,  5, 3, 12, 'A', 80), (11,  7, 3,  2, 'A', 50), (12,  6, 3, 10, 'A', 60),
(13,  8, 3,  9, 'A', 40),
-- 2025/2026 Spring
(14,  2, 4,  2, 'A', 60), (15,  4, 4,  3, 'A', 50), (16, 12, 4, 11, 'A', 90), (17, 11, 4, 10, 'A', 60),
(18,  9, 4, 12, 'A', 60),
-- 2026/2027 Fall (current)
(19,  3, 5,  2, 'A', 60), (20,  6, 5, 10, 'A', 60), (21,  7, 5,  3, 'A', 50), (22,  8, 5,  9, 'A', 40),
(23, 14, 5, 11, 'A', 60), (24,  1, 5,  3, 'A', 60),
-- 2026/2027 Spring (registration open; CS213 has two sections)
(25,  4, 6,  3, 'A', 50), (26, 15, 6,  2, 'A', 40), (27,  9, 6, 12, 'A', 60), (28, 10, 6, 10, 'A', 60),
(29, 13, 6, 11, 'A', 70), (30,  2, 6,  2, 'A', 40), (31,  2, 6,  3, 'B', 30), (32,  5, 6, NULL, 'A', 80);

-- -----------------------------------------------------------------------------
-- Course approvals: lecturer assigns, head of the course's department decides
-- -----------------------------------------------------------------------------
INSERT INTO course_approvals (student_id, course_id, semester_id, assigned_by, assigned_at, status, reviewed_by, reviewed_at, remarks) VALUES
-- 2026/2027 Fall: everything students are registered for was approved first
( 4,  3, 5,  3, '2026-07-20 10:00:00', 'Approved',  2, '2026-07-22 09:00:00', 'Core year-2 course'),
( 4,  7, 5,  3, '2026-07-20 10:05:00', 'Approved',  2, '2026-07-22 09:01:00', NULL),
( 5,  3, 5,  3, '2026-07-20 10:10:00', 'Approved',  2, '2026-07-22 09:02:00', NULL),
( 5, 14, 5,  2, '2026-07-21 11:00:00', 'Approved', 11, '2026-07-23 14:00:00', NULL),
( 6, 14, 5,  3, '2026-07-21 11:05:00', 'Approved', 11, '2026-07-23 14:01:00', NULL),
( 6,  7, 5,  3, '2026-07-21 11:06:00', 'Approved',  2, '2026-07-22 09:05:00', 'Elective'),
(13,  7, 5,  9, '2026-07-21 12:00:00', 'Approved',  2, '2026-07-22 09:06:00', NULL),
(15,  1, 5,  2, '2026-08-10 09:00:00', 'Approved',  2, '2026-08-10 15:00:00', 'First-year core'),
(15, 14, 5,  2, '2026-08-10 09:01:00', 'Approved', 11, '2026-08-11 10:00:00', 'First-year core'),
(17,  6, 5, 10, '2026-08-12 08:30:00', 'Approved', 10, '2026-08-12 08:35:00', NULL),
-- 2026/2027 Spring (registration open now)
( 4, 15, 6,  3, '2026-11-20 10:00:00', 'Approved',  2, '2026-11-22 09:00:00', 'Final-year core'),
( 4,  9, 6,  2, '2026-11-20 10:02:00', 'Approved',  9, '2026-11-24 13:00:00', NULL),
( 4, 13, 6,  2, '2026-11-25 16:00:00', 'Pending',   NULL, NULL,              'Elective outside the major'),
( 5, 15, 6,  3, '2026-11-20 10:05:00', 'Approved',  2, '2026-11-22 09:02:00', NULL),
( 5,  9, 6,  2, '2026-11-26 09:30:00', 'Pending',   NULL, NULL,              NULL),
( 6, 10, 6,  3, '2026-11-21 14:00:00', 'Approved', 10, '2026-11-23 10:00:00', 'MIS core'),
( 6,  2, 6,  3, '2026-11-21 14:01:00', 'Approved',  2, '2026-11-22 09:10:00', NULL),
( 6, 13, 6,  3, '2026-11-21 14:02:00', 'Rejected', 11, '2026-11-24 11:00:00', 'Complete WRIT111 first'),
(13,  2, 6,  9, '2026-11-22 08:00:00', 'Approved',  2, '2026-11-22 15:00:00', NULL),
(13,  4, 6,  9, '2026-11-27 12:00:00', 'Pending',   NULL, NULL,              'CE elective'),
(15,  2, 6,  2, '2026-11-23 09:00:00', 'Approved',  2, '2026-11-23 09:30:00', NULL),
(15,  9, 6,  3, '2026-11-28 10:00:00', 'Pending',   NULL, NULL,              NULL),
(15, 10, 6,  2, '2026-11-28 10:05:00', 'Pending',   NULL, NULL,              'Minor in business');

-- -----------------------------------------------------------------------------
-- Enrolments and grades
-- -----------------------------------------------------------------------------
INSERT INTO enrollments (enrollment_id, student_id, offering_id, enrolled_on, status) VALUES
-- Abena Owusu (BSCS)
( 1,  4,  9, '2025-08-20 10:00:00', 'Completed'), ( 2,  4, 10, '2025-08-20 10:01:00', 'Completed'),
( 3,  4, 14, '2026-01-14 09:00:00', 'Completed'), ( 4,  4, 15, '2026-01-14 09:01:00', 'Completed'),
( 5,  4, 19, '2026-08-18 12:00:00', 'Registered'),( 6,  4, 21, '2026-08-18 12:01:00', 'Registered'),
( 7,  4, 26, '2026-12-01 08:00:00', 'Registered'),
-- Kofi Adjei (BSCS)
( 8,  5,  9, '2025-08-21 10:00:00', 'Completed'), ( 9,  5, 10, '2025-08-21 10:01:00', 'Completed'),
(10,  5, 14, '2026-01-15 09:00:00', 'Completed'), (11,  5, 15, '2026-01-15 09:01:00', 'Completed'),
(12,  5, 19, '2026-08-19 12:00:00', 'Registered'),(13,  5, 23, '2026-08-19 12:01:00', 'Registered'),
-- Nana Darko (BSMIS)
(14,  6,  9, '2025-08-21 11:00:00', 'Completed'), (15,  6, 12, '2025-08-21 11:01:00', 'Completed'),
(16,  6, 16, '2026-01-15 11:00:00', 'Completed'), (17,  6, 23, '2026-08-19 13:00:00', 'Registered'),
(18,  6, 21, '2026-08-19 13:01:00', 'Dropped'),
-- Adwoa Sarpong (BSCE)
(19, 13, 10, '2025-08-22 10:00:00', 'Completed'), (20, 13, 13, '2025-08-22 10:01:00', 'Completed'),
(21, 13,  9, '2025-08-22 10:02:00', 'Completed'), (22, 13, 18, '2026-01-16 10:00:00', 'Completed'),
(23, 13, 21, '2026-08-20 10:00:00', 'Registered'),
-- Kwesi Appiah (BSBA)
(24, 14,  4, '2024-08-20 09:00:00', 'Completed'), (25, 14,  3, '2024-08-20 09:01:00', 'Completed'),
(26, 14,  8, '2025-01-15 09:00:00', 'Completed'), (27, 14,  7, '2025-01-15 09:01:00', 'Completed'),
(28, 14, 17, '2026-01-16 09:00:00', 'Completed'),
-- Fatima Ibrahim (BSCS, first year)
(29, 15, 24, '2026-08-20 09:00:00', 'Registered'),(30, 15, 23, '2026-08-20 09:01:00', 'Registered'),
-- Emmanuel Osei (BSMIS, finished: on the graduating list)
(31, 16,  1, '2024-08-19 09:00:00', 'Completed'), (32, 16,  2, '2024-08-19 09:01:00', 'Completed'),
(33, 16,  3, '2024-08-19 09:02:00', 'Completed'), (34, 16,  4, '2024-08-19 09:03:00', 'Completed'),
(35, 16,  5, '2025-01-14 09:00:00', 'Completed'), (36, 16,  7, '2025-01-14 09:01:00', 'Completed'),
(37, 16,  8, '2025-01-14 09:02:00', 'Completed'), (38, 16, 11, '2025-08-19 09:00:00', 'Completed'),
(39, 16, 15, '2026-01-13 09:00:00', 'Completed'),
-- Grace Nkrumah (BSBA, suspended after registering)
(40, 17, 20, '2026-08-21 09:00:00', 'Registered'),
-- Samuel Quartey (BSCS, graduated)
(41, 18,  1, '2024-08-19 10:00:00', 'Completed'), (42, 18,  2, '2024-08-19 10:01:00', 'Completed'),
(43, 18,  5, '2025-01-14 10:00:00', 'Completed'), (44, 18,  6, '2025-01-14 10:01:00', 'Completed'),
(45, 18, 11, '2025-08-19 10:00:00', 'Completed'), (46, 18, 13, '2025-08-19 10:01:00', 'Completed'),
(47, 18, 15, '2026-01-13 10:00:00', 'Completed'), (48, 18, 16, '2026-01-13 10:01:00', 'Completed'),
(49, 18,  3, '2024-08-19 10:02:00', 'Completed');

-- The letter is filled in from grade_scale by trg_grades_letter_ins ('F' is a placeholder).
INSERT INTO grades (enrollment_id, score, letter, graded_by) VALUES
( 1, 92, 'F',  3), ( 2, 85, 'F', 12), ( 3, 88, 'F',  2), ( 4, 79, 'F',  3),
( 8, 71, 'F',  3), ( 9, 66, 'F', 12), (10, 74, 'F',  2), (11, 62, 'F',  3),
(14, 58, 'F',  3), (15, 77, 'F', 10), (16, 81, 'F', 11),
(19, 90, 'F', 12), (20, 83, 'F',  9), (21, 76, 'F',  3), (22, 68, 'F', 12),
(24, 72, 'F', 10), (25, 65, 'F', 11), (26, 70, 'F', 10), (27, 58, 'F', 11), (28, 44, 'F', 10),
(31, 88, 'F',  2), (32, 81, 'F', 12), (33, 79, 'F', 11), (34, 86, 'F', 10), (35, 84, 'F',  2),
(36, 77, 'F', 11), (37, 91, 'F', 10), (38, 80, 'F',  2), (39, 87, 'F',  3),
(41, 75, 'F',  2), (42, 70, 'F', 12), (43, 68, 'F',  2), (44, 72, 'F',  9), (45, 66, 'F',  2),
(46, 64, 'F',  9), (47, 74, 'F',  3), (48, 80, 'F', 11), (49, 78, 'F', 11);

-- -----------------------------------------------------------------------------
-- Fees (NULL programme = billed to every student)
-- -----------------------------------------------------------------------------
INSERT INTO fee_items (programme_id, semester_id, description, amount) VALUES
(NULL, 1, 'Tuition',              23000.00), (NULL, 1, 'Student services', 1300.00),
(NULL, 2, 'Tuition',              23000.00), (NULL, 2, 'Student services', 1300.00),
(NULL, 3, 'Tuition',              24000.00), (NULL, 3, 'Student services', 1400.00),
(1,    3, 'Computing lab fee',      750.00), (2,    3, 'Computing lab fee',  750.00), (3, 3, 'Computing lab fee', 750.00),
(NULL, 4, 'Tuition',              24000.00), (NULL, 4, 'Student services', 1400.00),
(1,    4, 'Computing lab fee',      750.00), (2,    4, 'Computing lab fee',  750.00), (3, 4, 'Computing lab fee', 750.00),
(NULL, 5, 'Tuition',              25000.00), (NULL, 5, 'Student services', 1500.00),
(1,    5, 'Computing lab fee',      800.00), (2,    5, 'Computing lab fee',  800.00), (3, 5, 'Computing lab fee', 800.00),
(4,    5, 'Business case materials', 600.00),
(NULL, 6, 'Tuition',              25000.00), (NULL, 6, 'Student services', 1500.00),
(1,    6, 'Computing lab fee',      800.00), (2,    6, 'Computing lab fee',  800.00), (3, 6, 'Computing lab fee', 800.00),
(4,    6, 'Business case materials', 600.00);

-- Totals per semester: sem 1-2 = 24,300; sem 3-4 = 26,150 (computing) / 25,400 (business);
-- sem 5-6 = 27,300 (computing) / 27,100 (business).
INSERT INTO fee_payments (student_id, semester_id, amount, method, reference, paid_on, recorded_by) VALUES
(16, 1, 24300.00, 'Bank',        'BNK-24001', '2024-08-15 10:00:00', 7),
(18, 1, 24300.00, 'Bank',        'BNK-24002', '2024-08-16 10:00:00', 7),
(14, 1, 24300.00, 'MobileMoney', 'MOMO-2401', '2024-08-18 10:00:00', 7),
(16, 2, 24300.00, 'Bank',        'BNK-25001', '2025-01-10 10:00:00', 7),
(18, 2, 12150.00, 'Scholarship', 'SCH-0007',  '2025-01-10 11:00:00', 7),
(18, 2, 12150.00, 'Cash',        'RCPT-1102', '2025-01-12 11:00:00', 7),
(14, 2, 24300.00, 'MobileMoney', 'MOMO-2502', '2025-01-13 10:00:00', 7),
( 4, 3, 26150.00, 'Bank',        'BNK-25101', '2025-08-14 10:00:00', 7),
( 5, 3, 26150.00, 'Card',        'CARD-5521', '2025-08-15 10:00:00', 7),
( 6, 3, 26150.00, 'Bank',        'BNK-25102', '2025-08-15 12:00:00', 7),
(13, 3, 26150.00, 'MobileMoney', 'MOMO-2531', '2025-08-16 10:00:00', 7),
(14, 3, 25400.00, 'MobileMoney', 'MOMO-2532', '2025-08-16 11:00:00', 7),
(16, 3, 26150.00, 'Bank',        'BNK-25103', '2025-08-17 10:00:00', 7),
(18, 3, 26150.00, 'Bank',        'BNK-25104', '2025-08-17 11:00:00', 7),
(17, 3, 25400.00, 'Bank',        'BNK-25105', '2025-08-18 10:00:00', 7),
( 4, 4, 26150.00, 'Bank',        'BNK-26001', '2026-01-12 10:00:00', 7),
( 5, 4, 26150.00, 'Card',        'CARD-6011', '2026-01-12 11:00:00', 7),
( 6, 4, 26150.00, 'Bank',        'BNK-26002', '2026-01-13 10:00:00', 7),
(13, 4, 26150.00, 'MobileMoney', 'MOMO-2641', '2026-01-13 11:00:00', 7),
(14, 4, 25400.00, 'MobileMoney', 'MOMO-2642', '2026-01-14 10:00:00', 7),
(16, 4, 26150.00, 'Bank',        'BNK-26003', '2026-01-14 11:00:00', 7),
(18, 4, 26150.00, 'Bank',        'BNK-26004', '2026-01-15 10:00:00', 7),
(17, 4, 20000.00, 'Cash',        'RCPT-2207', '2026-01-15 11:00:00', 7),
( 4, 5, 27300.00, 'Bank',        'BNK-88231', '2026-08-12 10:00:00', 1),
( 5, 5, 15000.00, 'MobileMoney', 'MOMO-5521', '2026-08-13 10:00:00', 1),
( 6, 5, 27300.00, 'Bank',        'BNK-88240', '2026-08-13 11:00:00', 7),
(13, 5, 20000.00, 'MobileMoney', 'MOMO-5530', '2026-08-14 10:00:00', 7),
(14, 5, 27100.00, 'Card',        'CARD-7120', '2026-08-14 11:00:00', 7),
(15, 5, 27300.00, 'Scholarship', 'SCH-0031',  '2026-08-15 10:00:00', 7),
(16, 5, 27300.00, 'Bank',        'BNK-88251', '2026-08-15 11:00:00', 7),
( 4, 6, 10000.00, 'MobileMoney', 'MOMO-6001', '2026-12-01 09:00:00', 7),
(15, 6,  5000.00, 'Cash',        'RCPT-3001', '2026-12-02 09:00:00', 7);

-- -----------------------------------------------------------------------------
-- Audit trail (a few historical entries; the app adds more as it is used)
-- user_id refers to user_accounts in insert order: 1 admin, 2 yboakye, 4 kmensah,
-- 5 easante, 8 sagbeko, 10 aowusu.
-- -----------------------------------------------------------------------------
INSERT INTO audit_log (user_id, action, table_name, record_id, details, logged_at) VALUES
( 1, 'CREATE',   'persons',          '15', 'Fatima Ibrahim',                 '2026-08-05 09:00:00'),
( 1, 'UPDATE',   'semesters',        '5',  'registration opened',            '2026-08-01 08:00:00'),
( 1, 'UPDATE',   'semesters',        '5',  'registration closed',            '2026-09-07 17:00:00'),
( 1, 'UPDATE',   'persons',          '17', 'status Active -> Suspended',     '2026-10-02 10:30:00'),
( 1, 'UPDATE',   'semesters',        '6',  'registration opened',            '2026-11-15 08:00:00'),
( 5, 'ASSIGN',   'course_approvals', '11', 'student=4 course=CS415 2026/2027 Spring', '2026-11-20 10:00:00'),
( 4, 'APPROVE',  'course_approvals', '11', '2025-0001 CS415 2026/2027 Spring', '2026-11-22 09:00:00'),
( 8, 'REJECT',   'course_approvals', '18', '2025-0003 ECON101 2026/2027 Spring', '2026-11-24 11:00:00'),
(10, 'REGISTER', 'enrollments',      '7',  'student=4 course=CS415',         '2026-12-01 08:00:00'),
( 2, 'PAYMENT',  'fee_payments',     '31', 'student=4 GHS 10000.00',         '2026-12-01 09:00:00'),
( 4, 'CREATE',   'grades',           '3',  'CS213: 88.00 (A)',               '2026-05-20 16:00:00');
