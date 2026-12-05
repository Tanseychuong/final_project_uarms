-- UARMS full backup (schema + sample data, views, triggers), made with mysqldump.
-- Restore on any MySQL 8 server:   mysql -u root -p < database/uarms_backup.sql
-- Equivalent to running schema.sql then seed.sql.
-- MySQL dump 10.13  Distrib 8.0.46, for Win64 (x86_64)
--
-- Host: localhost    Database: uarms
-- ------------------------------------------------------
-- Server version	8.0.46

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!50503 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `uarms`
--

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `uarms` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci */ /*!80016 DEFAULT ENCRYPTION='N' */;

USE `uarms`;

--
-- Table structure for table `admin_staff`
--

DROP TABLE IF EXISTS `admin_staff`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `admin_staff` (
  `person_id` int unsigned NOT NULL,
  `staff_number` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `office` varchar(100) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Registry',
  `position` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `hire_date` date DEFAULT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `staff_number` (`staff_number`),
  CONSTRAINT `fk_admin_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `admin_staff`
--

LOCK TABLES `admin_staff` WRITE;
/*!40000 ALTER TABLE `admin_staff` DISABLE KEYS */;
INSERT INTO `admin_staff` VALUES (1,'ADM-001','Registry','Registrar','2018-08-01');
/*!40000 ALTER TABLE `admin_staff` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `audit_log`
--

DROP TABLE IF EXISTS `audit_log`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `audit_log` (
  `log_id` bigint unsigned NOT NULL AUTO_INCREMENT,
  `user_id` int unsigned DEFAULT NULL,
  `action` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `table_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `record_id` varchar(50) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `details` varchar(500) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `logged_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`log_id`),
  KEY `fk_audit_user` (`user_id`),
  KEY `idx_audit_time` (`logged_at`),
  CONSTRAINT `fk_audit_user` FOREIGN KEY (`user_id`) REFERENCES `user_accounts` (`user_id`) ON DELETE SET NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `audit_log`
--

LOCK TABLES `audit_log` WRITE;
/*!40000 ALTER TABLE `audit_log` DISABLE KEYS */;
/*!40000 ALTER TABLE `audit_log` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_offerings`
--

DROP TABLE IF EXISTS `course_offerings`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `course_offerings` (
  `offering_id` int unsigned NOT NULL AUTO_INCREMENT,
  `course_id` int unsigned NOT NULL,
  `semester_id` int unsigned NOT NULL,
  `faculty_id` int unsigned DEFAULT NULL,
  `section` varchar(5) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'A',
  `capacity` smallint unsigned NOT NULL DEFAULT '60',
  PRIMARY KEY (`offering_id`),
  UNIQUE KEY `uq_offering` (`course_id`,`semester_id`,`section`),
  KEY `fk_offering_semester` (`semester_id`),
  KEY `idx_offering_faculty` (`faculty_id`),
  CONSTRAINT `fk_offering_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_offering_faculty` FOREIGN KEY (`faculty_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_offering_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_offerings`
--

LOCK TABLES `course_offerings` WRITE;
/*!40000 ALTER TABLE `course_offerings` DISABLE KEYS */;
INSERT INTO `course_offerings` VALUES (1,1,1,2,'A',60),(2,5,1,3,'A',80),(3,2,2,2,'A',60),(4,4,2,3,'A',50),(5,3,3,2,'A',60),(6,6,3,3,'A',60);
/*!40000 ALTER TABLE `course_offerings` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `courses`
--

DROP TABLE IF EXISTS `courses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `courses` (
  `course_id` int unsigned NOT NULL AUTO_INCREMENT,
  `code` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL,
  `title` varchar(150) COLLATE utf8mb4_unicode_ci NOT NULL,
  `credits` decimal(3,1) NOT NULL DEFAULT '1.0',
  `department_id` int unsigned NOT NULL,
  `description` text COLLATE utf8mb4_unicode_ci,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  PRIMARY KEY (`course_id`),
  UNIQUE KEY `code` (`code`),
  KEY `fk_course_department` (`department_id`),
  CONSTRAINT `fk_course_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_course_credits` CHECK ((`credits` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `courses`
--

LOCK TABLES `courses` WRITE;
/*!40000 ALTER TABLE `courses` DISABLE KEYS */;
INSERT INTO `courses` VALUES (1,'CS112','Computer Programming for CS',1.0,1,NULL,1),(2,'CS213','Object-Oriented Programming',1.0,1,NULL,1),(3,'CS313','Intermediate Computer Programming',1.0,1,NULL,1),(4,'CS341','Database Systems',1.0,1,NULL,1),(5,'MATH141','Calculus I',1.0,2,NULL,1),(6,'BA101','Foundations of Business',1.0,3,NULL,1);
/*!40000 ALTER TABLE `courses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `degree_classes`
--

DROP TABLE IF EXISTS `degree_classes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `degree_classes` (
  `class_name` varchar(30) COLLATE utf8mb4_unicode_ci NOT NULL,
  `min_cgpa` decimal(3,2) NOT NULL,
  `max_cgpa` decimal(3,2) NOT NULL,
  `rank_order` tinyint unsigned NOT NULL,
  PRIMARY KEY (`class_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `degree_classes`
--

LOCK TABLES `degree_classes` WRITE;
/*!40000 ALTER TABLE `degree_classes` DISABLE KEYS */;
INSERT INTO `degree_classes` VALUES ('First Class',3.60,4.00,1),('Pass',1.00,1.99,5),('Second Class Lower',2.50,2.99,3),('Second Class Upper',3.00,3.59,2),('Third Class',2.00,2.49,4);
/*!40000 ALTER TABLE `degree_classes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `departments`
--

DROP TABLE IF EXISTS `departments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `departments` (
  `department_id` int unsigned NOT NULL AUTO_INCREMENT,
  `code` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `name` varchar(100) COLLATE utf8mb4_unicode_ci NOT NULL,
  `created_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`department_id`),
  UNIQUE KEY `code` (`code`),
  UNIQUE KEY `name` (`name`)
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `departments`
--

LOCK TABLES `departments` WRITE;
/*!40000 ALTER TABLE `departments` DISABLE KEYS */;
INSERT INTO `departments` VALUES (1,'CS','Computer Science and Information Systems','2026-12-05 16:58:19'),(2,'ENG','Engineering','2026-12-05 16:58:19'),(3,'BA','Business Administration','2026-12-05 16:58:19'),(4,'HSS','Humanities and Social Sciences','2026-12-05 16:58:19');
/*!40000 ALTER TABLE `departments` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `enrollments`
--

DROP TABLE IF EXISTS `enrollments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `enrollments` (
  `enrollment_id` int unsigned NOT NULL AUTO_INCREMENT,
  `student_id` int unsigned NOT NULL,
  `offering_id` int unsigned NOT NULL,
  `enrolled_on` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `status` enum('Registered','Dropped','Completed') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Registered',
  PRIMARY KEY (`enrollment_id`),
  UNIQUE KEY `uq_enrollment` (`student_id`,`offering_id`),
  KEY `idx_enrollment_offering` (`offering_id`),
  CONSTRAINT `fk_enrollment_offering` FOREIGN KEY (`offering_id`) REFERENCES `course_offerings` (`offering_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_enrollment_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON DELETE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=12 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `enrollments`
--

LOCK TABLES `enrollments` WRITE;
/*!40000 ALTER TABLE `enrollments` DISABLE KEYS */;
INSERT INTO `enrollments` VALUES (1,4,1,'2026-12-05 16:58:19','Completed'),(2,4,2,'2026-12-05 16:58:19','Completed'),(3,4,3,'2026-12-05 16:58:19','Completed'),(4,4,4,'2026-12-05 16:58:19','Completed'),(5,4,5,'2026-12-05 16:58:19','Registered'),(6,5,1,'2026-12-05 16:58:19','Completed'),(7,5,2,'2026-12-05 16:58:19','Completed'),(8,5,3,'2026-12-05 16:58:19','Completed'),(9,5,4,'2026-12-05 16:58:19','Completed'),(10,5,5,'2026-12-05 16:58:19','Registered'),(11,6,6,'2026-12-05 16:58:19','Registered');
/*!40000 ALTER TABLE `enrollments` ENABLE KEYS */;
UNLOCK TABLES;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = utf8mb3 */ ;
/*!50003 SET character_set_results = utf8mb3 */ ;
/*!50003 SET collation_connection  = utf8mb3_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017*/ /*!50003 TRIGGER `trg_enrollments_capacity_ins` BEFORE INSERT ON `enrollments` FOR EACH ROW BEGIN
    IF NEW.status <> 'Dropped' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status <> 'Dropped')
       >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
    END IF;
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = utf8mb3 */ ;
/*!50003 SET character_set_results = utf8mb3 */ ;
/*!50003 SET collation_connection  = utf8mb3_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017*/ /*!50003 TRIGGER `trg_enrollments_capacity_upd` BEFORE UPDATE ON `enrollments` FOR EACH ROW BEGIN
    IF OLD.status = 'Dropped' AND NEW.status <> 'Dropped' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status <> 'Dropped')
       >= (SELECT capacity FROM course_offerings WHERE offering_id = NEW.offering_id) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'This course offering is full.';
    END IF;
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Table structure for table `faculty`
--

DROP TABLE IF EXISTS `faculty`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `faculty` (
  `person_id` int unsigned NOT NULL,
  `staff_number` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `department_id` int unsigned NOT NULL,
  `academic_rank` enum('Lecturer','Senior Lecturer','Assistant Professor','Associate Professor','Professor') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Lecturer',
  `highest_qualification` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `specialization` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `hire_date` date DEFAULT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `staff_number` (`staff_number`),
  KEY `idx_faculty_department` (`department_id`),
  CONSTRAINT `fk_faculty_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_faculty_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `faculty`
--

LOCK TABLES `faculty` WRITE;
/*!40000 ALTER TABLE `faculty` DISABLE KEYS */;
INSERT INTO `faculty` VALUES (2,'FAC-001',1,'Senior Lecturer','PhD Computer Science','Software Engineering','2015-01-10'),(3,'FAC-002',1,'Lecturer','MSc Data Science','Databases','2020-09-01');
/*!40000 ALTER TABLE `faculty` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `fee_items`
--

DROP TABLE IF EXISTS `fee_items`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `fee_items` (
  `fee_item_id` int unsigned NOT NULL AUTO_INCREMENT,
  `programme_id` int unsigned DEFAULT NULL,
  `semester_id` int unsigned NOT NULL,
  `description` varchar(100) COLLATE utf8mb4_unicode_ci NOT NULL,
  `amount` decimal(10,2) NOT NULL,
  PRIMARY KEY (`fee_item_id`),
  KEY `fk_fee_programme` (`programme_id`),
  KEY `fk_fee_semester` (`semester_id`),
  CONSTRAINT `fk_fee_programme` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_fee_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_fee_amount` CHECK ((`amount` >= 0))
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_items`
--

LOCK TABLES `fee_items` WRITE;
/*!40000 ALTER TABLE `fee_items` DISABLE KEYS */;
INSERT INTO `fee_items` VALUES (1,NULL,3,'Tuition',25000.00),(2,NULL,3,'Student services',1500.00),(3,1,3,'Computing lab fee',800.00);
/*!40000 ALTER TABLE `fee_items` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `fee_payments`
--

DROP TABLE IF EXISTS `fee_payments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `fee_payments` (
  `payment_id` int unsigned NOT NULL AUTO_INCREMENT,
  `student_id` int unsigned NOT NULL,
  `semester_id` int unsigned NOT NULL,
  `amount` decimal(10,2) NOT NULL,
  `method` enum('Cash','Bank','MobileMoney','Card','Scholarship') COLLATE utf8mb4_unicode_ci NOT NULL,
  `reference` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `paid_on` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `recorded_by` int unsigned DEFAULT NULL,
  PRIMARY KEY (`payment_id`),
  KEY `fk_payment_semester` (`semester_id`),
  KEY `fk_payment_admin` (`recorded_by`),
  KEY `idx_payment_student` (`student_id`,`semester_id`),
  CONSTRAINT `fk_payment_admin` FOREIGN KEY (`recorded_by`) REFERENCES `admin_staff` (`person_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_payment_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_payment_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_payment_amount` CHECK ((`amount` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_payments`
--

LOCK TABLES `fee_payments` WRITE;
/*!40000 ALTER TABLE `fee_payments` DISABLE KEYS */;
INSERT INTO `fee_payments` VALUES (1,4,3,27300.00,'Bank','BNK-88231','2026-12-05 16:58:19',1),(2,5,3,15000.00,'MobileMoney','MOMO-5521','2026-12-05 16:58:19',1);
/*!40000 ALTER TABLE `fee_payments` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `grade_scale`
--

DROP TABLE IF EXISTS `grade_scale`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `grade_scale` (
  `letter` varchar(2) COLLATE utf8mb4_unicode_ci NOT NULL,
  `min_score` decimal(5,2) NOT NULL,
  `max_score` decimal(5,2) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL,
  PRIMARY KEY (`letter`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grade_scale`
--

LOCK TABLES `grade_scale` WRITE;
/*!40000 ALTER TABLE `grade_scale` DISABLE KEYS */;
INSERT INTO `grade_scale` VALUES ('A',80.00,89.99,4.00),('A+',90.00,100.00,4.00),('B',70.00,74.99,3.00),('B+',75.00,79.99,3.50),('C',60.00,64.99,2.00),('C+',65.00,69.99,2.50),('D',50.00,54.99,1.00),('D+',55.00,59.99,1.50),('E',45.00,49.99,0.50),('F',0.00,44.99,0.00);
/*!40000 ALTER TABLE `grade_scale` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `grades`
--

DROP TABLE IF EXISTS `grades`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `grades` (
  `grade_id` int unsigned NOT NULL AUTO_INCREMENT,
  `enrollment_id` int unsigned NOT NULL,
  `score` decimal(5,2) NOT NULL,
  `letter` varchar(2) COLLATE utf8mb4_unicode_ci NOT NULL,
  `graded_by` int unsigned DEFAULT NULL,
  `graded_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`grade_id`),
  UNIQUE KEY `enrollment_id` (`enrollment_id`),
  KEY `fk_grade_letter` (`letter`),
  KEY `fk_grade_faculty` (`graded_by`),
  CONSTRAINT `fk_grade_enrollment` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_grade_faculty` FOREIGN KEY (`graded_by`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_grade_letter` FOREIGN KEY (`letter`) REFERENCES `grade_scale` (`letter`) ON UPDATE CASCADE,
  CONSTRAINT `chk_score` CHECK ((`score` between 0 and 100))
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grades`
--

LOCK TABLES `grades` WRITE;
/*!40000 ALTER TABLE `grades` DISABLE KEYS */;
INSERT INTO `grades` VALUES (1,1,92.00,'A+',2,'2026-12-05 16:58:19'),(2,2,85.00,'A',3,'2026-12-05 16:58:19'),(3,3,88.00,'A',2,'2026-12-05 16:58:19'),(4,4,79.00,'B+',3,'2026-12-05 16:58:19'),(5,6,71.00,'B',2,'2026-12-05 16:58:19'),(6,7,66.00,'C+',3,'2026-12-05 16:58:19'),(7,8,74.00,'B',2,'2026-12-05 16:58:19'),(8,9,62.00,'C',3,'2026-12-05 16:58:19');
/*!40000 ALTER TABLE `grades` ENABLE KEYS */;
UNLOCK TABLES;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = utf8mb3 */ ;
/*!50003 SET character_set_results = utf8mb3 */ ;
/*!50003 SET collation_connection  = utf8mb3_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017*/ /*!50003 TRIGGER `trg_grades_letter_ins` BEFORE INSERT ON `grades` FOR EACH ROW BEGIN
    SET NEW.letter = (SELECT letter FROM grade_scale
                      WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1);
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = utf8mb3 */ ;
/*!50003 SET character_set_results = utf8mb3 */ ;
/*!50003 SET collation_connection  = utf8mb3_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017*/ /*!50003 TRIGGER `trg_grades_letter_upd` BEFORE UPDATE ON `grades` FOR EACH ROW BEGIN
    SET NEW.letter = (SELECT letter FROM grade_scale
                      WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1);
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Table structure for table `persons`
--

DROP TABLE IF EXISTS `persons`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `persons` (
  `person_id` int unsigned NOT NULL AUTO_INCREMENT,
  `first_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `middle_name` varchar(50) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `last_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `date_of_birth` date DEFAULT NULL,
  `gender` enum('Male','Female','Other') COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `nationality` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `email` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `address` varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `person_type` enum('Student','Faculty','Admin') COLLATE utf8mb4_unicode_ci NOT NULL,
  `created_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `updated_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `email` (`email`),
  KEY `idx_person_name` (`last_name`,`first_name`)
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `persons`
--

LOCK TABLES `persons` WRITE;
/*!40000 ALTER TABLE `persons` DISABLE KEYS */;
INSERT INTO `persons` VALUES (1,'Ama',NULL,'Boateng',NULL,'Female','Ghanaian','registry@uarms.local','+233200000001',NULL,'Admin','2026-12-05 16:58:19','2026-12-05 16:58:19'),(2,'Kwame',NULL,'Mensah',NULL,'Male','Ghanaian','kmensah@uarms.local','+233200000002',NULL,'Faculty','2026-12-05 16:58:19','2026-12-05 16:58:19'),(3,'Esi',NULL,'Asante',NULL,'Female','Ghanaian','easante@uarms.local','+233200000003',NULL,'Faculty','2026-12-05 16:58:19','2026-12-05 16:58:19'),(4,'Abena',NULL,'Owusu',NULL,'Female','Ghanaian','aowusu@uarms.local','+233200000004',NULL,'Student','2026-12-05 16:58:19','2026-12-05 16:58:19'),(5,'Kofi',NULL,'Adjei',NULL,'Male','Ghanaian','kadjei@uarms.local','+233200000005',NULL,'Student','2026-12-05 16:58:19','2026-12-05 16:58:19'),(6,'Nana',NULL,'Darko',NULL,'Male','Nigerian','ndarko@uarms.local','+233200000006',NULL,'Student','2026-12-05 16:58:19','2026-12-05 16:58:19');
/*!40000 ALTER TABLE `persons` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `programme_courses`
--

DROP TABLE IF EXISTS `programme_courses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `programme_courses` (
  `programme_id` int unsigned NOT NULL,
  `course_id` int unsigned NOT NULL,
  `is_core` tinyint(1) NOT NULL DEFAULT '1',
  `recommended_year` tinyint unsigned DEFAULT NULL,
  PRIMARY KEY (`programme_id`,`course_id`),
  KEY `fk_pc_course` (`course_id`),
  CONSTRAINT `fk_pc_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_pc_programme` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programme_courses`
--

LOCK TABLES `programme_courses` WRITE;
/*!40000 ALTER TABLE `programme_courses` DISABLE KEYS */;
INSERT INTO `programme_courses` VALUES (1,1,1,1),(1,2,1,2),(1,3,1,3),(1,4,1,3),(1,5,1,1),(2,1,1,1),(2,4,1,3),(2,6,1,1);
/*!40000 ALTER TABLE `programme_courses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `programmes`
--

DROP TABLE IF EXISTS `programmes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `programmes` (
  `programme_id` int unsigned NOT NULL AUTO_INCREMENT,
  `department_id` int unsigned NOT NULL,
  `code` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `name` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `degree_type` enum('BSc','BA','MSc','MA','PhD','Diploma') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'BSc',
  `duration_years` tinyint unsigned NOT NULL DEFAULT '4',
  `required_credits` decimal(5,1) NOT NULL DEFAULT '40.0',
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  PRIMARY KEY (`programme_id`),
  UNIQUE KEY `code` (`code`),
  KEY `fk_programme_department` (`department_id`),
  CONSTRAINT `fk_programme_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programmes`
--

LOCK TABLES `programmes` WRITE;
/*!40000 ALTER TABLE `programmes` DISABLE KEYS */;
INSERT INTO `programmes` VALUES (1,1,'BSCS','Computer Science','BSc',4,4.0,1),(2,1,'BSMIS','Management Information Systems','BSc',4,40.0,1),(3,2,'BSCE','Computer Engineering','BSc',4,40.0,1),(4,3,'BSBA','Business Administration','BSc',4,40.0,1);
/*!40000 ALTER TABLE `programmes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `semesters`
--

DROP TABLE IF EXISTS `semesters`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `semesters` (
  `semester_id` int unsigned NOT NULL AUTO_INCREMENT,
  `academic_year` varchar(9) COLLATE utf8mb4_unicode_ci NOT NULL,
  `term` enum('Fall','Spring','Summer') COLLATE utf8mb4_unicode_ci NOT NULL,
  `start_date` date NOT NULL,
  `end_date` date NOT NULL,
  `registration_open` tinyint(1) NOT NULL DEFAULT '0',
  PRIMARY KEY (`semester_id`),
  UNIQUE KEY `uq_semester` (`academic_year`,`term`),
  CONSTRAINT `chk_semester_dates` CHECK ((`end_date` > `start_date`))
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `semesters`
--

LOCK TABLES `semesters` WRITE;
/*!40000 ALTER TABLE `semesters` DISABLE KEYS */;
INSERT INTO `semesters` VALUES (1,'2025/2026','Fall','2025-08-25','2025-12-15',0),(2,'2025/2026','Spring','2026-01-19','2026-05-15',0),(3,'2026/2027','Fall','2026-08-24','2026-12-14',1);
/*!40000 ALTER TABLE `semesters` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `students`
--

DROP TABLE IF EXISTS `students`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `students` (
  `person_id` int unsigned NOT NULL,
  `student_number` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `programme_id` int unsigned NOT NULL,
  `admission_year` year NOT NULL,
  `expected_grad_year` year DEFAULT NULL,
  `previous_school` varchar(150) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_name` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `status` enum('Active','Suspended','Withdrawn','Graduated') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Active',
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `student_number` (`student_number`),
  KEY `idx_student_programme` (`programme_id`),
  KEY `idx_student_status` (`status`),
  CONSTRAINT `fk_student_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_student_programme` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `students`
--

LOCK TABLES `students` WRITE;
/*!40000 ALTER TABLE `students` DISABLE KEYS */;
INSERT INTO `students` VALUES (4,'2023-0001',1,2023,2027,'Wesley Girls High School','Mr. Owusu','+233240000004','Active'),(5,'2023-0002',1,2023,2027,'Achimota School','Mrs. Adjei','+233240000005','Active'),(6,'2024-0001',2,2024,2028,'Kings College Lagos','Mr. Darko','+234800000006','Active');
/*!40000 ALTER TABLE `students` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `user_accounts`
--

DROP TABLE IF EXISTS `user_accounts`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `user_accounts` (
  `user_id` int unsigned NOT NULL AUTO_INCREMENT,
  `person_id` int unsigned NOT NULL,
  `username` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `password_salt` char(32) COLLATE utf8mb4_unicode_ci NOT NULL,
  `password_hash` char(64) COLLATE utf8mb4_unicode_ci NOT NULL,
  `role` enum('Student','Faculty','Admin') COLLATE utf8mb4_unicode_ci NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  `last_login` datetime DEFAULT NULL,
  PRIMARY KEY (`user_id`),
  UNIQUE KEY `person_id` (`person_id`),
  UNIQUE KEY `username` (`username`),
  CONSTRAINT `fk_account_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `user_accounts`
--

LOCK TABLES `user_accounts` WRITE;
/*!40000 ALTER TABLE `user_accounts` DISABLE KEYS */;
INSERT INTO `user_accounts` VALUES (1,1,'admin','8765ce066c4dbb90354977a500b87d5f','d4c3415014f73b9a38b6083cc64d88b04b3a33d58d3a275a29d20f8806506b1d','Admin',1,NULL),(2,2,'kmensah','8062f748d29addd928a8889fae9d28fc','dc5c1e141220949a9ba3130b0d630f77fcc2e4cac5fa6ef2f386ae86e032b0e5','Faculty',1,NULL),(3,3,'easante','97582535c0ecda25e41efb42e2e0073a','5beb1f2a009b3203682a1dbec40e1eac6b733abbd72758e63c3867236bc2446d','Faculty',1,NULL),(4,4,'aowusu','57498b3f76c9dc6e46e2cf6e7958fc56','0be81eb7c12e98d61af46fcd2eca42b2f985e5d4aa192fc3505aa08be50fea23','Student',1,NULL),(5,5,'kadjei','80e1513b792639c4f61bcd2e243b8dcd','52855360e6ca124cf439803e762c6f97eaea54865a9ab28dbd2c954f65cb9f7d','Student',1,NULL),(6,6,'ndarko','93238e71f3ada3a5f04d8c8476fcaeff','5f3ef23144bcba0a46cb7134cfe5662dfbf9cc5da0758e39d42047a9a6583174','Student',1,NULL);
/*!40000 ALTER TABLE `user_accounts` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Temporary view structure for view `v_fee_balance`
--

DROP TABLE IF EXISTS `v_fee_balance`;
/*!50001 DROP VIEW IF EXISTS `v_fee_balance`*/;
SET @saved_cs_client     = @@character_set_client;
/*!50503 SET character_set_client = utf8mb4 */;
/*!50001 CREATE VIEW `v_fee_balance` AS SELECT 
 1 AS `student_id`,
 1 AS `student_number`,
 1 AS `semester_id`,
 1 AS `academic_year`,
 1 AS `term`,
 1 AS `billed`,
 1 AS `paid`*/;
SET character_set_client = @saved_cs_client;

--
-- Temporary view structure for view `v_graduating_list`
--

DROP TABLE IF EXISTS `v_graduating_list`;
/*!50001 DROP VIEW IF EXISTS `v_graduating_list`*/;
SET @saved_cs_client     = @@character_set_client;
/*!50503 SET character_set_client = utf8mb4 */;
/*!50001 CREATE VIEW `v_graduating_list` AS SELECT 
 1 AS `student_id`,
 1 AS `student_number`,
 1 AS `student_name`,
 1 AS `programme_id`,
 1 AS `programme_code`,
 1 AS `programme`,
 1 AS `credits_attempted`,
 1 AS `cgpa`,
 1 AS `degree_class`*/;
SET character_set_client = @saved_cs_client;

--
-- Temporary view structure for view `v_student_cgpa`
--

DROP TABLE IF EXISTS `v_student_cgpa`;
/*!50001 DROP VIEW IF EXISTS `v_student_cgpa`*/;
SET @saved_cs_client     = @@character_set_client;
/*!50503 SET character_set_client = utf8mb4 */;
/*!50001 CREATE VIEW `v_student_cgpa` AS SELECT 
 1 AS `student_id`,
 1 AS `student_number`,
 1 AS `student_name`,
 1 AS `credits_attempted`,
 1 AS `cgpa`*/;
SET character_set_client = @saved_cs_client;

--
-- Temporary view structure for view `v_transcript`
--

DROP TABLE IF EXISTS `v_transcript`;
/*!50001 DROP VIEW IF EXISTS `v_transcript`*/;
SET @saved_cs_client     = @@character_set_client;
/*!50503 SET character_set_client = utf8mb4 */;
/*!50001 CREATE VIEW `v_transcript` AS SELECT 
 1 AS `student_id`,
 1 AS `student_number`,
 1 AS `student_name`,
 1 AS `academic_year`,
 1 AS `term`,
 1 AS `course_code`,
 1 AS `course_title`,
 1 AS `credits`,
 1 AS `score`,
 1 AS `letter`,
 1 AS `grade_point`,
 1 AS `quality_points`*/;
SET character_set_client = @saved_cs_client;

--
-- Dumping routines for database 'uarms'
--

--
-- Current Database: `uarms`
--

USE `uarms`;

--
-- Final view structure for view `v_fee_balance`
--

/*!50001 DROP VIEW IF EXISTS `v_fee_balance`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = utf8mb3 */;
/*!50001 SET character_set_results     = utf8mb3 */;
/*!50001 SET collation_connection      = utf8mb3_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 SQL SECURITY DEFINER */
/*!50001 VIEW `v_fee_balance` AS select `s`.`person_id` AS `student_id`,`s`.`student_number` AS `student_number`,`sem`.`semester_id` AS `semester_id`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,coalesce((select sum(`fi`.`amount`) from `fee_items` `fi` where ((`fi`.`semester_id` = `sem`.`semester_id`) and ((`fi`.`programme_id` is null) or (`fi`.`programme_id` = `s`.`programme_id`)))),0) AS `billed`,coalesce((select sum(`fp`.`amount`) from `fee_payments` `fp` where ((`fp`.`semester_id` = `sem`.`semester_id`) and (`fp`.`student_id` = `s`.`person_id`))),0) AS `paid` from (`students` `s` join `semesters` `sem`) */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_graduating_list`
--

/*!50001 DROP VIEW IF EXISTS `v_graduating_list`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = utf8mb3 */;
/*!50001 SET character_set_results     = utf8mb3 */;
/*!50001 SET collation_connection      = utf8mb3_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 SQL SECURITY DEFINER */
/*!50001 VIEW `v_graduating_list` AS select `cg`.`student_id` AS `student_id`,`cg`.`student_number` AS `student_number`,`cg`.`student_name` AS `student_name`,`pr`.`programme_id` AS `programme_id`,`pr`.`code` AS `programme_code`,`pr`.`name` AS `programme`,`cg`.`credits_attempted` AS `credits_attempted`,`cg`.`cgpa` AS `cgpa`,`dc`.`class_name` AS `degree_class` from (((`v_student_cgpa` `cg` join `students` `s` on((`s`.`person_id` = `cg`.`student_id`))) join `programmes` `pr` on((`pr`.`programme_id` = `s`.`programme_id`))) join `degree_classes` `dc` on((`cg`.`cgpa` between `dc`.`min_cgpa` and `dc`.`max_cgpa`))) where ((`cg`.`credits_attempted` >= `pr`.`required_credits`) and (`s`.`status` in ('Active','Graduated'))) order by `dc`.`rank_order`,`cg`.`cgpa` desc */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_student_cgpa`
--

/*!50001 DROP VIEW IF EXISTS `v_student_cgpa`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = utf8mb3 */;
/*!50001 SET character_set_results     = utf8mb3 */;
/*!50001 SET collation_connection      = utf8mb3_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 SQL SECURITY DEFINER */
/*!50001 VIEW `v_student_cgpa` AS select `v_transcript`.`student_id` AS `student_id`,`v_transcript`.`student_number` AS `student_number`,`v_transcript`.`student_name` AS `student_name`,sum(`v_transcript`.`credits`) AS `credits_attempted`,round((sum(`v_transcript`.`quality_points`) / sum(`v_transcript`.`credits`)),2) AS `cgpa` from `v_transcript` group by `v_transcript`.`student_id`,`v_transcript`.`student_number`,`v_transcript`.`student_name` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_transcript`
--

/*!50001 DROP VIEW IF EXISTS `v_transcript`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = utf8mb3 */;
/*!50001 SET character_set_results     = utf8mb3 */;
/*!50001 SET collation_connection      = utf8mb3_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 SQL SECURITY DEFINER */
/*!50001 VIEW `v_transcript` AS select `s`.`person_id` AS `student_id`,`s`.`student_number` AS `student_number`,concat(`p`.`first_name`,' ',`p`.`last_name`) AS `student_name`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,`c`.`code` AS `course_code`,`c`.`title` AS `course_title`,`c`.`credits` AS `credits`,`g`.`score` AS `score`,`g`.`letter` AS `letter`,`gs`.`grade_point` AS `grade_point`,(`c`.`credits` * `gs`.`grade_point`) AS `quality_points` from (((((((`grades` `g` join `enrollments` `e` on((`e`.`enrollment_id` = `g`.`enrollment_id`))) join `students` `s` on((`s`.`person_id` = `e`.`student_id`))) join `persons` `p` on((`p`.`person_id` = `s`.`person_id`))) join `course_offerings` `o` on((`o`.`offering_id` = `e`.`offering_id`))) join `courses` `c` on((`c`.`course_id` = `o`.`course_id`))) join `semesters` `sem` on((`sem`.`semester_id` = `o`.`semester_id`))) join `grade_scale` `gs` on((`gs`.`letter` = `g`.`letter`))) */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed
