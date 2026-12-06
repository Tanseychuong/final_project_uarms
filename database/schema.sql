-- =============================================================================
-- UARMS - University Academic Record Management System
-- MySQL 8.0+ schema. Recreates the database from scratch:
--     mysql -u root -p < database/schema.sql
--     mysql -u root -p uarms < database/seed.sql
--
-- Design notes
--   * persons -> students / faculty / admin_staff mirrors the C++ inheritance
--     (Person base class). Each subtype row shares the person's primary key.
--   * Data integrity: courses, programmes and offerings that have enrolments
--     cannot be deleted (ON DELETE RESTRICT). Use is_active = 0 to retire them.
--   * Security: user_accounts stores salted SHA-256 hashes, never plain text.
--     Role is enforced in the application; audit_log records sensitive changes.
--   * Scalability: every foreign key and common lookup column is indexed.
--   * Course approval workflow: a lecturer assigns a student to a course for a
--     semester (course_approvals, status Pending); the head of the course's
--     department approves or rejects it; the student can then register only
--     for Approved courses.
-- =============================================================================

DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

-- -----------------------------------------------------------------------------
-- Organisation
-- -----------------------------------------------------------------------------
CREATE TABLE departments (
    department_id   INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code            VARCHAR(10)  NOT NULL UNIQUE,
    name            VARCHAR(100) NOT NULL UNIQUE,
    head_faculty_id INT UNSIGNED NULL,                     -- head of department (a lecturer); FK added below
    created_at      TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

CREATE TABLE programmes (
    programme_id    INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    department_id   INT UNSIGNED NOT NULL,
    code            VARCHAR(10)  NOT NULL UNIQUE,
    name            VARCHAR(120) NOT NULL,
    degree_type     ENUM('BSc','BA','MSc','MA','PhD','Diploma') NOT NULL DEFAULT 'BSc',
    duration_years  TINYINT UNSIGNED NOT NULL DEFAULT 4,
    required_credits DECIMAL(5,1) NOT NULL DEFAULT 40.0,
    is_active       BOOLEAN NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_programme_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- People (base table for the Person class hierarchy)
-- Fields follow the Admission Application and Academic Staff Application forms.
-- -----------------------------------------------------------------------------
CREATE TABLE persons (
    person_id       INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    first_name      VARCHAR(50)  NOT NULL,
    middle_name     VARCHAR(50)  NULL,
    last_name       VARCHAR(50)  NOT NULL,
    date_of_birth   DATE         NULL,
    gender          ENUM('Male','Female','Other') NULL,
    nationality     VARCHAR(60)  NULL,
    email           VARCHAR(120) NOT NULL UNIQUE,
    phone           VARCHAR(25)  NULL,
    address         VARCHAR(255) NULL,
    person_type     ENUM('Student','Faculty','Admin') NOT NULL,
    created_at      TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at      TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_person_name (last_name, first_name)
) ENGINE=InnoDB;

CREATE TABLE students (
    person_id           INT UNSIGNED PRIMARY KEY,
    student_number      VARCHAR(20)  NOT NULL UNIQUE,      -- e.g. 2026-0001
    programme_id        INT UNSIGNED NOT NULL,
    admission_year      YEAR         NOT NULL,
    expected_grad_year  YEAR         NULL,
    previous_school     VARCHAR(150) NULL,                  -- from admission form
    guardian_name       VARCHAR(100) NULL,
    guardian_phone      VARCHAR(25)  NULL,
    status              ENUM('Active','Suspended','Withdrawn','Graduated') NOT NULL DEFAULT 'Active',
    CONSTRAINT fk_student_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE,
    CONSTRAINT fk_student_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE RESTRICT,
    INDEX idx_student_programme (programme_id),
    INDEX idx_student_status (status)
) ENGINE=InnoDB;

CREATE TABLE faculty (
    person_id           INT UNSIGNED PRIMARY KEY,
    staff_number        VARCHAR(20)  NOT NULL UNIQUE,
    department_id       INT UNSIGNED NOT NULL,
    academic_rank       ENUM('Lecturer','Senior Lecturer','Assistant Professor',
                             'Associate Professor','Professor') NOT NULL DEFAULT 'Lecturer',
    highest_qualification VARCHAR(100) NULL,                -- from staff application form
    specialization      VARCHAR(100) NULL,
    hire_date           DATE NULL,
    CONSTRAINT fk_faculty_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE,
    CONSTRAINT fk_faculty_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT,
    INDEX idx_faculty_department (department_id)
) ENGINE=InnoDB;

-- departments and faculty reference each other, so the head-of-department key
-- can only be added once both tables exist.
ALTER TABLE departments
    ADD CONSTRAINT fk_department_head FOREIGN KEY (head_faculty_id)
        REFERENCES faculty(person_id) ON DELETE SET NULL;

CREATE TABLE admin_staff (
    person_id           INT UNSIGNED PRIMARY KEY,
    staff_number        VARCHAR(20)  NOT NULL UNIQUE,
    office              VARCHAR(100) NOT NULL DEFAULT 'Registry',
    position            VARCHAR(100) NULL,
    hire_date           DATE NULL,
    CONSTRAINT fk_admin_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Authentication and access control
-- -----------------------------------------------------------------------------
CREATE TABLE user_accounts (
    user_id         INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    person_id       INT UNSIGNED NOT NULL UNIQUE,
    username        VARCHAR(50)  NOT NULL UNIQUE,
    password_salt   CHAR(32)     NOT NULL,
    password_hash   CHAR(64)     NOT NULL,                 -- SHA2(CONCAT(salt, password), 256)
    role            ENUM('Student','Faculty','Admin') NOT NULL,
    is_active       BOOLEAN NOT NULL DEFAULT TRUE,
    last_login      DATETIME NULL,
    CONSTRAINT fk_account_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Academic catalogue
-- -----------------------------------------------------------------------------
CREATE TABLE courses (
    course_id       INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code            VARCHAR(15)  NOT NULL UNIQUE,          -- e.g. CS313
    title           VARCHAR(150) NOT NULL,
    credits         DECIMAL(3,1) NOT NULL DEFAULT 1.0,
    department_id   INT UNSIGNED NOT NULL,
    description     TEXT NULL,
    is_active       BOOLEAN NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_course_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT,
    CONSTRAINT chk_course_credits CHECK (credits > 0)
) ENGINE=InnoDB;

-- Which courses belong to which programme's curriculum
CREATE TABLE programme_courses (
    programme_id    INT UNSIGNED NOT NULL,
    course_id       INT UNSIGNED NOT NULL,
    is_core         BOOLEAN NOT NULL DEFAULT TRUE,
    recommended_year TINYINT UNSIGNED NULL,
    PRIMARY KEY (programme_id, course_id),
    CONSTRAINT fk_pc_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE CASCADE,
    CONSTRAINT fk_pc_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE semesters (
    semester_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    academic_year   VARCHAR(9)   NOT NULL,                 -- e.g. 2026/2027
    term            ENUM('Fall','Spring','Summer') NOT NULL,
    start_date      DATE NOT NULL,
    end_date        DATE NOT NULL,
    registration_open BOOLEAN NOT NULL DEFAULT FALSE,
    UNIQUE KEY uq_semester (academic_year, term),
    CONSTRAINT chk_semester_dates CHECK (end_date > start_date)
) ENGINE=InnoDB;

-- A course taught in a particular semester by a particular lecturer
CREATE TABLE course_offerings (
    offering_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    course_id       INT UNSIGNED NOT NULL,
    semester_id     INT UNSIGNED NOT NULL,
    faculty_id      INT UNSIGNED NULL,
    section         VARCHAR(5)   NOT NULL DEFAULT 'A',
    capacity        SMALLINT UNSIGNED NOT NULL DEFAULT 60,
    UNIQUE KEY uq_offering (course_id, semester_id, section),
    CONSTRAINT fk_offering_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id) ON DELETE RESTRICT,
    CONSTRAINT fk_offering_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT fk_offering_faculty FOREIGN KEY (faculty_id)
        REFERENCES faculty(person_id) ON DELETE SET NULL,
    INDEX idx_offering_faculty (faculty_id)
) ENGINE=InnoDB;

CREATE TABLE enrollments (
    enrollment_id   INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id      INT UNSIGNED NOT NULL,
    offering_id     INT UNSIGNED NOT NULL,
    enrolled_on     TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    status          ENUM('Registered','Dropped','Completed') NOT NULL DEFAULT 'Registered',
    UNIQUE KEY uq_enrollment (student_id, offering_id),
    CONSTRAINT fk_enrollment_student FOREIGN KEY (student_id)
        REFERENCES students(person_id) ON DELETE RESTRICT,
    CONSTRAINT fk_enrollment_offering FOREIGN KEY (offering_id)
        REFERENCES course_offerings(offering_id) ON DELETE RESTRICT,
    INDEX idx_enrollment_offering (offering_id)
) ENGINE=InnoDB;

-- A lecturer assigns a student to a course for a semester; the head of the
-- course's department approves or rejects it. The Registry (admin) may do both. Students may only register for
-- courses whose approval is 'Approved' (checked by RegistrationService).
CREATE TABLE course_approvals (
    approval_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id      INT UNSIGNED NOT NULL,
    course_id       INT UNSIGNED NOT NULL,
    semester_id     INT UNSIGNED NOT NULL,
    assigned_by     INT UNSIGNED NULL,                     -- lecturer (or Registry admin) who assigned it
    assigned_at     TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    status          ENUM('Pending','Approved','Rejected') NOT NULL DEFAULT 'Pending',
    reviewed_by     INT UNSIGNED NULL,                     -- head of department (or Registry admin) who decided
    reviewed_at     DATETIME NULL,
    remarks         VARCHAR(255) NULL,
    UNIQUE KEY uq_approval (student_id, course_id, semester_id),
    CONSTRAINT fk_approval_student FOREIGN KEY (student_id)
        REFERENCES students(person_id) ON DELETE CASCADE,
    CONSTRAINT fk_approval_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id) ON DELETE RESTRICT,
    CONSTRAINT fk_approval_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT fk_approval_assigner FOREIGN KEY (assigned_by)
        REFERENCES persons(person_id) ON DELETE SET NULL,
    CONSTRAINT fk_approval_reviewer FOREIGN KEY (reviewed_by)
        REFERENCES persons(person_id) ON DELETE SET NULL,
    INDEX idx_approval_status (status),
    INDEX idx_approval_semester (semester_id)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Grading
-- -----------------------------------------------------------------------------
CREATE TABLE grade_scale (
    letter          VARCHAR(2)   PRIMARY KEY,
    min_score       DECIMAL(5,2) NOT NULL,
    max_score       DECIMAL(5,2) NOT NULL,
    grade_point     DECIMAL(3,2) NOT NULL
) ENGINE=InnoDB;

CREATE TABLE grades (
    grade_id        INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    enrollment_id   INT UNSIGNED NOT NULL UNIQUE,
    score           DECIMAL(5,2) NOT NULL,
    letter          VARCHAR(2)   NOT NULL,
    graded_by       INT UNSIGNED NULL,
    graded_at       TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_grade_enrollment FOREIGN KEY (enrollment_id)
        REFERENCES enrollments(enrollment_id) ON DELETE CASCADE,
    CONSTRAINT fk_grade_letter FOREIGN KEY (letter)
        REFERENCES grade_scale(letter) ON UPDATE CASCADE,
    CONSTRAINT fk_grade_faculty FOREIGN KEY (graded_by)
        REFERENCES faculty(person_id) ON DELETE SET NULL,
    CONSTRAINT chk_score CHECK (score BETWEEN 0 AND 100)
) ENGINE=InnoDB;

CREATE TABLE degree_classes (
    class_name      VARCHAR(30)  PRIMARY KEY,
    min_cgpa        DECIMAL(3,2) NOT NULL,
    max_cgpa        DECIMAL(3,2) NOT NULL,
    rank_order      TINYINT UNSIGNED NOT NULL
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Fees
-- -----------------------------------------------------------------------------
CREATE TABLE fee_items (
    fee_item_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    programme_id    INT UNSIGNED NULL,                     -- NULL = applies to everyone
    semester_id     INT UNSIGNED NOT NULL,
    description     VARCHAR(100) NOT NULL,
    amount          DECIMAL(10,2) NOT NULL,
    CONSTRAINT fk_fee_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE CASCADE,
    CONSTRAINT fk_fee_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT chk_fee_amount CHECK (amount >= 0)
) ENGINE=InnoDB;

CREATE TABLE fee_payments (
    payment_id      INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id      INT UNSIGNED NOT NULL,
    semester_id     INT UNSIGNED NOT NULL,
    amount          DECIMAL(10,2) NOT NULL,
    method          ENUM('Cash','Bank','MobileMoney','Card','Scholarship') NOT NULL,
    reference       VARCHAR(60) NULL,
    paid_on         TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    recorded_by     INT UNSIGNED NULL,
    CONSTRAINT fk_payment_student FOREIGN KEY (student_id)
        REFERENCES students(person_id) ON DELETE RESTRICT,
    CONSTRAINT fk_payment_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT fk_payment_admin FOREIGN KEY (recorded_by)
        REFERENCES admin_staff(person_id) ON DELETE SET NULL,
    CONSTRAINT chk_payment_amount CHECK (amount > 0),
    INDEX idx_payment_student (student_id, semester_id)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Audit trail (who changed grades, records, etc.)
-- -----------------------------------------------------------------------------
CREATE TABLE audit_log (
    log_id          BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    user_id         INT UNSIGNED NULL,
    action          VARCHAR(20)  NOT NULL,                 -- CREATE / UPDATE / DELETE / LOGIN
    table_name      VARCHAR(50)  NOT NULL,
    record_id       VARCHAR(50)  NULL,
    details         VARCHAR(500) NULL,
    logged_at       TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_audit_user FOREIGN KEY (user_id)
        REFERENCES user_accounts(user_id) ON DELETE SET NULL,
    INDEX idx_audit_time (logged_at)
) ENGINE=InnoDB;

-- =============================================================================
-- Triggers: integrity rules enforced by MySQL itself, so they hold even if
-- someone edits the tables directly (Workbench, scripts) instead of the app.
-- =============================================================================
DELIMITER $$

-- The letter grade is always derived from the score using grade_scale.
CREATE TRIGGER trg_grades_letter_ins BEFORE INSERT ON grades
FOR EACH ROW
BEGIN
    SET NEW.letter = (SELECT letter FROM grade_scale
                      WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1);
END$$

CREATE TRIGGER trg_grades_letter_upd BEFORE UPDATE ON grades
FOR EACH ROW
BEGIN
    SET NEW.letter = (SELECT letter FROM grade_scale
                      WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1);
END$$

-- An offering can never hold more active enrolments than its capacity.
CREATE TRIGGER trg_enrollments_capacity_ins BEFORE INSERT ON enrollments
FOR EACH ROW
BEGIN
    IF NEW.status <> 'Dropped' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status <> 'Dropped')
       >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
    END IF;
END$$

CREATE TRIGGER trg_enrollments_capacity_upd BEFORE UPDATE ON enrollments
FOR EACH ROW
BEGIN
    IF OLD.status = 'Dropped' AND NEW.status <> 'Dropped' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status <> 'Dropped')
       >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
    END IF;
END$$

DELIMITER ;

-- =============================================================================
-- Reporting views
-- =============================================================================

-- One row per graded course attempt, with everything a transcript needs
CREATE VIEW v_transcript AS
SELECT  s.person_id                         AS student_id,
        s.student_number,
        CONCAT(p.first_name, ' ', p.last_name) AS student_name,
        sem.academic_year,
        sem.term,
        c.code                              AS course_code,
        c.title                             AS course_title,
        c.credits,
        g.score,
        g.letter,
        gs.grade_point,
        c.credits * gs.grade_point          AS quality_points
FROM    grades g
JOIN    enrollments e       ON e.enrollment_id = g.enrollment_id
JOIN    students s          ON s.person_id = e.student_id
JOIN    persons p           ON p.person_id = s.person_id
JOIN    course_offerings o  ON o.offering_id = e.offering_id
JOIN    courses c           ON c.course_id = o.course_id
JOIN    semesters sem       ON sem.semester_id = o.semester_id
JOIN    grade_scale gs      ON gs.letter = g.letter;

-- Cumulative GPA per student
CREATE VIEW v_student_cgpa AS
SELECT  student_id,
        student_number,
        student_name,
        SUM(credits)                                   AS credits_attempted,
        ROUND(SUM(quality_points) / SUM(credits), 2)   AS cgpa
FROM    v_transcript
GROUP BY student_id, student_number, student_name;

-- Graduating list: students who have met their programme's credit requirement
CREATE VIEW v_graduating_list AS
SELECT  cg.student_id,
        cg.student_number,
        cg.student_name,
        pr.programme_id,
        pr.code                 AS programme_code,
        pr.name                 AS programme,
        cg.credits_attempted,
        cg.cgpa,
        dc.class_name           AS degree_class
FROM    v_student_cgpa cg
JOIN    students s       ON s.person_id = cg.student_id
JOIN    programmes pr    ON pr.programme_id = s.programme_id
JOIN    degree_classes dc ON cg.cgpa BETWEEN dc.min_cgpa AND dc.max_cgpa
WHERE   cg.credits_attempted >= pr.required_credits
  AND   s.status IN ('Active','Graduated')
ORDER BY dc.rank_order, cg.cgpa DESC;

-- Fee balance per student per semester (from the student's admission year on)
CREATE VIEW v_fee_balance AS
SELECT  s.person_id AS student_id,
        s.student_number,
        sem.semester_id,
        sem.academic_year,
        sem.term,
        COALESCE((SELECT SUM(fi.amount) FROM fee_items fi
                  WHERE fi.semester_id = sem.semester_id
                    AND (fi.programme_id IS NULL OR fi.programme_id = s.programme_id)), 0) AS billed,
        COALESCE((SELECT SUM(fp.amount) FROM fee_payments fp
                  WHERE fp.semester_id = sem.semester_id
                    AND fp.student_id = s.person_id), 0) AS paid
FROM    students s
CROSS JOIN semesters sem
WHERE   CAST(LEFT(sem.academic_year, 4) AS UNSIGNED) >= s.admission_year;

-- =============================================================================
-- Indexes for the lookups the forms use most. They are all already created in
-- the CREATE TABLE statements above, so nothing more is needed here (creating
-- them a second time would only add duplicate indexes that slow down writes):
--   student number (unique) ...... students.student_number  NOT NULL UNIQUE
--   person last + first name ..... persons   idx_person_name (last_name, first_name)
--   enrollments (student, offering) enrollments uq_enrollment (student_id, offering_id)
--   fee payments (student, semester) fee_payments idx_payment_student (student_id, semester_id)
-- Check them with:  SHOW INDEX FROM students;   (or persons / enrollments / fee_payments)
-- =============================================================================
