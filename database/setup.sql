-- =============================================================================
-- UARMS - start-up data every installation needs. Run AFTER schema.sql:
--     mysql -u root -p uarms < database/setup.sql
--
-- Only the grading rules live here: no people, courses or logins. The app
-- runs schema.sql and this file by itself the first time it starts on a
-- computer without a 'uarms' database, then asks for the first administrator.
-- (database/seed.sql adds sample data for developers; it is not shipped.)
-- =============================================================================
USE uarms;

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

