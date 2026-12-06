-- UARMS full backup (schema + sample data, views, triggers), made with mysqldump.
-- Restore on any MySQL 8 server:   mysql -u root -p < database/uarms_backup.sql
-- Equivalent to running schema.sql then seed.sql.
-- MySQL dump 10.13  Distrib 8.0.46, for Win64 (x86_64)
--
-- Host: 127.0.0.1    Database: uarms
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
INSERT INTO `admin_staff` VALUES (1,'ADM-001','Registry','Registrar','2018-08-01'),(7,'ADM-002','Finance','Finance Officer','2019-02-11'),(8,'ADM-003','Admissions','Admissions Officer','2022-06-20');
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
) ENGINE=InnoDB AUTO_INCREMENT=12 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `audit_log`
--

LOCK TABLES `audit_log` WRITE;
/*!40000 ALTER TABLE `audit_log` DISABLE KEYS */;
INSERT INTO `audit_log` VALUES (1,1,'CREATE','persons','15','Fatima Ibrahim','2026-08-05 09:00:00'),(2,1,'UPDATE','semesters','5','registration opened','2026-08-01 08:00:00'),(3,1,'UPDATE','semesters','5','registration closed','2026-09-07 17:00:00'),(4,1,'UPDATE','persons','17','status Active -> Suspended','2026-10-02 10:30:00'),(5,1,'UPDATE','semesters','6','registration opened','2026-11-15 08:00:00'),(6,5,'ASSIGN','course_approvals','11','student=4 course=CS415 2026/2027 Spring','2026-11-20 10:00:00'),(7,4,'APPROVE','course_approvals','11','2025-0001 CS415 2026/2027 Spring','2026-11-22 09:00:00'),(8,8,'REJECT','course_approvals','18','2025-0003 ECON101 2026/2027 Spring','2026-11-24 11:00:00'),(9,10,'REGISTER','enrollments','7','student=4 course=CS415','2026-12-01 08:00:00'),(10,2,'PAYMENT','fee_payments','31','student=4 GHS 10000.00','2026-12-01 09:00:00'),(11,4,'CREATE','grades','3','CS213: 88.00 (A)','2026-05-20 16:00:00');
/*!40000 ALTER TABLE `audit_log` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_approvals`
--

DROP TABLE IF EXISTS `course_approvals`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `course_approvals` (
  `approval_id` int unsigned NOT NULL AUTO_INCREMENT,
  `student_id` int unsigned NOT NULL,
  `course_id` int unsigned NOT NULL,
  `semester_id` int unsigned NOT NULL,
  `assigned_by` int unsigned DEFAULT NULL,
  `assigned_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `status` enum('Pending','Approved','Rejected') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Pending',
  `reviewed_by` int unsigned DEFAULT NULL,
  `reviewed_at` datetime DEFAULT NULL,
  `remarks` varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  PRIMARY KEY (`approval_id`),
  UNIQUE KEY `uq_approval` (`student_id`,`course_id`,`semester_id`),
  KEY `fk_approval_course` (`course_id`),
  KEY `fk_approval_assigner` (`assigned_by`),
  KEY `fk_approval_reviewer` (`reviewed_by`),
  KEY `idx_approval_status` (`status`),
  KEY `idx_approval_semester` (`semester_id`),
  CONSTRAINT `fk_approval_assigner` FOREIGN KEY (`assigned_by`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_approval_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_approval_reviewer` FOREIGN KEY (`reviewed_by`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_approval_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_approval_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=24 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_approvals`
--

LOCK TABLES `course_approvals` WRITE;
/*!40000 ALTER TABLE `course_approvals` DISABLE KEYS */;
INSERT INTO `course_approvals` VALUES (1,4,3,5,3,'2026-07-20 10:00:00','Approved',2,'2026-07-22 09:00:00','Core year-2 course'),(2,4,7,5,3,'2026-07-20 10:05:00','Approved',2,'2026-07-22 09:01:00',NULL),(3,5,3,5,3,'2026-07-20 10:10:00','Approved',2,'2026-07-22 09:02:00',NULL),(4,5,14,5,2,'2026-07-21 11:00:00','Approved',11,'2026-07-23 14:00:00',NULL),(5,6,14,5,3,'2026-07-21 11:05:00','Approved',11,'2026-07-23 14:01:00',NULL),(6,6,7,5,3,'2026-07-21 11:06:00','Approved',2,'2026-07-22 09:05:00','Elective'),(7,13,7,5,9,'2026-07-21 12:00:00','Approved',2,'2026-07-22 09:06:00',NULL),(8,15,1,5,2,'2026-08-10 09:00:00','Approved',2,'2026-08-10 15:00:00','First-year core'),(9,15,14,5,2,'2026-08-10 09:01:00','Approved',11,'2026-08-11 10:00:00','First-year core'),(10,17,6,5,10,'2026-08-12 08:30:00','Approved',10,'2026-08-12 08:35:00',NULL),(11,4,15,6,3,'2026-11-20 10:00:00','Approved',2,'2026-11-22 09:00:00','Final-year core'),(12,4,9,6,2,'2026-11-20 10:02:00','Approved',9,'2026-11-24 13:00:00',NULL),(13,4,13,6,2,'2026-11-25 16:00:00','Pending',NULL,NULL,'Elective outside the major'),(14,5,15,6,3,'2026-11-20 10:05:00','Approved',2,'2026-11-22 09:02:00',NULL),(15,5,9,6,2,'2026-11-26 09:30:00','Pending',NULL,NULL,NULL),(16,6,10,6,3,'2026-11-21 14:00:00','Approved',10,'2026-11-23 10:00:00','MIS core'),(17,6,2,6,3,'2026-11-21 14:01:00','Approved',2,'2026-11-22 09:10:00',NULL),(18,6,13,6,3,'2026-11-21 14:02:00','Rejected',11,'2026-11-24 11:00:00','Complete WRIT111 first'),(19,13,2,6,9,'2026-11-22 08:00:00','Approved',2,'2026-11-22 15:00:00',NULL),(20,13,4,6,9,'2026-11-27 12:00:00','Pending',NULL,NULL,'CE elective'),(21,15,2,6,2,'2026-11-23 09:00:00','Approved',2,'2026-11-23 09:30:00',NULL),(22,15,9,6,3,'2026-11-28 10:00:00','Pending',NULL,NULL,NULL),(23,15,10,6,2,'2026-11-28 10:05:00','Pending',NULL,NULL,'Minor in business');
/*!40000 ALTER TABLE `course_approvals` ENABLE KEYS */;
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
) ENGINE=InnoDB AUTO_INCREMENT=33 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_offerings`
--

LOCK TABLES `course_offerings` WRITE;
/*!40000 ALTER TABLE `course_offerings` DISABLE KEYS */;
INSERT INTO `course_offerings` VALUES (1,1,1,2,'A',60),(2,5,1,12,'A',80),(3,14,1,11,'A',60),(4,6,1,10,'A',60),(5,2,2,2,'A',60),(6,9,2,9,'A',60),(7,13,2,11,'A',70),(8,10,2,10,'A',60),(9,1,3,3,'A',60),(10,5,3,12,'A',80),(11,7,3,2,'A',50),(12,6,3,10,'A',60),(13,8,3,9,'A',40),(14,2,4,2,'A',60),(15,4,4,3,'A',50),(16,12,4,11,'A',90),(17,11,4,10,'A',60),(18,9,4,12,'A',60),(19,3,5,2,'A',60),(20,6,5,10,'A',60),(21,7,5,3,'A',50),(22,8,5,9,'A',40),(23,14,5,11,'A',60),(24,1,5,3,'A',60),(25,4,6,3,'A',50),(26,15,6,2,'A',40),(27,9,6,12,'A',60),(28,10,6,10,'A',60),(29,13,6,11,'A',70),(30,2,6,2,'A',40),(31,2,6,3,'B',30),(32,5,6,NULL,'A',80);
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
) ENGINE=InnoDB AUTO_INCREMENT=17 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `courses`
--

LOCK TABLES `courses` WRITE;
/*!40000 ALTER TABLE `courses` DISABLE KEYS */;
INSERT INTO `courses` VALUES (1,'CS112','Computer Programming for CS',1.0,1,'Problem solving and programming in Python.',1),(2,'CS213','Object-Oriented Programming',1.0,1,'Classes, inheritance and polymorphism in Java.',1),(3,'CS313','Intermediate Computer Programming',1.0,1,'C++, memory management, templates and databases.',1),(4,'CS341','Database Systems',1.0,1,'Relational design, SQL and transactions.',1),(5,'MATH141','Calculus I',1.0,2,'Limits, derivatives and integrals.',1),(6,'BA101','Foundations of Business',1.0,3,'How organisations create value.',1),(7,'CS221','Data Structures and Algorithms',1.0,1,'Lists, trees, graphs, sorting and complexity.',1),(8,'ENG211','Digital Logic Design',1.0,2,'Boolean algebra, gates and sequential circuits.',1),(9,'MATH221','Linear Algebra',1.0,2,'Vectors, matrices and linear transformations.',1),(10,'BA202','Principles of Accounting',1.0,3,'Financial statements and bookkeeping.',1),(11,'BA305','Marketing Management',1.0,3,'Markets, customers and the marketing mix.',1),(12,'SOC101','Leadership Seminar I',0.5,4,'Ethics, citizenship and leadership.',1),(13,'ECON101','Principles of Microeconomics',1.0,4,'Supply, demand and market structures.',1),(14,'WRIT111','Written and Oral Communication',1.0,4,'Academic writing and public speaking.',1),(15,'CS415','Software Engineering',1.0,1,'Team projects, requirements, testing and design.',1),(16,'CS199','Introduction to Visual Basic',1.0,1,'Retired course kept for old transcripts.',0);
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
  `head_faculty_id` int unsigned DEFAULT NULL,
  `created_at` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`department_id`),
  UNIQUE KEY `code` (`code`),
  UNIQUE KEY `name` (`name`),
  KEY `fk_department_head` (`head_faculty_id`),
  CONSTRAINT `fk_department_head` FOREIGN KEY (`head_faculty_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `departments`
--

LOCK TABLES `departments` WRITE;
/*!40000 ALTER TABLE `departments` DISABLE KEYS */;
INSERT INTO `departments` VALUES (1,'CS','Computer Science and Information Systems',2,'2026-12-06 14:38:12'),(2,'ENG','Engineering',9,'2026-12-06 14:38:12'),(3,'BA','Business Administration',10,'2026-12-06 14:38:12'),(4,'HSS','Humanities and Social Sciences',11,'2026-12-06 14:38:12');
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
) ENGINE=InnoDB AUTO_INCREMENT=50 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `enrollments`
--

LOCK TABLES `enrollments` WRITE;
/*!40000 ALTER TABLE `enrollments` DISABLE KEYS */;
INSERT INTO `enrollments` VALUES (1,4,9,'2025-08-20 10:00:00','Completed'),(2,4,10,'2025-08-20 10:01:00','Completed'),(3,4,14,'2026-01-14 09:00:00','Completed'),(4,4,15,'2026-01-14 09:01:00','Completed'),(5,4,19,'2026-08-18 12:00:00','Registered'),(6,4,21,'2026-08-18 12:01:00','Registered'),(7,4,26,'2026-12-01 08:00:00','Registered'),(8,5,9,'2025-08-21 10:00:00','Completed'),(9,5,10,'2025-08-21 10:01:00','Completed'),(10,5,14,'2026-01-15 09:00:00','Completed'),(11,5,15,'2026-01-15 09:01:00','Completed'),(12,5,19,'2026-08-19 12:00:00','Registered'),(13,5,23,'2026-08-19 12:01:00','Registered'),(14,6,9,'2025-08-21 11:00:00','Completed'),(15,6,12,'2025-08-21 11:01:00','Completed'),(16,6,16,'2026-01-15 11:00:00','Completed'),(17,6,23,'2026-08-19 13:00:00','Registered'),(18,6,21,'2026-08-19 13:01:00','Dropped'),(19,13,10,'2025-08-22 10:00:00','Completed'),(20,13,13,'2025-08-22 10:01:00','Completed'),(21,13,9,'2025-08-22 10:02:00','Completed'),(22,13,18,'2026-01-16 10:00:00','Completed'),(23,13,21,'2026-08-20 10:00:00','Registered'),(24,14,4,'2024-08-20 09:00:00','Completed'),(25,14,3,'2024-08-20 09:01:00','Completed'),(26,14,8,'2025-01-15 09:00:00','Completed'),(27,14,7,'2025-01-15 09:01:00','Completed'),(28,14,17,'2026-01-16 09:00:00','Completed'),(29,15,24,'2026-08-20 09:00:00','Registered'),(30,15,23,'2026-08-20 09:01:00','Registered'),(31,16,1,'2024-08-19 09:00:00','Completed'),(32,16,2,'2024-08-19 09:01:00','Completed'),(33,16,3,'2024-08-19 09:02:00','Completed'),(34,16,4,'2024-08-19 09:03:00','Completed'),(35,16,5,'2025-01-14 09:00:00','Completed'),(36,16,7,'2025-01-14 09:01:00','Completed'),(37,16,8,'2025-01-14 09:02:00','Completed'),(38,16,11,'2025-08-19 09:00:00','Completed'),(39,16,15,'2026-01-13 09:00:00','Completed'),(40,17,20,'2026-08-21 09:00:00','Registered'),(41,18,1,'2024-08-19 10:00:00','Completed'),(42,18,2,'2024-08-19 10:01:00','Completed'),(43,18,5,'2025-01-14 10:00:00','Completed'),(44,18,6,'2025-01-14 10:01:00','Completed'),(45,18,11,'2025-08-19 10:00:00','Completed'),(46,18,13,'2025-08-19 10:01:00','Completed'),(47,18,15,'2026-01-13 10:00:00','Completed'),(48,18,16,'2026-01-13 10:01:00','Completed'),(49,18,3,'2024-08-19 10:02:00','Completed');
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_enrollments_capacity_ins` BEFORE INSERT ON `enrollments` FOR EACH ROW BEGIN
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_enrollments_capacity_upd` BEFORE UPDATE ON `enrollments` FOR EACH ROW BEGIN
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
INSERT INTO `faculty` VALUES (2,'FAC-001',1,'Senior Lecturer','PhD Computer Science','Software Engineering','2015-01-10'),(3,'FAC-002',1,'Lecturer','MSc Data Science','Databases','2020-09-01'),(9,'FAC-003',2,'Associate Professor','PhD Electrical Engineering','Digital Systems','2012-08-15'),(10,'FAC-004',3,'Professor','PhD Business Administration','Strategy and Marketing','2010-01-05'),(11,'FAC-005',4,'Senior Lecturer','PhD Economics','Development Economics','2016-08-22'),(12,'FAC-006',2,'Lecturer','MPhil Mathematics','Applied Mathematics','2021-01-11');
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
) ENGINE=InnoDB AUTO_INCREMENT=27 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_items`
--

LOCK TABLES `fee_items` WRITE;
/*!40000 ALTER TABLE `fee_items` DISABLE KEYS */;
INSERT INTO `fee_items` VALUES (1,NULL,1,'Tuition',23000.00),(2,NULL,1,'Student services',1300.00),(3,NULL,2,'Tuition',23000.00),(4,NULL,2,'Student services',1300.00),(5,NULL,3,'Tuition',24000.00),(6,NULL,3,'Student services',1400.00),(7,1,3,'Computing lab fee',750.00),(8,2,3,'Computing lab fee',750.00),(9,3,3,'Computing lab fee',750.00),(10,NULL,4,'Tuition',24000.00),(11,NULL,4,'Student services',1400.00),(12,1,4,'Computing lab fee',750.00),(13,2,4,'Computing lab fee',750.00),(14,3,4,'Computing lab fee',750.00),(15,NULL,5,'Tuition',25000.00),(16,NULL,5,'Student services',1500.00),(17,1,5,'Computing lab fee',800.00),(18,2,5,'Computing lab fee',800.00),(19,3,5,'Computing lab fee',800.00),(20,4,5,'Business case materials',600.00),(21,NULL,6,'Tuition',25000.00),(22,NULL,6,'Student services',1500.00),(23,1,6,'Computing lab fee',800.00),(24,2,6,'Computing lab fee',800.00),(25,3,6,'Computing lab fee',800.00),(26,4,6,'Business case materials',600.00);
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
) ENGINE=InnoDB AUTO_INCREMENT=33 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_payments`
--

LOCK TABLES `fee_payments` WRITE;
/*!40000 ALTER TABLE `fee_payments` DISABLE KEYS */;
INSERT INTO `fee_payments` VALUES (1,16,1,24300.00,'Bank','BNK-24001','2024-08-15 10:00:00',7),(2,18,1,24300.00,'Bank','BNK-24002','2024-08-16 10:00:00',7),(3,14,1,24300.00,'MobileMoney','MOMO-2401','2024-08-18 10:00:00',7),(4,16,2,24300.00,'Bank','BNK-25001','2025-01-10 10:00:00',7),(5,18,2,12150.00,'Scholarship','SCH-0007','2025-01-10 11:00:00',7),(6,18,2,12150.00,'Cash','RCPT-1102','2025-01-12 11:00:00',7),(7,14,2,24300.00,'MobileMoney','MOMO-2502','2025-01-13 10:00:00',7),(8,4,3,26150.00,'Bank','BNK-25101','2025-08-14 10:00:00',7),(9,5,3,26150.00,'Card','CARD-5521','2025-08-15 10:00:00',7),(10,6,3,26150.00,'Bank','BNK-25102','2025-08-15 12:00:00',7),(11,13,3,26150.00,'MobileMoney','MOMO-2531','2025-08-16 10:00:00',7),(12,14,3,25400.00,'MobileMoney','MOMO-2532','2025-08-16 11:00:00',7),(13,16,3,26150.00,'Bank','BNK-25103','2025-08-17 10:00:00',7),(14,18,3,26150.00,'Bank','BNK-25104','2025-08-17 11:00:00',7),(15,17,3,25400.00,'Bank','BNK-25105','2025-08-18 10:00:00',7),(16,4,4,26150.00,'Bank','BNK-26001','2026-01-12 10:00:00',7),(17,5,4,26150.00,'Card','CARD-6011','2026-01-12 11:00:00',7),(18,6,4,26150.00,'Bank','BNK-26002','2026-01-13 10:00:00',7),(19,13,4,26150.00,'MobileMoney','MOMO-2641','2026-01-13 11:00:00',7),(20,14,4,25400.00,'MobileMoney','MOMO-2642','2026-01-14 10:00:00',7),(21,16,4,26150.00,'Bank','BNK-26003','2026-01-14 11:00:00',7),(22,18,4,26150.00,'Bank','BNK-26004','2026-01-15 10:00:00',7),(23,17,4,20000.00,'Cash','RCPT-2207','2026-01-15 11:00:00',7),(24,4,5,27300.00,'Bank','BNK-88231','2026-08-12 10:00:00',1),(25,5,5,15000.00,'MobileMoney','MOMO-5521','2026-08-13 10:00:00',1),(26,6,5,27300.00,'Bank','BNK-88240','2026-08-13 11:00:00',7),(27,13,5,20000.00,'MobileMoney','MOMO-5530','2026-08-14 10:00:00',7),(28,14,5,27100.00,'Card','CARD-7120','2026-08-14 11:00:00',7),(29,15,5,27300.00,'Scholarship','SCH-0031','2026-08-15 10:00:00',7),(30,16,5,27300.00,'Bank','BNK-88251','2026-08-15 11:00:00',7),(31,4,6,10000.00,'MobileMoney','MOMO-6001','2026-12-01 09:00:00',7),(32,15,6,5000.00,'Cash','RCPT-3001','2026-12-02 09:00:00',7);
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
) ENGINE=InnoDB AUTO_INCREMENT=39 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grades`
--

LOCK TABLES `grades` WRITE;
/*!40000 ALTER TABLE `grades` DISABLE KEYS */;
INSERT INTO `grades` VALUES (1,1,92.00,'A+',3,'2026-12-06 14:38:12'),(2,2,85.00,'A',12,'2026-12-06 14:38:12'),(3,3,88.00,'A',2,'2026-12-06 14:38:12'),(4,4,79.00,'B+',3,'2026-12-06 14:38:12'),(5,8,71.00,'B',3,'2026-12-06 14:38:12'),(6,9,66.00,'C+',12,'2026-12-06 14:38:12'),(7,10,74.00,'B',2,'2026-12-06 14:38:12'),(8,11,62.00,'C',3,'2026-12-06 14:38:12'),(9,14,58.00,'D+',3,'2026-12-06 14:38:12'),(10,15,77.00,'B+',10,'2026-12-06 14:38:12'),(11,16,81.00,'A',11,'2026-12-06 14:38:12'),(12,19,90.00,'A+',12,'2026-12-06 14:38:12'),(13,20,83.00,'A',9,'2026-12-06 14:38:12'),(14,21,76.00,'B+',3,'2026-12-06 14:38:12'),(15,22,68.00,'C+',12,'2026-12-06 14:38:12'),(16,24,72.00,'B',10,'2026-12-06 14:38:12'),(17,25,65.00,'C+',11,'2026-12-06 14:38:12'),(18,26,70.00,'B',10,'2026-12-06 14:38:12'),(19,27,58.00,'D+',11,'2026-12-06 14:38:12'),(20,28,44.00,'F',10,'2026-12-06 14:38:12'),(21,31,88.00,'A',2,'2026-12-06 14:38:12'),(22,32,81.00,'A',12,'2026-12-06 14:38:12'),(23,33,79.00,'B+',11,'2026-12-06 14:38:12'),(24,34,86.00,'A',10,'2026-12-06 14:38:12'),(25,35,84.00,'A',2,'2026-12-06 14:38:12'),(26,36,77.00,'B+',11,'2026-12-06 14:38:12'),(27,37,91.00,'A+',10,'2026-12-06 14:38:12'),(28,38,80.00,'A',2,'2026-12-06 14:38:12'),(29,39,87.00,'A',3,'2026-12-06 14:38:12'),(30,41,75.00,'B+',2,'2026-12-06 14:38:12'),(31,42,70.00,'B',12,'2026-12-06 14:38:12'),(32,43,68.00,'C+',2,'2026-12-06 14:38:12'),(33,44,72.00,'B',9,'2026-12-06 14:38:12'),(34,45,66.00,'C+',2,'2026-12-06 14:38:12'),(35,46,64.00,'C',9,'2026-12-06 14:38:12'),(36,47,74.00,'B',3,'2026-12-06 14:38:12'),(37,48,80.00,'A',11,'2026-12-06 14:38:12'),(38,49,78.00,'B+',11,'2026-12-06 14:38:12');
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_grades_letter_ins` BEFORE INSERT ON `grades` FOR EACH ROW BEGIN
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_grades_letter_upd` BEFORE UPDATE ON `grades` FOR EACH ROW BEGIN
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
) ENGINE=InnoDB AUTO_INCREMENT=19 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `persons`
--

LOCK TABLES `persons` WRITE;
/*!40000 ALTER TABLE `persons` DISABLE KEYS */;
INSERT INTO `persons` VALUES (1,'Ama',NULL,'Boateng','1982-03-14','Female','Ghanaian','registry@uarms.local','+233200000001','Registry Block, Berekuso','Admin','2026-12-06 14:38:12','2026-12-06 14:38:12'),(2,'Kwame','Asare','Mensah','1978-07-02','Male','Ghanaian','kmensah@uarms.local','+233200000002','Faculty Housing 4, Berekuso','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(3,'Esi',NULL,'Asante','1989-11-20','Female','Ghanaian','easante@uarms.local','+233200000003','12 Oak Street, Accra','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(4,'Abena','Serwaa','Owusu','2006-05-09','Female','Ghanaian','aowusu@uarms.local','+233200000004','Hostel A, Room 12','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(5,'Kofi',NULL,'Adjei','2005-12-01','Male','Ghanaian','kadjei@uarms.local','+233200000005','Hostel B, Room 3','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(6,'Nana','Kwaku','Darko','2006-02-17','Male','Nigerian','ndarko@uarms.local','+233200000006','Hostel C, Room 21','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(7,'Yaw',NULL,'Boakye','1985-09-30','Male','Ghanaian','finance@uarms.local','+233200000007','Finance Office, Berekuso','Admin','2026-12-06 14:38:12','2026-12-06 14:38:12'),(8,'Efua',NULL,'Quaye','1990-01-25','Female','Ghanaian','admissions@uarms.local','+233200000008','Admissions Office, Berekuso','Admin','2026-12-06 14:38:12','2026-12-06 14:38:12'),(9,'Kojo',NULL,'Ampofo','1975-04-11','Male','Ghanaian','kampofo@uarms.local','+233200000009','Faculty Housing 1, Berekuso','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(10,'Akosua',NULL,'Frimpong','1972-08-19','Female','Ghanaian','afrimpong@uarms.local','+233200000010','7 Ring Road, Accra','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(11,'Selorm',NULL,'Agbeko','1981-06-06','Male','Togolese','sagbeko@uarms.local','+233200000011','Faculty Housing 9, Berekuso','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(12,'Daniel','Nii','Tetteh','1991-10-15','Male','Ghanaian','dtetteh@uarms.local','+233200000012','3 Palm Avenue, Tema','Faculty','2026-12-06 14:38:12','2026-12-06 14:38:12'),(13,'Adwoa',NULL,'Sarpong','2006-07-23','Female','Ghanaian','asarpong@uarms.local','+233200000013','Hostel A, Room 30','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(14,'Kwesi',NULL,'Appiah','2005-03-03','Male','Ghanaian','kappiah@uarms.local','+233200000014','Hostel D, Room 8','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(15,'Fatima',NULL,'Ibrahim','2007-09-12','Female','Ghanaian','fibrahim@uarms.local','+233200000015','Hostel B, Room 17','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(16,'Emmanuel',NULL,'Osei','2003-11-28','Male','Ghanaian','eosei@uarms.local','+233200000016','Off-campus, Kwabenya','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(17,'Grace','Afua','Nkrumah','2006-04-14','Female','Ghanaian','gnkrumah@uarms.local','+233200000017','Hostel C, Room 5','Student','2026-12-06 14:38:12','2026-12-06 14:38:12'),(18,'Samuel',NULL,'Quartey','2002-12-09','Male','Ghanaian','squartey@uarms.local','+233200000018','Off-campus, Madina','Student','2026-12-06 14:38:12','2026-12-06 14:38:12');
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
INSERT INTO `programme_courses` VALUES (1,1,1,1),(1,2,1,2),(1,3,1,3),(1,4,1,3),(1,5,1,1),(1,7,1,2),(1,9,1,2),(1,12,0,1),(1,14,1,1),(1,15,1,4),(2,1,1,1),(2,2,1,2),(2,4,1,3),(2,6,1,1),(2,7,0,2),(2,10,1,2),(2,12,0,1),(2,13,0,2),(2,14,1,1),(3,1,1,1),(3,2,1,2),(3,4,0,3),(3,5,1,1),(3,7,1,2),(3,8,1,2),(3,9,1,2),(4,6,1,1),(4,10,1,2),(4,11,1,3),(4,13,1,1),(4,14,1,1),(5,5,1,1),(5,6,0,1),(5,9,0,2),(5,13,1,1),(5,14,1,1);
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
) ENGINE=InnoDB AUTO_INCREMENT=6 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programmes`
--

LOCK TABLES `programmes` WRITE;
/*!40000 ALTER TABLE `programmes` DISABLE KEYS */;
INSERT INTO `programmes` VALUES (1,1,'BSCS','Computer Science','BSc',4,8.0,1),(2,1,'BSMIS','Management Information Systems','BSc',4,8.0,1),(3,2,'BSCE','Computer Engineering','BSc',4,8.0,1),(4,3,'BSBA','Business Administration','BSc',4,8.0,1),(5,4,'BAECO','Economics','BA',4,8.0,1);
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
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `semesters`
--

LOCK TABLES `semesters` WRITE;
/*!40000 ALTER TABLE `semesters` DISABLE KEYS */;
INSERT INTO `semesters` VALUES (1,'2024/2025','Fall','2024-08-26','2024-12-13',0),(2,'2024/2025','Spring','2025-01-20','2025-05-16',0),(3,'2025/2026','Fall','2025-08-25','2025-12-15',0),(4,'2025/2026','Spring','2026-01-19','2026-05-15',0),(5,'2026/2027','Fall','2026-08-24','2026-12-14',0),(6,'2026/2027','Spring','2027-01-18','2027-05-14',1);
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
INSERT INTO `students` VALUES (4,'2025-0001',1,2025,2029,'Wesley Girls High School','Mr. Owusu','+233240000004','Active'),(5,'2025-0002',1,2025,2029,'Achimota School','Mrs. Adjei','+233240000005','Active'),(6,'2025-0003',2,2025,2029,'Kings College Lagos','Mr. Darko','+234800000006','Active'),(13,'2025-0004',3,2025,2029,'Mfantsipim School','Mrs. Sarpong','+233240000013','Active'),(14,'2024-0001',4,2024,2028,'Prempeh College','Mr. Appiah','+233240000014','Active'),(15,'2026-0001',1,2026,2030,'Tamale Senior High School','Alhaji Ibrahim','+233240000015','Active'),(16,'2022-0001',2,2022,2026,'Presbyterian Boys SHS','Mrs. Osei','+233240000016','Active'),(17,'2025-0005',4,2025,2029,'Aburi Girls SHS','Mr. Nkrumah','+233240000017','Suspended'),(18,'2022-0002',1,2022,2026,'St. Augustine\'s College','Mrs. Quartey','+233240000018','Graduated');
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
) ENGINE=InnoDB AUTO_INCREMENT=19 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `user_accounts`
--

LOCK TABLES `user_accounts` WRITE;
/*!40000 ALTER TABLE `user_accounts` DISABLE KEYS */;
INSERT INTO `user_accounts` VALUES (1,1,'admin','8765ce066c4dbb90354977a500b87d5f','d4c3415014f73b9a38b6083cc64d88b04b3a33d58d3a275a29d20f8806506b1d','Admin',1,'2026-12-05 09:12:00'),(2,7,'yboakye','b1c50037b480491bdf1cb839d74471c7','08af1f35594904d0225064c3672ddc61770e91d598f69248cccadd402517e860','Admin',1,'2026-12-04 14:30:00'),(3,8,'equaye','8237445d7e3c9d87a1fe0114bcd1a43c','c031d1ac2f99f81cd32b0af84c6ebf1e7ff7e9d3038f7bc95e4196c9608384fb','Admin',1,NULL),(4,2,'kmensah','8062f748d29addd928a8889fae9d28fc','dc5c1e141220949a9ba3130b0d630f77fcc2e4cac5fa6ef2f386ae86e032b0e5','Faculty',1,'2026-12-05 11:02:00'),(5,3,'easante','97582535c0ecda25e41efb42e2e0073a','5beb1f2a009b3203682a1dbec40e1eac6b733abbd72758e63c3867236bc2446d','Faculty',1,'2026-12-03 08:45:00'),(6,9,'kampofo','fbe912861314733ccadef7b12d31404d','a3cc26bd5db6ee15638c53b2cd95d8a6fef2fc498c3c8db2a1038eb470140b18','Faculty',1,NULL),(7,10,'afrimpong','1181b06775f08dbe3508f3da8ab8e128','ad7ddeb3b65a294a514404645d506cd53e8d0e620b8d18c383d98d7f29e47b0f','Faculty',1,NULL),(8,11,'sagbeko','edb7830f64d8c8d46b650734136d9e89','31ebab847f7e7285b3891609cfc93db5e33f6784c0a03e80788b9b68c2c75d6a','Faculty',1,NULL),(9,12,'dtetteh','750a879dd45a12055fae3a3d31fb5bbd','7ef98b420f0660f5875680cd7b7016244813edc420e380c332f0607b6b2f1582','Faculty',1,NULL),(10,4,'aowusu','57498b3f76c9dc6e46e2cf6e7958fc56','0be81eb7c12e98d61af46fcd2eca42b2f985e5d4aa192fc3505aa08be50fea23','Student',1,'2026-12-02 19:20:00'),(11,5,'kadjei','80e1513b792639c4f61bcd2e243b8dcd','52855360e6ca124cf439803e762c6f97eaea54865a9ab28dbd2c954f65cb9f7d','Student',1,NULL),(12,6,'ndarko','93238e71f3ada3a5f04d8c8476fcaeff','5f3ef23144bcba0a46cb7134cfe5662dfbf9cc5da0758e39d42047a9a6583174','Student',1,NULL),(13,13,'asarpong','3f77bd69bd18f2c39ac46709ae2dcb44','d73a4b50893b7f9aa5a34385f1a396e3f1e153f7476b61cf6ee2a7a26aa7bf4f','Student',1,NULL),(14,14,'kappiah','b30d977c06c0937b93873ad8387bab30','46eff1b580b444250c5dc34cf7db4cceb279d5eab2e179813a39fd4ea5d8f998','Student',1,NULL),(15,15,'fibrahim','e86456112738e6e5e5dba9699ad45df4','058f7bb421fe17882dd00bcbc74e2ea8f3bc8ee8925c5349ae7bf418849b10b0','Student',1,NULL),(16,16,'eosei','4735060e312b95b7679890a9ea7ed9b5','20a6bf28a049e1c0691aa071d6872bf5c8f800123ff51378353dd9112283e008','Student',1,NULL),(17,17,'gnkrumah','c2682b924ad8cf4828a33d4ffcc398f2','e0616814c227eb27c2d4c155e184044b8204897cb1de9fd28614187474c73631','Student',0,NULL),(18,18,'squartey','350debc1d403286225b2eaf0790cf748','a3bf32b15a0c3109a5e988d4d547b8f55da2c20819d2356ba83b89feb08973d8','Student',1,NULL);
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
/*!50001 VIEW `v_fee_balance` AS select `s`.`person_id` AS `student_id`,`s`.`student_number` AS `student_number`,`sem`.`semester_id` AS `semester_id`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,coalesce((select sum(`fi`.`amount`) from `fee_items` `fi` where ((`fi`.`semester_id` = `sem`.`semester_id`) and ((`fi`.`programme_id` is null) or (`fi`.`programme_id` = `s`.`programme_id`)))),0) AS `billed`,coalesce((select sum(`fp`.`amount`) from `fee_payments` `fp` where ((`fp`.`semester_id` = `sem`.`semester_id`) and (`fp`.`student_id` = `s`.`person_id`))),0) AS `paid` from (`students` `s` join `semesters` `sem`) where (cast(left(`sem`.`academic_year`,4) as unsigned) >= `s`.`admission_year`) */;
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
