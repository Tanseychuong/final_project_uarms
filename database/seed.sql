-- =============================================================================
-- UARMS sample data. Run AFTER schema.sql:
--     mysql -u root -p uarms < database/seed.sql
--
-- Demo logins (change before any real use):
--     admin    / admin123     (Admin)
--     kmensah  / faculty123   (Faculty)
--     easante  / faculty123   (Faculty)
--     aowusu   / student123   (Student)
--     kadjei   / student123   (Student)
--     ndarko   / student123   (Student)
-- =============================================================================
USE uarms;

-- Grading scale (adjust to match the official Ashesi scale if different)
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

INSERT INTO departments (code, name) VALUES
('CS',  'Computer Science and Information Systems'),
('ENG', 'Engineering'),
('BA',  'Business Administration'),
('HSS', 'Humanities and Social Sciences');

INSERT INTO programmes (department_id, code, name, degree_type, duration_years, required_credits) VALUES
(1, 'BSCS', 'Computer Science',           'BSc', 4, 4.0),
(1, 'BSMIS','Management Information Systems', 'BSc', 4, 40.0),
(2, 'BSCE', 'Computer Engineering',       'BSc', 4, 40.0),
(3, 'BSBA', 'Business Administration',    'BSc', 4, 40.0);
-- NOTE: BSCS required_credits is set low (4) so the sample students appear on
-- the graduating list. Set it back to the real value (e.g. 40) for production.

-- People ---------------------------------------------------------------------
INSERT INTO persons (first_name, last_name, gender, nationality, email, phone, person_type) VALUES
('Ama',   'Boateng', 'Female', 'Ghanaian', 'registry@uarms.local', '+233200000001', 'Admin'),     -- 1
('Kwame', 'Mensah',  'Male',   'Ghanaian', 'kmensah@uarms.local',  '+233200000002', 'Faculty'),   -- 2
('Esi',   'Asante',  'Female', 'Ghanaian', 'easante@uarms.local',  '+233200000003', 'Faculty'),   -- 3
('Abena', 'Owusu',   'Female', 'Ghanaian', 'aowusu@uarms.local',   '+233200000004', 'Student'),   -- 4
('Kofi',  'Adjei',   'Male',   'Ghanaian', 'kadjei@uarms.local',   '+233200000005', 'Student'),   -- 5
('Nana',  'Darko',   'Male',   'Nigerian', 'ndarko@uarms.local',   '+233200000006', 'Student');   -- 6

INSERT INTO admin_staff (person_id, staff_number, office, position, hire_date) VALUES
(1, 'ADM-001', 'Registry', 'Registrar', '2018-08-01');

INSERT INTO faculty (person_id, staff_number, department_id, academic_rank, highest_qualification, specialization, hire_date) VALUES
(2, 'FAC-001', 1, 'Senior Lecturer', 'PhD Computer Science', 'Software Engineering', '2015-01-10'),
(3, 'FAC-002', 1, 'Lecturer',        'MSc Data Science',     'Databases',            '2020-09-01');

INSERT INTO students (person_id, student_number, programme_id, admission_year, expected_grad_year, previous_school, guardian_name, guardian_phone) VALUES
(4, '2023-0001', 1, 2023, 2027, 'Wesley Girls High School', 'Mr. Owusu',  '+233240000004'),
(5, '2023-0002', 1, 2023, 2027, 'Achimota School',          'Mrs. Adjei', '+233240000005'),
(6, '2024-0001', 2, 2024, 2028, 'Kings College Lagos',      'Mr. Darko',  '+234800000006');

-- Accounts: hash = SHA2(CONCAT(salt, password), 256)
-- (The app generates random salts; fixed ones are used here so the script is repeatable.)
SET @s1 = MD5('salt-admin'), @s2 = MD5('salt-kmensah'), @s3 = MD5('salt-aowusu'),
    @s4 = MD5('salt-easante'), @s5 = MD5('salt-kadjei'), @s6 = MD5('salt-ndarko');
INSERT INTO user_accounts (person_id, username, password_salt, password_hash, role) VALUES
(1, 'admin',   @s1, SHA2(CONCAT(@s1, 'admin123'),   256), 'Admin'),
(2, 'kmensah', @s2, SHA2(CONCAT(@s2, 'faculty123'), 256), 'Faculty'),
(3, 'easante', @s4, SHA2(CONCAT(@s4, 'faculty123'), 256), 'Faculty'),
(4, 'aowusu',  @s3, SHA2(CONCAT(@s3, 'student123'), 256), 'Student'),
(5, 'kadjei',  @s5, SHA2(CONCAT(@s5, 'student123'), 256), 'Student'),
(6, 'ndarko',  @s6, SHA2(CONCAT(@s6, 'student123'), 256), 'Student');

-- Catalogue ------------------------------------------------------------------
INSERT INTO courses (code, title, credits, department_id) VALUES
('CS112', 'Computer Programming for CS', 1.0, 1),
('CS213', 'Object-Oriented Programming', 1.0, 1),
('CS313', 'Intermediate Computer Programming', 1.0, 1),
('CS341', 'Database Systems', 1.0, 1),
('MATH141', 'Calculus I', 1.0, 2),
('BA101', 'Foundations of Business', 1.0, 3);

INSERT INTO programme_courses (programme_id, course_id, is_core, recommended_year) VALUES
(1,1,TRUE,1),(1,2,TRUE,2),(1,3,TRUE,3),(1,4,TRUE,3),(1,5,TRUE,1),
(2,1,TRUE,1),(2,4,TRUE,3),(2,6,TRUE,1);

INSERT INTO semesters (academic_year, term, start_date, end_date, registration_open) VALUES
('2025/2026', 'Fall',   '2025-08-25', '2025-12-15', FALSE),
('2025/2026', 'Spring', '2026-01-19', '2026-05-15', FALSE),
('2026/2027', 'Fall',   '2026-08-24', '2026-12-14', TRUE);

INSERT INTO course_offerings (course_id, semester_id, faculty_id, section, capacity) VALUES
(1, 1, 2, 'A', 60),   -- 1 CS112 Fall 25
(5, 1, 3, 'A', 80),   -- 2 MATH141 Fall 25
(2, 2, 2, 'A', 60),   -- 3 CS213 Spring 26
(4, 2, 3, 'A', 50),   -- 4 CS341 Spring 26
(3, 3, 2, 'A', 60),   -- 5 CS313 Fall 26 (current)
(6, 3, 3, 'A', 60);   -- 6 BA101 Fall 26

INSERT INTO enrollments (student_id, offering_id, status) VALUES
(4,1,'Completed'),(4,2,'Completed'),(4,3,'Completed'),(4,4,'Completed'),(4,5,'Registered'),
(5,1,'Completed'),(5,2,'Completed'),(5,3,'Completed'),(5,4,'Completed'),(5,5,'Registered'),
(6,6,'Registered');

INSERT INTO grades (enrollment_id, score, letter, graded_by) VALUES
(1, 92, 'A+', 2), (2, 85, 'A', 3), (3, 88, 'A', 2), (4, 79, 'B+', 3),
(6, 71, 'B',  2), (7, 66, 'C+', 3), (8, 74, 'B', 2), (9, 62, 'C',  3);

INSERT INTO fee_items (programme_id, semester_id, description, amount) VALUES
(NULL, 3, 'Tuition',          25000.00),
(NULL, 3, 'Student services',  1500.00),
(1,    3, 'Computing lab fee',  800.00);

INSERT INTO fee_payments (student_id, semester_id, amount, method, reference, recorded_by) VALUES
(4, 3, 27300.00, 'Bank',        'BNK-88231', 1),
(5, 3, 15000.00, 'MobileMoney', 'MOMO-5521', 1);
