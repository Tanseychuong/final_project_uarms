-- =============================================================================
-- UARMS - University Academic Record Management System
-- MySQL 8.0+ schema (Figure 8, docs/UARMS_ER_Diagram.drawio).
-- Recreates the database from scratch:
--     mysql -u root -p < database/schema.sql
--     mysql -u root -p uarms < database/setup.sql     (grading rules, required)
--     mysql -u root -p uarms < database/seed.sql      (sample data, developers only)
-- The app runs schema.sql + setup.sql itself when the database does not exist.
--     mysql -u root -p < database/users.sql        (least-privilege app login)
--
-- 20 tables, 4 views, 5 triggers (ECA rules) and 1 stored procedure.
--
-- Design notes
--   * students, faculty and admin_staff each hold the Person attributes
--     (title, names, gender, contact, address) - one table per concrete class
--     of the C++ Person hierarchy (Figure 4).
--   * user_accounts links a login to exactly one of student / faculty / admin.
--   * enrollments carries the whole course-request life cycle (Figure 7):
--     Pending -> Approved / Rejected / Withdrawn, Approved -> Registered,
--     Registered -> Dropped. A trigger rejects any other status change.
--   * Data integrity: courses, programmes and offerings that are in use cannot
--     be deleted (ON DELETE RESTRICT). Use is_active = 0 to retire a course.
--   * Security: passwords are salted SHA-256 hashes; grade changes are written
--     to audit_log by triggers, so they are logged even outside the app.
--   * Scalability: every foreign key and common lookup column is indexed.
-- =============================================================================

DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

-- -----------------------------------------------------------------------------
-- Organisation
-- -----------------------------------------------------------------------------
CREATE TABLE departments (
    department_id    INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code             VARCHAR(10)  NOT NULL UNIQUE,
    name             VARCHAR(100) NOT NULL UNIQUE,
    head_faculty_id  INT UNSIGNED NULL                       -- FK added once faculty exists
) ENGINE=InnoDB;

CREATE TABLE programmes (
    programme_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code             VARCHAR(10)  NOT NULL UNIQUE,
    name             VARCHAR(120) NOT NULL,
    degree_awarded   VARCHAR(20)  NOT NULL DEFAULT 'BSc',    -- BSc, BA, MSc, ...
    duration_years   TINYINT UNSIGNED NOT NULL DEFAULT 4,
    required_credits DECIMAL(5,1) NOT NULL DEFAULT 40.0,
    department_id    INT UNSIGNED NOT NULL,
    CONSTRAINT fk_programme_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT,
    CONSTRAINT chk_programme_credits CHECK (required_credits > 0)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- People: one table per concrete Person subclass (Student, Faculty, AdminStaff)
-- Fields follow the Admission Application and Academic Staff Application forms.
-- -----------------------------------------------------------------------------
CREATE TABLE students (
    student_id               INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    index_number             VARCHAR(20)  NOT NULL UNIQUE,   -- e.g. 2026-0001
    title                    VARCHAR(10)  NULL,
    first_name               VARCHAR(50)  NOT NULL,
    middle_name              VARCHAR(50)  NULL,
    last_name                VARCHAR(50)  NOT NULL,
    gender                   ENUM('Male','Female') NULL,
    date_of_birth            DATE         NULL,
    nationality              VARCHAR(60)  NULL,
    email                    VARCHAR(120) NOT NULL UNIQUE,
    phone                    VARCHAR(25)  NULL,
    street                   VARCHAR(120) NULL,
    city                     VARCHAR(60)  NULL,
    region                   VARCHAR(60)  NULL,
    country                  VARCHAR(60)  NULL,
    programme_id             INT UNSIGNED NOT NULL,
    admission_year           YEAR         NOT NULL,
    expected_graduation_year YEAR         NULL,
    current_level            SMALLINT UNSIGNED NOT NULL DEFAULT 100,   -- 100..400
    status                   ENUM('Active','Suspended','Withdrawn','Graduated') NOT NULL DEFAULT 'Active',
    entry_qualification      VARCHAR(60)  NULL,              -- e.g. WASSCE
    previous_school          VARCHAR(150) NULL,
    sponsorship              VARCHAR(60)  NULL,              -- Self, Parent, Scholarship ...
    guardian_name            VARCHAR(100) NULL,
    guardian_relationship    VARCHAR(40)  NULL,
    guardian_phone           VARCHAR(25)  NULL,
    guardian_email           VARCHAR(120) NULL,
    guardian_occupation      VARCHAR(80)  NULL,
    CONSTRAINT fk_student_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE RESTRICT,
    INDEX idx_student_programme (programme_id),
    INDEX idx_student_status (status),
    INDEX idx_student_name (last_name, first_name)
) ENGINE=InnoDB;

CREATE TABLE faculty (
    faculty_id            INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    staff_id              VARCHAR(20)  NOT NULL UNIQUE,      -- e.g. FAC-001
    title                 VARCHAR(10)  NULL,
    first_name            VARCHAR(50)  NOT NULL,
    middle_name           VARCHAR(50)  NULL,
    last_name             VARCHAR(50)  NOT NULL,
    gender                ENUM('Male','Female') NULL,
    date_of_birth         DATE         NULL,
    nationality           VARCHAR(60)  NULL,
    email                 VARCHAR(120) NOT NULL UNIQUE,
    phone                 VARCHAR(25)  NULL,
    street                VARCHAR(120) NULL,
    city                  VARCHAR(60)  NULL,
    region                VARCHAR(60)  NULL,
    country               VARCHAR(60)  NULL,
    academic_rank         ENUM('Lecturer','Senior Lecturer','Assistant Professor',
                               'Associate Professor','Professor') NOT NULL DEFAULT 'Lecturer',
    department_id         INT UNSIGNED NOT NULL,
    highest_qualification VARCHAR(100) NULL,
    specialization        VARCHAR(100) NULL,
    employment_type       ENUM('Full-time','Part-time','Visiting','Adjunct') NOT NULL DEFAULT 'Full-time',
    date_employed         DATE         NULL,
    office                VARCHAR(60)  NULL,
    is_active             BOOLEAN      NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_faculty_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT,
    INDEX idx_faculty_department (department_id),
    INDEX idx_faculty_name (last_name, first_name)
) ENGINE=InnoDB;

-- departments and faculty reference each other, so the head-of-department key
-- is added once both tables exist.
ALTER TABLE departments
    ADD CONSTRAINT fk_department_head FOREIGN KEY (head_faculty_id)
        REFERENCES faculty(faculty_id) ON DELETE SET NULL;

CREATE TABLE faculty_qualifications (
    qualification_id INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    faculty_id       INT UNSIGNED NOT NULL,
    degree           VARCHAR(100) NOT NULL,                  -- e.g. PhD Computer Science
    institution      VARCHAR(150) NOT NULL,
    year_awarded     YEAR         NULL,
    CONSTRAINT fk_qualification_faculty FOREIGN KEY (faculty_id)
        REFERENCES faculty(faculty_id) ON DELETE CASCADE,
    INDEX idx_qualification_faculty (faculty_id)
) ENGINE=InnoDB;

CREATE TABLE admin_staff (
    admin_id              INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    staff_id              VARCHAR(20)  NOT NULL UNIQUE,      -- e.g. ADM-001
    title                 VARCHAR(10)  NULL,
    first_name            VARCHAR(50)  NOT NULL,
    middle_name           VARCHAR(50)  NULL,
    last_name             VARCHAR(50)  NOT NULL,
    gender                ENUM('Male','Female') NULL,
    date_of_birth         DATE         NULL,
    nationality           VARCHAR(60)  NULL,
    email                 VARCHAR(120) NOT NULL UNIQUE,
    phone                 VARCHAR(25)  NULL,
    street                VARCHAR(120) NULL,
    city                  VARCHAR(60)  NULL,
    region                VARCHAR(60)  NULL,
    country               VARCHAR(60)  NULL,
    job_title             VARCHAR(100) NULL,                 -- e.g. Registrar
    unit                  ENUM('Registry','Finance','Admissions','IT') NOT NULL DEFAULT 'Registry',
    date_employed         DATE         NULL,
    highest_qualification VARCHAR(100) NULL,
    is_active             BOOLEAN      NOT NULL DEFAULT TRUE
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Authentication. Exactly one of student_id / faculty_id / admin_id is set
-- (checked by UserAccountRepository). 'Lecturer' covers heads of department:
-- headship is read from departments.head_faculty_id at login.
-- -----------------------------------------------------------------------------
CREATE TABLE user_accounts (
    user_id         INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    username        VARCHAR(50)  NOT NULL UNIQUE,
    password_hash   CHAR(64)     NOT NULL,                   -- SHA2(CONCAT(salt, password), 256)
    password_salt   CHAR(32)     NOT NULL,
    role            ENUM('Student','Lecturer','Admin') NOT NULL,
    student_id      INT UNSIGNED NULL UNIQUE,
    faculty_id      INT UNSIGNED NULL UNIQUE,
    admin_id        INT UNSIGNED NULL UNIQUE,
    is_active       BOOLEAN      NOT NULL DEFAULT TRUE,
    failed_attempts TINYINT UNSIGNED NOT NULL DEFAULT 0,     -- locked after 5
    last_login      DATETIME     NULL,
    CONSTRAINT fk_account_student FOREIGN KEY (student_id)
        REFERENCES students(student_id) ON DELETE CASCADE,
    CONSTRAINT fk_account_faculty FOREIGN KEY (faculty_id)
        REFERENCES faculty(faculty_id) ON DELETE CASCADE,
    CONSTRAINT fk_account_admin FOREIGN KEY (admin_id)
        REFERENCES admin_staff(admin_id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Academic catalogue
-- -----------------------------------------------------------------------------
CREATE TABLE courses (
    course_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code          VARCHAR(15)  NOT NULL UNIQUE,              -- e.g. CS313
    title         VARCHAR(150) NOT NULL,
    credits       DECIMAL(3,1) NOT NULL DEFAULT 1.0,
    level         SMALLINT UNSIGNED NOT NULL DEFAULT 100,    -- 100..400
    description   TEXT         NULL,
    department_id INT UNSIGNED NOT NULL,
    is_active     BOOLEAN      NOT NULL DEFAULT TRUE,        -- retired courses keep their history
    CONSTRAINT fk_course_department FOREIGN KEY (department_id)
        REFERENCES departments(department_id) ON DELETE RESTRICT,
    CONSTRAINT chk_course_credits CHECK (credits > 0),
    INDEX idx_course_department (department_id)
) ENGINE=InnoDB;

-- Course X requires course Y (self-referencing many-to-many)
CREATE TABLE course_prerequisites (
    course_id       INT UNSIGNED NOT NULL,
    prerequisite_id INT UNSIGNED NOT NULL,
    PRIMARY KEY (course_id, prerequisite_id),
    CONSTRAINT fk_prereq_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id),
    CONSTRAINT fk_prereq_required FOREIGN KEY (prerequisite_id)
        REFERENCES courses(course_id),
    CONSTRAINT chk_prereq_not_self CHECK (course_id <> prerequisite_id)
) ENGINE=InnoDB;

-- Which courses make up each programme's curriculum
CREATE TABLE programme_courses (
    programme_id INT UNSIGNED NOT NULL,
    course_id    INT UNSIGNED NOT NULL,
    is_required  BOOLEAN NOT NULL DEFAULT TRUE,              -- FALSE = elective
    PRIMARY KEY (programme_id, course_id),
    CONSTRAINT fk_pc_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE CASCADE,
    CONSTRAINT fk_pc_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE semesters (
    semester_id       INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    academic_year     VARCHAR(9) NOT NULL,                   -- e.g. 2026/2027
    term              ENUM('Fall','Spring','Summer') NOT NULL,
    start_date        DATE NOT NULL,
    end_date          DATE NOT NULL,
    registration_open BOOLEAN NOT NULL DEFAULT FALSE,
    UNIQUE KEY uq_semester (academic_year, term),
    CONSTRAINT chk_semester_dates CHECK (end_date > start_date)
) ENGINE=InnoDB;

-- A course taught in a particular semester by a particular lecturer
CREATE TABLE course_offerings (
    offering_id INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    course_id   INT UNSIGNED NOT NULL,
    semester_id INT UNSIGNED NOT NULL,
    lecturer_id INT UNSIGNED NULL,
    section     VARCHAR(5)   NOT NULL DEFAULT 'A',
    capacity    SMALLINT UNSIGNED NOT NULL DEFAULT 60,
    UNIQUE KEY uq_offering (course_id, semester_id, section),
    CONSTRAINT fk_offering_course FOREIGN KEY (course_id)
        REFERENCES courses(course_id) ON DELETE RESTRICT,
    CONSTRAINT fk_offering_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT fk_offering_lecturer FOREIGN KEY (lecturer_id)
        REFERENCES faculty(faculty_id) ON DELETE SET NULL,
    CONSTRAINT chk_offering_capacity CHECK (capacity > 0),
    INDEX idx_offering_lecturer (lecturer_id),
    INDEX idx_offering_semester (semester_id)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Enrollment life cycle (Figure 7). A lecturer (or the Registry) requests a
-- seat for a student (Pending); the head of the course's department approves
-- or rejects it; the student registers an Approved request while the
-- semester's registration window is open. Rejected / Withdrawn / Dropped are
-- final: a new request creates a new row, so the history is kept.
-- -----------------------------------------------------------------------------
CREATE TABLE enrollments (
    enrollment_id    INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id       INT UNSIGNED NOT NULL,
    offering_id      INT UNSIGNED NOT NULL,
    status           ENUM('Pending','Approved','Rejected','Withdrawn','Registered','Dropped')
                         NOT NULL DEFAULT 'Pending',
    requested_by     INT UNSIGNED NULL,                      -- user who requested (lecturer / admin)
    decided_by       INT UNSIGNED NULL,                      -- user who approved / rejected
    requested_at     DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP,
    decided_at       DATETIME     NULL,
    rejection_reason VARCHAR(255) NULL,
    CONSTRAINT fk_enrollment_student FOREIGN KEY (student_id)
        REFERENCES students(student_id) ON DELETE RESTRICT,
    CONSTRAINT fk_enrollment_offering FOREIGN KEY (offering_id)
        REFERENCES course_offerings(offering_id) ON DELETE RESTRICT,
    CONSTRAINT fk_enrollment_requester FOREIGN KEY (requested_by)
        REFERENCES user_accounts(user_id) ON DELETE SET NULL,
    CONSTRAINT fk_enrollment_decider FOREIGN KEY (decided_by)
        REFERENCES user_accounts(user_id) ON DELETE SET NULL,
    INDEX idx_enrollment_student (student_id, status),
    INDEX idx_enrollment_offering (offering_id, status)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Grading
-- -----------------------------------------------------------------------------
CREATE TABLE grading_scale (
    letter      VARCHAR(2)   PRIMARY KEY,
    min_score   DECIMAL(5,2) NOT NULL,
    max_score   DECIMAL(5,2) NOT NULL,
    grade_point DECIMAL(3,2) NOT NULL
) ENGINE=InnoDB;

-- letter and grade_point are filled in from grading_scale by triggers
CREATE TABLE grades (
    grade_id      INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    enrollment_id INT UNSIGNED NOT NULL UNIQUE,
    score         DECIMAL(5,2) NOT NULL,
    letter        VARCHAR(2)   NOT NULL DEFAULT '',
    grade_point   DECIMAL(3,2) NOT NULL DEFAULT 0.00,
    entered_by    INT UNSIGNED NULL,
    entered_at    DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_grade_enrollment FOREIGN KEY (enrollment_id)
        REFERENCES enrollments(enrollment_id) ON DELETE CASCADE,
    CONSTRAINT fk_grade_user FOREIGN KEY (entered_by)
        REFERENCES user_accounts(user_id) ON DELETE SET NULL,
    CONSTRAINT chk_score CHECK (score BETWEEN 0 AND 100)
) ENGINE=InnoDB;

-- Lookup table read by v_graduating_list
CREATE TABLE degree_classes (
    class_name VARCHAR(30)  PRIMARY KEY,
    min_cgpa   DECIMAL(3,2) NOT NULL,
    max_cgpa   DECIMAL(3,2) NOT NULL,
    rank_order TINYINT UNSIGNED NOT NULL
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Fees
-- -----------------------------------------------------------------------------
CREATE TABLE fee_items (
    fee_item_id  INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    programme_id INT UNSIGNED NOT NULL,
    semester_id  INT UNSIGNED NOT NULL,
    description  VARCHAR(100) NOT NULL,
    amount       DECIMAL(10,2) NOT NULL,
    CONSTRAINT fk_fee_programme FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE CASCADE,
    CONSTRAINT fk_fee_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT chk_fee_amount CHECK (amount >= 0),
    INDEX idx_fee_semester (semester_id, programme_id)
) ENGINE=InnoDB;

CREATE TABLE fee_payments (
    payment_id   INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id   INT UNSIGNED NOT NULL,
    semester_id  INT UNSIGNED NOT NULL,
    amount       DECIMAL(10,2) NOT NULL,
    payment_date DATE         NOT NULL,
    method       ENUM('Cash','Bank','MobileMoney','Card','Scholarship') NOT NULL,
    receipt_no   VARCHAR(30)  NOT NULL UNIQUE,
    recorded_by  INT UNSIGNED NULL,
    CONSTRAINT fk_payment_student FOREIGN KEY (student_id)
        REFERENCES students(student_id) ON DELETE RESTRICT,
    CONSTRAINT fk_payment_semester FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT,
    CONSTRAINT fk_payment_user FOREIGN KEY (recorded_by)
        REFERENCES user_accounts(user_id) ON DELETE SET NULL,
    CONSTRAINT chk_payment_amount CHECK (amount > 0),
    INDEX idx_payment_student (student_id, semester_id)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Audit trail. user_id is deliberately not a foreign key, so the log survives
-- when an account is deleted.
-- -----------------------------------------------------------------------------
CREATE TABLE audit_log (
    audit_id   BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    user_id    INT UNSIGNED NULL,
    action     VARCHAR(20)  NOT NULL,                        -- CREATE / UPDATE / DELETE / LOGIN ...
    table_name VARCHAR(50)  NOT NULL,
    record_id  INT UNSIGNED NULL,
    old_value  VARCHAR(500) NULL,
    new_value  VARCHAR(500) NULL,
    logged_at  DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_audit_time (logged_at),
    INDEX idx_audit_user (user_id)
) ENGINE=InnoDB;

-- -----------------------------------------------------------------------------
-- Settings of this installation, e.g. institution_name (printed on reports).
-- Shared by every computer that uses this database.
-- -----------------------------------------------------------------------------
CREATE TABLE app_settings (
    setting_key   VARCHAR(50)  PRIMARY KEY,
    setting_value VARCHAR(255) NOT NULL
) ENGINE=InnoDB;

-- =============================================================================
-- Triggers (ECA rules). They hold even when someone edits the tables directly
-- (Workbench, scripts) instead of using the app. The app sets the session
-- variable @uarms_user_id after login so the triggers know who acted.
-- =============================================================================
DELIMITER $$

-- 1. ON insert grade: derive letter + grade point, refuse ungraded states, log it.
CREATE TRIGGER trg_grades_before_insert BEFORE INSERT ON grades
FOR EACH ROW
BEGIN
    IF (SELECT status FROM enrollments WHERE enrollment_id = NEW.enrollment_id) <> 'Registered' THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'Only Registered enrollments can be graded.';
    END IF;
    SELECT letter, grade_point INTO @g_letter, @g_point FROM grading_scale
     WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1;
    SET NEW.letter = @g_letter, NEW.grade_point = @g_point,
        NEW.entered_by = COALESCE(NEW.entered_by, @uarms_user_id);
    IF COALESCE(@uarms_seeding, 0) = 0 THEN
        INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value)
        VALUES (@uarms_user_id, 'CREATE', 'grades', NEW.enrollment_id, NULL,
                CONCAT(NEW.score, ' (', NEW.letter, ')'));
    END IF;
END$$

-- 2. ON update grade: re-derive letter + grade point and log old -> new.
CREATE TRIGGER trg_grades_before_update BEFORE UPDATE ON grades
FOR EACH ROW
BEGIN
    SELECT letter, grade_point INTO @g_letter, @g_point FROM grading_scale
     WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1;
    SET NEW.letter = @g_letter, NEW.grade_point = @g_point;
    IF NEW.score <> OLD.score THEN
        INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value)
        VALUES (@uarms_user_id, 'UPDATE', 'grades', NEW.enrollment_id,
                CONCAT(OLD.score, ' (', OLD.letter, ')'), CONCAT(NEW.score, ' (', NEW.letter, ')'));
    END IF;
END$$

-- 3. ON delete grade: log what was removed.
CREATE TRIGGER trg_grades_before_delete BEFORE DELETE ON grades
FOR EACH ROW
BEGIN
    INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value)
    VALUES (@uarms_user_id, 'DELETE', 'grades', OLD.enrollment_id,
            CONCAT(OLD.score, ' (', OLD.letter, ')'), NULL);
END$$

-- 4. ON insert enrollment as Registered: the offering must have a free seat.
CREATE TRIGGER trg_enrollments_before_insert BEFORE INSERT ON enrollments
FOR EACH ROW
BEGIN
    IF NEW.status = 'Registered' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status = 'Registered')
       >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
    END IF;
END$$

-- 5. ON status change: only the transitions of Figure 7 are allowed, and
--    moving into Registered needs a free seat.
CREATE TRIGGER trg_enrollments_before_update BEFORE UPDATE ON enrollments
FOR EACH ROW
BEGIN
    IF NEW.status <> OLD.status THEN
        IF NOT ((OLD.status = 'Pending'    AND NEW.status IN ('Approved','Rejected','Withdrawn'))
             OR (OLD.status = 'Approved'   AND NEW.status = 'Registered')
             OR (OLD.status = 'Registered' AND NEW.status = 'Dropped')) THEN
            SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'Illegal enrollment status change.';
        END IF;
        IF NEW.status = 'Registered' AND
           (SELECT COUNT(*) FROM enrollments
             WHERE offering_id = NEW.offering_id AND status = 'Registered')
           >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
            SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
        END IF;
    END IF;
END$$

DELIMITER ;

-- =============================================================================
-- Reporting views
-- =============================================================================

-- One row per graded course attempt, with everything a transcript needs
CREATE VIEW v_transcript AS
SELECT  s.student_id,
        s.index_number,
        CONCAT(s.first_name, ' ', s.last_name) AS student_name,
        sem.semester_id,
        sem.academic_year,
        sem.term,
        c.course_id,
        c.code                         AS course_code,
        c.title                        AS course_title,
        c.credits,
        g.score,
        g.letter,
        g.grade_point,
        c.credits * g.grade_point      AS quality_points
FROM    grades g
JOIN    enrollments e      ON e.enrollment_id = g.enrollment_id
JOIN    students s         ON s.student_id = e.student_id
JOIN    course_offerings o ON o.offering_id = e.offering_id
JOIN    courses c          ON c.course_id = o.course_id
JOIN    semesters sem      ON sem.semester_id = o.semester_id
WHERE   e.status = 'Registered';

-- Cumulative GPA per student
CREATE VIEW v_student_cgpa AS
SELECT  student_id,
        index_number,
        student_name,
        SUM(credits)                                 AS credits_attempted,
        SUM(IF(grade_point > 0, credits, 0))         AS credits_earned,
        ROUND(SUM(quality_points) / SUM(credits), 2) AS cgpa
FROM    v_transcript
GROUP BY student_id, index_number, student_name;

-- Graduating list: students who have earned (passed) their programme's required credits
CREATE VIEW v_graduating_list AS
SELECT  cg.student_id,
        cg.index_number,
        cg.student_name,
        s.expected_graduation_year,
        pr.programme_id,
        pr.code              AS programme_code,
        pr.name              AS programme,
        cg.credits_attempted,
        cg.credits_earned,
        cg.cgpa,
        dc.class_name        AS degree_class,
        dc.rank_order
FROM    v_student_cgpa cg
JOIN    students s        ON s.student_id = cg.student_id
JOIN    programmes pr     ON pr.programme_id = s.programme_id
JOIN    degree_classes dc ON cg.cgpa BETWEEN dc.min_cgpa AND dc.max_cgpa
WHERE   cg.credits_earned >= pr.required_credits
  AND   s.status IN ('Active','Graduated');

-- Fee balance per student per semester (from the student's admission year on)
CREATE VIEW v_fee_balance AS
SELECT  s.student_id,
        s.index_number,
        CONCAT(s.first_name, ' ', s.last_name) AS student_name,
        s.programme_id,
        s.status,
        sem.semester_id,
        sem.academic_year,
        sem.term,
        COALESCE((SELECT SUM(fi.amount) FROM fee_items fi
                  WHERE fi.semester_id = sem.semester_id
                    AND fi.programme_id = s.programme_id), 0) AS billed,
        COALESCE((SELECT SUM(fp.amount) FROM fee_payments fp
                  WHERE fp.semester_id = sem.semester_id
                    AND fp.student_id = s.student_id), 0)     AS paid
FROM    students s
CROSS JOIN semesters sem
WHERE   CAST(LEFT(sem.academic_year, 4) AS UNSIGNED) >= s.admission_year;

-- =============================================================================
-- Stored procedure: the graduating list for a year and/or programme
-- (0 or NULL = all). Used by GraduatingListReport.
-- =============================================================================
DELIMITER $$
CREATE PROCEDURE sp_graduating_list(IN p_year INT, IN p_programme_id INT)
BEGIN
    SELECT  student_id, index_number, student_name, expected_graduation_year,
            programme_id, programme_code, programme, credits_earned, cgpa, degree_class
    FROM    v_graduating_list
    WHERE   (p_year IS NULL OR p_year = 0 OR expected_graduation_year = p_year)
      AND   (p_programme_id IS NULL OR p_programme_id = 0 OR programme_id = p_programme_id)
    ORDER BY rank_order, cgpa DESC, student_name;
END$$
DELIMITER ;
