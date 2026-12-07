-- =============================================================================
-- UARMS full backup (mysqldump of schema.sql + seed.sql).
-- Restore:  mysql -u root -p < database/uarms_backup.sql
-- (drops and recreates the `uarms` database)
-- =============================================================================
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

/*!40000 DROP DATABASE IF EXISTS `uarms`*/;

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `uarms` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci */ /*!80016 DEFAULT ENCRYPTION='N' */;

USE `uarms`;

--
-- Table structure for table `admin_staff`
--

DROP TABLE IF EXISTS `admin_staff`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `admin_staff` (
  `admin_id` int unsigned NOT NULL AUTO_INCREMENT,
  `staff_id` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `title` varchar(10) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `first_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `middle_name` varchar(50) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `last_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `gender` enum('Male','Female') COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `date_of_birth` date DEFAULT NULL,
  `nationality` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `email` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `street` varchar(120) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `city` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `region` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `country` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `job_title` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `unit` enum('Registry','Finance','Admissions','IT') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Registry',
  `date_employed` date DEFAULT NULL,
  `highest_qualification` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  PRIMARY KEY (`admin_id`),
  UNIQUE KEY `staff_id` (`staff_id`),
  UNIQUE KEY `email` (`email`)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `admin_staff`
--

LOCK TABLES `admin_staff` WRITE;
/*!40000 ALTER TABLE `admin_staff` DISABLE KEYS */;
INSERT INTO `admin_staff` VALUES (1,'ADM-001','Mrs','Ama',NULL,'Boateng','Female','1982-03-14','Ghanaian','registry@uarms.local','+233200000001','Registry Block','Berekuso','Eastern','Ghana','Registrar','Registry','2018-08-01','MA Higher Education',1),(2,'ADM-002','Mr','Yaw',NULL,'Boakye','Male','1985-09-30','Ghanaian','finance@uarms.local','+233200000007','Finance Office','Berekuso','Eastern','Ghana','Finance Officer','Finance','2019-02-11','BSc Accounting',1),(3,'ADM-003','Ms','Efua',NULL,'Quaye','Female','1990-01-25','Ghanaian','admissions@uarms.local','+233200000008','Admissions Office','Berekuso','Eastern','Ghana','Admissions Officer','Admissions','2022-06-20','BA Communication',1);
/*!40000 ALTER TABLE `admin_staff` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `audit_log`
--

DROP TABLE IF EXISTS `audit_log`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `audit_log` (
  `audit_id` bigint unsigned NOT NULL AUTO_INCREMENT,
  `user_id` int unsigned DEFAULT NULL,
  `action` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `table_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `record_id` int unsigned DEFAULT NULL,
  `old_value` varchar(500) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `new_value` varchar(500) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `logged_at` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`audit_id`),
  KEY `idx_audit_time` (`logged_at`),
  KEY `idx_audit_user` (`user_id`)
) ENGINE=InnoDB AUTO_INCREMENT=12 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `audit_log`
--

LOCK TABLES `audit_log` WRITE;
/*!40000 ALTER TABLE `audit_log` DISABLE KEYS */;
INSERT INTO `audit_log` VALUES (1,1,'CREATE','students',6,NULL,'Fatima Ibrahim (2026-0001)','2026-08-05 09:00:00'),(2,1,'UPDATE','semesters',5,'closed','registration open','2026-08-01 08:00:00'),(3,1,'UPDATE','semesters',5,'open','registration closed','2026-09-07 17:00:00'),(4,1,'UPDATE','students',8,'Active','Suspended','2026-10-02 10:30:00'),(5,1,'UPDATE','semesters',6,'closed','registration open','2026-11-15 08:00:00'),(6,5,'REQUEST','enrollments',7,NULL,'Pending: 2025-0001 CS415','2026-11-20 10:00:00'),(7,4,'APPROVE','enrollments',7,'Pending','Approved','2026-11-22 09:00:00'),(8,8,'REJECT','enrollments',57,'Pending','Rejected: Complete WRIT111 first','2026-11-24 11:00:00'),(9,10,'REGISTER','enrollments',7,'Approved','Registered','2026-12-01 08:00:00'),(10,2,'CREATE','fee_payments',31,NULL,'MOMO-6001 GHS 10000.00','2026-12-01 09:00:00'),(11,4,'CREATE','grades',3,NULL,'88.00 (A)','2026-05-20 16:00:00');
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
  `lecturer_id` int unsigned DEFAULT NULL,
  `section` varchar(5) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'A',
  `capacity` smallint unsigned NOT NULL DEFAULT '60',
  PRIMARY KEY (`offering_id`),
  UNIQUE KEY `uq_offering` (`course_id`,`semester_id`,`section`),
  KEY `idx_offering_lecturer` (`lecturer_id`),
  KEY `idx_offering_semester` (`semester_id`),
  CONSTRAINT `fk_offering_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_offering_lecturer` FOREIGN KEY (`lecturer_id`) REFERENCES `faculty` (`faculty_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_offering_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_offering_capacity` CHECK ((`capacity` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=33 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_offerings`
--

LOCK TABLES `course_offerings` WRITE;
/*!40000 ALTER TABLE `course_offerings` DISABLE KEYS */;
INSERT INTO `course_offerings` VALUES (1,1,1,1,'A',60),(2,5,1,6,'A',80),(3,14,1,5,'A',60),(4,6,1,4,'A',60),(5,2,2,1,'A',60),(6,9,2,3,'A',60),(7,13,2,5,'A',70),(8,10,2,4,'A',60),(9,1,3,2,'A',60),(10,5,3,6,'A',80),(11,7,3,1,'A',50),(12,6,3,4,'A',60),(13,8,3,3,'A',40),(14,2,4,1,'A',60),(15,4,4,2,'A',50),(16,12,4,5,'A',90),(17,11,4,4,'A',60),(18,9,4,6,'A',60),(19,3,5,1,'A',60),(20,6,5,4,'A',60),(21,7,5,2,'A',50),(22,8,5,3,'A',40),(23,14,5,5,'A',60),(24,1,5,2,'A',60),(25,4,6,2,'A',50),(26,15,6,1,'A',40),(27,9,6,6,'A',60),(28,10,6,4,'A',60),(29,13,6,5,'A',70),(30,2,6,1,'A',40),(31,2,6,2,'B',30),(32,5,6,NULL,'A',80);
/*!40000 ALTER TABLE `course_offerings` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_prerequisites`
--

DROP TABLE IF EXISTS `course_prerequisites`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `course_prerequisites` (
  `course_id` int unsigned NOT NULL,
  `prerequisite_id` int unsigned NOT NULL,
  PRIMARY KEY (`course_id`,`prerequisite_id`),
  KEY `fk_prereq_required` (`prerequisite_id`),
  CONSTRAINT `fk_prereq_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`),
  CONSTRAINT `fk_prereq_required` FOREIGN KEY (`prerequisite_id`) REFERENCES `courses` (`course_id`),
  CONSTRAINT `chk_prereq_not_self` CHECK ((`course_id` <> `prerequisite_id`))
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_prerequisites`
--

LOCK TABLES `course_prerequisites` WRITE;
/*!40000 ALTER TABLE `course_prerequisites` DISABLE KEYS */;
INSERT INTO `course_prerequisites` VALUES (2,1),(4,1),(7,1),(9,5),(11,6);
/*!40000 ALTER TABLE `course_prerequisites` ENABLE KEYS */;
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
  `level` smallint unsigned NOT NULL DEFAULT '100',
  `description` text COLLATE utf8mb4_unicode_ci,
  `department_id` int unsigned NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  PRIMARY KEY (`course_id`),
  UNIQUE KEY `code` (`code`),
  KEY `idx_course_department` (`department_id`),
  CONSTRAINT `fk_course_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_course_credits` CHECK ((`credits` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=17 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `courses`
--

LOCK TABLES `courses` WRITE;
/*!40000 ALTER TABLE `courses` DISABLE KEYS */;
INSERT INTO `courses` VALUES (1,'CS112','Computer Programming for CS',1.0,100,'Problem solving and programming in Python.',1,1),(2,'CS213','Object-Oriented Programming',1.0,200,'Classes, inheritance and polymorphism in Java.',1,1),(3,'CS313','Intermediate Computer Programming',1.0,300,'C++, memory management, templates and databases.',1,1),(4,'CS341','Database Systems',1.0,300,'Relational design, SQL and transactions.',1,1),(5,'MATH141','Calculus I',1.0,100,'Limits, derivatives and integrals.',2,1),(6,'BA101','Foundations of Business',1.0,100,'How organisations create value.',3,1),(7,'CS221','Data Structures and Algorithms',1.0,200,'Lists, trees, graphs, sorting and complexity.',1,1),(8,'ENG211','Digital Logic Design',1.0,200,'Boolean algebra, gates and sequential circuits.',2,1),(9,'MATH221','Linear Algebra',1.0,200,'Vectors, matrices and linear transformations.',2,1),(10,'BA202','Principles of Accounting',1.0,200,'Financial statements and bookkeeping.',3,1),(11,'BA305','Marketing Management',1.0,300,'Markets, customers and the marketing mix.',3,1),(12,'SOC101','Leadership Seminar I',0.5,100,'Ethics, citizenship and leadership.',4,1),(13,'ECON101','Principles of Microeconomics',1.0,100,'Supply, demand and market structures.',4,1),(14,'WRIT111','Written and Oral Communication',1.0,100,'Academic writing and public speaking.',4,1),(15,'CS415','Software Engineering',1.0,400,'Team projects, requirements, testing and design.',1,1),(16,'CS199','Introduction to Visual Basic',1.0,100,'Retired course kept for old transcripts.',1,0);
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
  PRIMARY KEY (`department_id`),
  UNIQUE KEY `code` (`code`),
  UNIQUE KEY `name` (`name`),
  KEY `fk_department_head` (`head_faculty_id`),
  CONSTRAINT `fk_department_head` FOREIGN KEY (`head_faculty_id`) REFERENCES `faculty` (`faculty_id`) ON DELETE SET NULL
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `departments`
--

LOCK TABLES `departments` WRITE;
/*!40000 ALTER TABLE `departments` DISABLE KEYS */;
INSERT INTO `departments` VALUES (1,'CS','Computer Science and Information Systems',1),(2,'ENG','Engineering',3),(3,'BA','Business Administration',4),(4,'HSS','Humanities and Social Sciences',5);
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
  `status` enum('Pending','Approved','Rejected','Withdrawn','Registered','Dropped') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Pending',
  `requested_by` int unsigned DEFAULT NULL,
  `decided_by` int unsigned DEFAULT NULL,
  `requested_at` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `decided_at` datetime DEFAULT NULL,
  `rejection_reason` varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  PRIMARY KEY (`enrollment_id`),
  KEY `fk_enrollment_requester` (`requested_by`),
  KEY `fk_enrollment_decider` (`decided_by`),
  KEY `idx_enrollment_student` (`student_id`,`status`),
  KEY `idx_enrollment_offering` (`offering_id`,`status`),
  CONSTRAINT `fk_enrollment_decider` FOREIGN KEY (`decided_by`) REFERENCES `user_accounts` (`user_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_enrollment_offering` FOREIGN KEY (`offering_id`) REFERENCES `course_offerings` (`offering_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_enrollment_requester` FOREIGN KEY (`requested_by`) REFERENCES `user_accounts` (`user_id`) ON DELETE SET NULL,
  CONSTRAINT `fk_enrollment_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`student_id`) ON DELETE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=63 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `enrollments`
--

LOCK TABLES `enrollments` WRITE;
/*!40000 ALTER TABLE `enrollments` DISABLE KEYS */;
INSERT INTO `enrollments` VALUES (1,1,9,'Registered',1,1,'2025-08-20 10:00:00','2025-08-20 10:00:00',NULL),(2,1,10,'Registered',1,1,'2025-08-20 10:01:00','2025-08-20 10:01:00',NULL),(3,1,14,'Registered',1,1,'2026-01-14 09:00:00','2026-01-14 09:00:00',NULL),(4,1,15,'Registered',1,1,'2026-01-14 09:01:00','2026-01-14 09:01:00',NULL),(5,1,19,'Registered',5,4,'2026-07-20 10:00:00','2026-07-22 09:00:00',NULL),(6,1,21,'Registered',5,4,'2026-07-20 10:05:00','2026-07-22 09:01:00',NULL),(7,1,26,'Registered',5,4,'2026-11-20 10:00:00','2026-11-22 09:00:00',NULL),(8,2,9,'Registered',1,1,'2025-08-21 10:00:00','2025-08-21 10:00:00',NULL),(9,2,10,'Registered',1,1,'2025-08-21 10:01:00','2025-08-21 10:01:00',NULL),(10,2,14,'Registered',1,1,'2026-01-15 09:00:00','2026-01-15 09:00:00',NULL),(11,2,15,'Registered',1,1,'2026-01-15 09:01:00','2026-01-15 09:01:00',NULL),(12,2,19,'Registered',5,4,'2026-07-20 10:10:00','2026-07-22 09:02:00',NULL),(13,2,23,'Registered',4,8,'2026-07-21 11:00:00','2026-07-23 14:00:00',NULL),(14,3,9,'Registered',1,1,'2025-08-21 11:00:00','2025-08-21 11:00:00',NULL),(15,3,12,'Registered',1,1,'2025-08-21 11:01:00','2025-08-21 11:01:00',NULL),(16,3,16,'Registered',1,1,'2026-01-15 11:00:00','2026-01-15 11:00:00',NULL),(17,3,23,'Registered',5,8,'2026-07-21 11:05:00','2026-07-23 14:01:00',NULL),(18,3,21,'Dropped',5,4,'2026-07-21 11:06:00','2026-07-22 09:05:00',NULL),(19,4,10,'Registered',1,1,'2025-08-22 10:00:00','2025-08-22 10:00:00',NULL),(20,4,13,'Registered',1,1,'2025-08-22 10:01:00','2025-08-22 10:01:00',NULL),(21,4,9,'Registered',1,1,'2025-08-22 10:02:00','2025-08-22 10:02:00',NULL),(22,4,18,'Registered',1,1,'2026-01-16 10:00:00','2026-01-16 10:00:00',NULL),(23,4,21,'Registered',6,4,'2026-07-21 12:00:00','2026-07-22 09:06:00',NULL),(24,5,4,'Registered',1,1,'2024-08-20 09:00:00','2024-08-20 09:00:00',NULL),(25,5,3,'Registered',1,1,'2024-08-20 09:01:00','2024-08-20 09:01:00',NULL),(26,5,8,'Registered',1,1,'2025-01-15 09:00:00','2025-01-15 09:00:00',NULL),(27,5,7,'Registered',1,1,'2025-01-15 09:01:00','2025-01-15 09:01:00',NULL),(28,5,17,'Registered',1,1,'2026-01-16 09:00:00','2026-01-16 09:00:00',NULL),(29,6,24,'Registered',4,4,'2026-08-10 09:00:00','2026-08-10 15:00:00',NULL),(30,6,23,'Registered',4,8,'2026-08-10 09:01:00','2026-08-11 10:00:00',NULL),(31,7,1,'Registered',1,1,'2024-08-19 09:00:00','2024-08-19 09:00:00',NULL),(32,7,2,'Registered',1,1,'2024-08-19 09:01:00','2024-08-19 09:01:00',NULL),(33,7,3,'Registered',1,1,'2024-08-19 09:02:00','2024-08-19 09:02:00',NULL),(34,7,4,'Registered',1,1,'2024-08-19 09:03:00','2024-08-19 09:03:00',NULL),(35,7,5,'Registered',1,1,'2025-01-14 09:00:00','2025-01-14 09:00:00',NULL),(36,7,7,'Registered',1,1,'2025-01-14 09:01:00','2025-01-14 09:01:00',NULL),(37,7,8,'Registered',1,1,'2025-01-14 09:02:00','2025-01-14 09:02:00',NULL),(38,7,11,'Registered',1,1,'2025-08-19 09:00:00','2025-08-19 09:00:00',NULL),(39,7,15,'Registered',1,1,'2026-01-13 09:00:00','2026-01-13 09:00:00',NULL),(40,8,20,'Registered',7,7,'2026-08-12 08:30:00','2026-08-12 08:35:00',NULL),(41,9,1,'Registered',1,1,'2024-08-19 10:00:00','2024-08-19 10:00:00',NULL),(42,9,2,'Registered',1,1,'2024-08-19 10:01:00','2024-08-19 10:01:00',NULL),(43,9,5,'Registered',1,1,'2025-01-14 10:00:00','2025-01-14 10:00:00',NULL),(44,9,6,'Registered',1,1,'2025-01-14 10:01:00','2025-01-14 10:01:00',NULL),(45,9,11,'Registered',1,1,'2025-08-19 10:00:00','2025-08-19 10:00:00',NULL),(46,9,13,'Registered',1,1,'2025-08-19 10:01:00','2025-08-19 10:01:00',NULL),(47,9,15,'Registered',1,1,'2026-01-13 10:00:00','2026-01-13 10:00:00',NULL),(48,9,16,'Registered',1,1,'2026-01-13 10:01:00','2026-01-13 10:01:00',NULL),(49,9,3,'Registered',1,1,'2024-08-19 10:02:00','2024-08-19 10:02:00',NULL),(50,1,27,'Approved',4,6,'2026-11-20 10:02:00','2026-11-24 13:00:00',NULL),(51,1,29,'Pending',4,NULL,'2026-11-25 16:00:00',NULL,NULL),(52,2,26,'Approved',5,4,'2026-11-20 10:05:00','2026-11-22 09:02:00',NULL),(53,2,27,'Pending',4,NULL,'2026-11-26 09:30:00',NULL,NULL),(54,2,28,'Withdrawn',5,NULL,'2026-11-21 13:00:00','2026-11-21 15:30:00',NULL),(55,3,28,'Approved',5,7,'2026-11-21 14:00:00','2026-11-23 10:00:00',NULL),(56,3,30,'Approved',5,4,'2026-11-21 14:01:00','2026-11-22 09:10:00',NULL),(57,3,29,'Rejected',5,8,'2026-11-21 14:02:00','2026-11-24 11:00:00','Complete WRIT111 first'),(58,4,31,'Approved',6,4,'2026-11-22 08:00:00','2026-11-22 15:00:00',NULL),(59,4,25,'Pending',6,NULL,'2026-11-27 12:00:00',NULL,NULL),(60,6,30,'Approved',4,4,'2026-11-23 09:00:00','2026-11-23 09:30:00',NULL),(61,6,29,'Pending',5,NULL,'2026-11-28 10:00:00',NULL,NULL),(62,6,28,'Pending',4,NULL,'2026-11-28 10:05:00',NULL,NULL);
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_enrollments_before_insert` BEFORE INSERT ON `enrollments` FOR EACH ROW BEGIN
    IF NEW.status = 'Registered' AND
       (SELECT COUNT(*) FROM enrollments
         WHERE offering_id = NEW.offering_id AND status = 'Registered')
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_enrollments_before_update` BEFORE UPDATE ON `enrollments` FOR EACH ROW BEGIN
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
  `faculty_id` int unsigned NOT NULL AUTO_INCREMENT,
  `staff_id` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `title` varchar(10) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `first_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `middle_name` varchar(50) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `last_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `gender` enum('Male','Female') COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `date_of_birth` date DEFAULT NULL,
  `nationality` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `email` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `street` varchar(120) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `city` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `region` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `country` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `academic_rank` enum('Lecturer','Senior Lecturer','Assistant Professor','Associate Professor','Professor') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Lecturer',
  `department_id` int unsigned NOT NULL,
  `highest_qualification` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `specialization` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `employment_type` enum('Full-time','Part-time','Visiting','Adjunct') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Full-time',
  `date_employed` date DEFAULT NULL,
  `office` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  PRIMARY KEY (`faculty_id`),
  UNIQUE KEY `staff_id` (`staff_id`),
  UNIQUE KEY `email` (`email`),
  KEY `idx_faculty_department` (`department_id`),
  KEY `idx_faculty_name` (`last_name`,`first_name`),
  CONSTRAINT `fk_faculty_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `faculty`
--

LOCK TABLES `faculty` WRITE;
/*!40000 ALTER TABLE `faculty` DISABLE KEYS */;
INSERT INTO `faculty` VALUES (1,'FAC-001','Dr','Kwame','Asare','Mensah','Male','1978-07-02','Ghanaian','kmensah@uarms.local','+233200000002','Faculty Housing 4','Berekuso','Eastern','Ghana','Senior Lecturer',1,'PhD Computer Science','Software Engineering','Full-time','2015-01-10','Engineering Block 201',1),(2,'FAC-002','Ms','Esi',NULL,'Asante','Female','1989-11-20','Ghanaian','easante@uarms.local','+233200000003','12 Oak Street','Accra','Greater Accra','Ghana','Lecturer',1,'MSc Data Science','Databases','Full-time','2020-09-01','Engineering Block 105',1),(3,'FAC-003','Prof','Kojo',NULL,'Ampofo','Male','1975-04-11','Ghanaian','kampofo@uarms.local','+233200000009','Faculty Housing 1','Berekuso','Eastern','Ghana','Associate Professor',2,'PhD Electrical Engineering','Digital Systems','Full-time','2012-08-15','Engineering Block 301',1),(4,'FAC-004','Prof','Akosua',NULL,'Frimpong','Female','1972-08-19','Ghanaian','afrimpong@uarms.local','+233200000010','7 Ring Road','Accra','Greater Accra','Ghana','Professor',3,'PhD Business Administration','Strategy and Marketing','Full-time','2010-01-05','Business Block 12',1),(5,'FAC-005','Dr','Selorm',NULL,'Agbeko','Male','1981-06-06','Togolese','sagbeko@uarms.local','+233200000011','Faculty Housing 9','Berekuso','Eastern','Ghana','Senior Lecturer',4,'PhD Economics','Development Economics','Full-time','2016-08-22','Humanities Block 4',1),(6,'FAC-006','Mr','Daniel','Nii','Tetteh','Male','1991-10-15','Ghanaian','dtetteh@uarms.local','+233200000012','3 Palm Avenue','Tema','Greater Accra','Ghana','Lecturer',2,'MPhil Mathematics','Applied Mathematics','Part-time','2021-01-11','Engineering Block 110',1);
/*!40000 ALTER TABLE `faculty` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `faculty_qualifications`
--

DROP TABLE IF EXISTS `faculty_qualifications`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `faculty_qualifications` (
  `qualification_id` int unsigned NOT NULL AUTO_INCREMENT,
  `faculty_id` int unsigned NOT NULL,
  `degree` varchar(100) COLLATE utf8mb4_unicode_ci NOT NULL,
  `institution` varchar(150) COLLATE utf8mb4_unicode_ci NOT NULL,
  `year_awarded` year DEFAULT NULL,
  PRIMARY KEY (`qualification_id`),
  KEY `idx_qualification_faculty` (`faculty_id`),
  CONSTRAINT `fk_qualification_faculty` FOREIGN KEY (`faculty_id`) REFERENCES `faculty` (`faculty_id`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=13 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `faculty_qualifications`
--

LOCK TABLES `faculty_qualifications` WRITE;
/*!40000 ALTER TABLE `faculty_qualifications` DISABLE KEYS */;
INSERT INTO `faculty_qualifications` VALUES (1,1,'PhD Computer Science','University of Ghana',2012),(2,1,'MSc Computer Science','KNUST',2006),(3,1,'BSc Computer Science','KNUST',2001),(4,2,'MSc Data Science','University of Edinburgh',2018),(5,2,'BSc Computer Science','Ashesi University',2011),(6,3,'PhD Electrical Engineering','Imperial College London',2008),(7,3,'BSc Electrical Engineering','KNUST',1998),(8,4,'PhD Business Administration','University of Cape Town',2005),(9,4,'MBA','University of Ghana Business School',1999),(10,5,'PhD Economics','University of Lome',2013),(11,6,'MPhil Mathematics','University of Cape Coast',2019),(12,6,'BSc Mathematics','University of Cape Coast',2014);
/*!40000 ALTER TABLE `faculty_qualifications` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `fee_items`
--

DROP TABLE IF EXISTS `fee_items`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `fee_items` (
  `fee_item_id` int unsigned NOT NULL AUTO_INCREMENT,
  `programme_id` int unsigned NOT NULL,
  `semester_id` int unsigned NOT NULL,
  `description` varchar(100) COLLATE utf8mb4_unicode_ci NOT NULL,
  `amount` decimal(10,2) NOT NULL,
  PRIMARY KEY (`fee_item_id`),
  KEY `fk_fee_programme` (`programme_id`),
  KEY `idx_fee_semester` (`semester_id`,`programme_id`),
  CONSTRAINT `fk_fee_programme` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_fee_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_fee_amount` CHECK ((`amount` >= 0))
) ENGINE=InnoDB AUTO_INCREMENT=81 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_items`
--

LOCK TABLES `fee_items` WRITE;
/*!40000 ALTER TABLE `fee_items` DISABLE KEYS */;
INSERT INTO `fee_items` VALUES (1,1,6,'Tuition',25000.00),(2,1,5,'Tuition',25000.00),(3,1,4,'Tuition',24000.00),(4,1,3,'Tuition',24000.00),(5,1,2,'Tuition',23000.00),(6,1,1,'Tuition',23000.00),(7,2,6,'Tuition',25000.00),(8,2,5,'Tuition',25000.00),(9,2,4,'Tuition',24000.00),(10,2,3,'Tuition',24000.00),(11,2,2,'Tuition',23000.00),(12,2,1,'Tuition',23000.00),(13,3,6,'Tuition',25000.00),(14,3,5,'Tuition',25000.00),(15,3,4,'Tuition',24000.00),(16,3,3,'Tuition',24000.00),(17,3,2,'Tuition',23000.00),(18,3,1,'Tuition',23000.00),(19,4,6,'Tuition',25000.00),(20,4,5,'Tuition',25000.00),(21,4,4,'Tuition',24000.00),(22,4,3,'Tuition',24000.00),(23,4,2,'Tuition',23000.00),(24,4,1,'Tuition',23000.00),(25,5,6,'Tuition',25000.00),(26,5,5,'Tuition',25000.00),(27,5,4,'Tuition',24000.00),(28,5,3,'Tuition',24000.00),(29,5,2,'Tuition',23000.00),(30,5,1,'Tuition',23000.00),(32,1,6,'Student services',1500.00),(33,1,5,'Student services',1500.00),(34,1,4,'Student services',1400.00),(35,1,3,'Student services',1400.00),(36,1,2,'Student services',1300.00),(37,1,1,'Student services',1300.00),(38,2,6,'Student services',1500.00),(39,2,5,'Student services',1500.00),(40,2,4,'Student services',1400.00),(41,2,3,'Student services',1400.00),(42,2,2,'Student services',1300.00),(43,2,1,'Student services',1300.00),(44,3,6,'Student services',1500.00),(45,3,5,'Student services',1500.00),(46,3,4,'Student services',1400.00),(47,3,3,'Student services',1400.00),(48,3,2,'Student services',1300.00),(49,3,1,'Student services',1300.00),(50,4,6,'Student services',1500.00),(51,4,5,'Student services',1500.00),(52,4,4,'Student services',1400.00),(53,4,3,'Student services',1400.00),(54,4,2,'Student services',1300.00),(55,4,1,'Student services',1300.00),(56,5,6,'Student services',1500.00),(57,5,5,'Student services',1500.00),(58,5,4,'Student services',1400.00),(59,5,3,'Student services',1400.00),(60,5,2,'Student services',1300.00),(61,5,1,'Student services',1300.00),(63,1,6,'Computing lab fee',800.00),(64,1,5,'Computing lab fee',800.00),(65,1,4,'Computing lab fee',750.00),(66,1,3,'Computing lab fee',750.00),(67,2,6,'Computing lab fee',800.00),(68,2,5,'Computing lab fee',800.00),(69,2,4,'Computing lab fee',750.00),(70,2,3,'Computing lab fee',750.00),(71,3,6,'Computing lab fee',800.00),(72,3,5,'Computing lab fee',800.00),(73,3,4,'Computing lab fee',750.00),(74,3,3,'Computing lab fee',750.00),(78,4,5,'Business case materials',600.00),(79,4,6,'Business case materials',600.00);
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
  `payment_date` date NOT NULL,
  `method` enum('Cash','Bank','MobileMoney','Card','Scholarship') COLLATE utf8mb4_unicode_ci NOT NULL,
  `receipt_no` varchar(30) COLLATE utf8mb4_unicode_ci NOT NULL,
  `recorded_by` int unsigned DEFAULT NULL,
  PRIMARY KEY (`payment_id`),
  UNIQUE KEY `receipt_no` (`receipt_no`),
  KEY `fk_payment_semester` (`semester_id`),
  KEY `fk_payment_user` (`recorded_by`),
  KEY `idx_payment_student` (`student_id`,`semester_id`),
  CONSTRAINT `fk_payment_semester` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_payment_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`student_id`) ON DELETE RESTRICT,
  CONSTRAINT `fk_payment_user` FOREIGN KEY (`recorded_by`) REFERENCES `user_accounts` (`user_id`) ON DELETE SET NULL,
  CONSTRAINT `chk_payment_amount` CHECK ((`amount` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=33 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_payments`
--

LOCK TABLES `fee_payments` WRITE;
/*!40000 ALTER TABLE `fee_payments` DISABLE KEYS */;
INSERT INTO `fee_payments` VALUES (1,7,1,24300.00,'2024-08-15','Bank','BNK-24001',2),(2,9,1,24300.00,'2024-08-16','Bank','BNK-24002',2),(3,5,1,24300.00,'2024-08-18','MobileMoney','MOMO-2401',2),(4,7,2,24300.00,'2025-01-10','Bank','BNK-25001',2),(5,9,2,12150.00,'2025-01-10','Scholarship','SCH-0007',2),(6,9,2,12150.00,'2025-01-12','Cash','RCPT-1102',2),(7,5,2,24300.00,'2025-01-13','MobileMoney','MOMO-2502',2),(8,1,3,26150.00,'2025-08-14','Bank','BNK-25101',2),(9,2,3,26150.00,'2025-08-15','Card','CARD-5521',2),(10,3,3,26150.00,'2025-08-15','Bank','BNK-25102',2),(11,4,3,26150.00,'2025-08-16','MobileMoney','MOMO-2531',2),(12,5,3,25400.00,'2025-08-16','MobileMoney','MOMO-2532',2),(13,7,3,26150.00,'2025-08-17','Bank','BNK-25103',2),(14,9,3,26150.00,'2025-08-17','Bank','BNK-25104',2),(15,8,3,25400.00,'2025-08-18','Bank','BNK-25105',2),(16,1,4,26150.00,'2026-01-12','Bank','BNK-26001',2),(17,2,4,26150.00,'2026-01-12','Card','CARD-6011',2),(18,3,4,26150.00,'2026-01-13','Bank','BNK-26002',2),(19,4,4,26150.00,'2026-01-13','MobileMoney','MOMO-2641',2),(20,5,4,25400.00,'2026-01-14','MobileMoney','MOMO-2642',2),(21,7,4,26150.00,'2026-01-14','Bank','BNK-26003',2),(22,9,4,26150.00,'2026-01-15','Bank','BNK-26004',2),(23,8,4,20000.00,'2026-01-15','Cash','RCPT-2207',2),(24,1,5,27300.00,'2026-08-12','Bank','BNK-88231',1),(25,2,5,15000.00,'2026-08-13','MobileMoney','MOMO-5521',1),(26,3,5,27300.00,'2026-08-13','Bank','BNK-88240',2),(27,4,5,20000.00,'2026-08-14','MobileMoney','MOMO-5530',2),(28,5,5,27100.00,'2026-08-14','Card','CARD-7120',2),(29,6,5,27300.00,'2026-08-15','Scholarship','SCH-0031',2),(30,7,5,27300.00,'2026-08-15','Bank','BNK-88251',2),(31,1,6,10000.00,'2026-12-01','MobileMoney','MOMO-6001',2),(32,6,6,5000.00,'2026-12-02','Cash','RCPT-3001',2);
/*!40000 ALTER TABLE `fee_payments` ENABLE KEYS */;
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
  `letter` varchar(2) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  `grade_point` decimal(3,2) NOT NULL DEFAULT '0.00',
  `entered_by` int unsigned DEFAULT NULL,
  `entered_at` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`grade_id`),
  UNIQUE KEY `enrollment_id` (`enrollment_id`),
  KEY `fk_grade_user` (`entered_by`),
  CONSTRAINT `fk_grade_enrollment` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_grade_user` FOREIGN KEY (`entered_by`) REFERENCES `user_accounts` (`user_id`) ON DELETE SET NULL,
  CONSTRAINT `chk_score` CHECK ((`score` between 0 and 100))
) ENGINE=InnoDB AUTO_INCREMENT=39 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grades`
--

LOCK TABLES `grades` WRITE;
/*!40000 ALTER TABLE `grades` DISABLE KEYS */;
INSERT INTO `grades` VALUES (1,1,92.00,'A+',4.00,5,'2026-12-07 21:49:05'),(2,2,85.00,'A',4.00,9,'2026-12-07 21:49:05'),(3,3,88.00,'A',4.00,4,'2026-12-07 21:49:05'),(4,4,79.00,'B+',3.50,5,'2026-12-07 21:49:05'),(5,8,71.00,'B',3.00,5,'2026-12-07 21:49:05'),(6,9,66.00,'C+',2.50,9,'2026-12-07 21:49:05'),(7,10,74.00,'B',3.00,4,'2026-12-07 21:49:05'),(8,11,62.00,'C',2.00,5,'2026-12-07 21:49:05'),(9,14,58.00,'D+',1.50,5,'2026-12-07 21:49:05'),(10,15,77.00,'B+',3.50,7,'2026-12-07 21:49:05'),(11,16,81.00,'A',4.00,8,'2026-12-07 21:49:05'),(12,19,90.00,'A+',4.00,9,'2026-12-07 21:49:05'),(13,20,83.00,'A',4.00,6,'2026-12-07 21:49:05'),(14,21,76.00,'B+',3.50,5,'2026-12-07 21:49:05'),(15,22,68.00,'C+',2.50,9,'2026-12-07 21:49:05'),(16,24,72.00,'B',3.00,7,'2026-12-07 21:49:05'),(17,25,65.00,'C+',2.50,8,'2026-12-07 21:49:05'),(18,26,70.00,'B',3.00,7,'2026-12-07 21:49:05'),(19,27,58.00,'D+',1.50,8,'2026-12-07 21:49:05'),(20,28,44.00,'F',0.00,7,'2026-12-07 21:49:05'),(21,31,88.00,'A',4.00,4,'2026-12-07 21:49:05'),(22,32,81.00,'A',4.00,9,'2026-12-07 21:49:05'),(23,33,79.00,'B+',3.50,8,'2026-12-07 21:49:05'),(24,34,86.00,'A',4.00,7,'2026-12-07 21:49:05'),(25,35,84.00,'A',4.00,4,'2026-12-07 21:49:05'),(26,36,77.00,'B+',3.50,8,'2026-12-07 21:49:05'),(27,37,91.00,'A+',4.00,7,'2026-12-07 21:49:05'),(28,38,80.00,'A',4.00,4,'2026-12-07 21:49:05'),(29,39,87.00,'A',4.00,5,'2026-12-07 21:49:05'),(30,41,75.00,'B+',3.50,4,'2026-12-07 21:49:05'),(31,42,70.00,'B',3.00,9,'2026-12-07 21:49:05'),(32,43,68.00,'C+',2.50,4,'2026-12-07 21:49:05'),(33,44,72.00,'B',3.00,6,'2026-12-07 21:49:05'),(34,45,66.00,'C+',2.50,4,'2026-12-07 21:49:05'),(35,46,64.00,'C',2.00,6,'2026-12-07 21:49:05'),(36,47,74.00,'B',3.00,5,'2026-12-07 21:49:05'),(37,48,80.00,'A',4.00,8,'2026-12-07 21:49:05'),(38,49,78.00,'B+',3.50,8,'2026-12-07 21:49:05');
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_grades_before_insert` BEFORE INSERT ON `grades` FOR EACH ROW BEGIN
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_grades_before_update` BEFORE UPDATE ON `grades` FOR EACH ROW BEGIN
    SELECT letter, grade_point INTO @g_letter, @g_point FROM grading_scale
     WHERE min_score <= NEW.score ORDER BY min_score DESC LIMIT 1;
    SET NEW.letter = @g_letter, NEW.grade_point = @g_point;
    IF NEW.score <> OLD.score THEN
        INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value)
        VALUES (@uarms_user_id, 'UPDATE', 'grades', NEW.enrollment_id,
                CONCAT(OLD.score, ' (', OLD.letter, ')'), CONCAT(NEW.score, ' (', NEW.letter, ')'));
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
/*!50003 CREATE*/ /*!50003 TRIGGER `trg_grades_before_delete` BEFORE DELETE ON `grades` FOR EACH ROW BEGIN
    INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value)
    VALUES (@uarms_user_id, 'DELETE', 'grades', OLD.enrollment_id,
            CONCAT(OLD.score, ' (', OLD.letter, ')'), NULL);
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Table structure for table `grading_scale`
--

DROP TABLE IF EXISTS `grading_scale`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `grading_scale` (
  `letter` varchar(2) COLLATE utf8mb4_unicode_ci NOT NULL,
  `min_score` decimal(5,2) NOT NULL,
  `max_score` decimal(5,2) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL,
  PRIMARY KEY (`letter`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grading_scale`
--

LOCK TABLES `grading_scale` WRITE;
/*!40000 ALTER TABLE `grading_scale` DISABLE KEYS */;
INSERT INTO `grading_scale` VALUES ('A',80.00,89.99,4.00),('A+',90.00,100.00,4.00),('B',70.00,74.99,3.00),('B+',75.00,79.99,3.50),('C',60.00,64.99,2.00),('C+',65.00,69.99,2.50),('D',50.00,54.99,1.00),('D+',55.00,59.99,1.50),('E',45.00,49.99,0.50),('F',0.00,44.99,0.00);
/*!40000 ALTER TABLE `grading_scale` ENABLE KEYS */;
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
  `is_required` tinyint(1) NOT NULL DEFAULT '1',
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
INSERT INTO `programme_courses` VALUES (1,1,1),(1,2,1),(1,3,1),(1,4,1),(1,5,1),(1,7,1),(1,9,1),(1,12,0),(1,14,1),(1,15,1),(2,1,1),(2,2,1),(2,4,1),(2,6,1),(2,7,0),(2,10,1),(2,12,0),(2,13,0),(2,14,1),(3,1,1),(3,2,1),(3,4,0),(3,5,1),(3,7,1),(3,8,1),(3,9,1),(4,6,1),(4,10,1),(4,11,1),(4,13,1),(4,14,1),(5,5,1),(5,6,0),(5,9,0),(5,13,1),(5,14,1);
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
  `code` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `name` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `degree_awarded` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'BSc',
  `duration_years` tinyint unsigned NOT NULL DEFAULT '4',
  `required_credits` decimal(5,1) NOT NULL DEFAULT '40.0',
  `department_id` int unsigned NOT NULL,
  PRIMARY KEY (`programme_id`),
  UNIQUE KEY `code` (`code`),
  KEY `fk_programme_department` (`department_id`),
  CONSTRAINT `fk_programme_department` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON DELETE RESTRICT,
  CONSTRAINT `chk_programme_credits` CHECK ((`required_credits` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=6 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programmes`
--

LOCK TABLES `programmes` WRITE;
/*!40000 ALTER TABLE `programmes` DISABLE KEYS */;
INSERT INTO `programmes` VALUES (1,'BSCS','Computer Science','BSc',4,8.0,1),(2,'BSMIS','Management Information Systems','BSc',4,8.0,1),(3,'BSCE','Computer Engineering','BSc',4,8.0,2),(4,'BSBA','Business Administration','BSc',4,8.0,3),(5,'BAECO','Economics','BA',4,8.0,4);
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
  `student_id` int unsigned NOT NULL AUTO_INCREMENT,
  `index_number` varchar(20) COLLATE utf8mb4_unicode_ci NOT NULL,
  `title` varchar(10) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `first_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `middle_name` varchar(50) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `last_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `gender` enum('Male','Female') COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `date_of_birth` date DEFAULT NULL,
  `nationality` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `email` varchar(120) COLLATE utf8mb4_unicode_ci NOT NULL,
  `phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `street` varchar(120) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `city` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `region` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `country` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `programme_id` int unsigned NOT NULL,
  `admission_year` year NOT NULL,
  `expected_graduation_year` year DEFAULT NULL,
  `current_level` smallint unsigned NOT NULL DEFAULT '100',
  `status` enum('Active','Suspended','Withdrawn','Graduated') COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'Active',
  `entry_qualification` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `previous_school` varchar(150) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `sponsorship` varchar(60) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_name` varchar(100) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_relationship` varchar(40) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_phone` varchar(25) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_email` varchar(120) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `guardian_occupation` varchar(80) COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  PRIMARY KEY (`student_id`),
  UNIQUE KEY `index_number` (`index_number`),
  UNIQUE KEY `email` (`email`),
  KEY `idx_student_programme` (`programme_id`),
  KEY `idx_student_status` (`status`),
  KEY `idx_student_name` (`last_name`,`first_name`),
  CONSTRAINT `fk_student_programme` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=10 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `students`
--

LOCK TABLES `students` WRITE;
/*!40000 ALTER TABLE `students` DISABLE KEYS */;
INSERT INTO `students` VALUES (1,'2025-0001','Ms','Abena','Serwaa','Owusu','Female','2006-05-09','Ghanaian','aowusu@uarms.local','+233200000004','Hostel A, Room 12','Berekuso','Eastern','Ghana',1,2025,2029,200,'Active','WASSCE','Wesley Girls High School','Parent','Kwabena Owusu','Father','+233240000004','k.owusu@mail.com','Civil Engineer'),(2,'2025-0002','Mr','Kofi',NULL,'Adjei','Male','2005-12-01','Ghanaian','kadjei@uarms.local','+233200000005','Hostel B, Room 3','Berekuso','Eastern','Ghana',1,2025,2029,200,'Active','WASSCE','Achimota School','Parent','Akua Adjei','Mother','+233240000005','a.adjei@mail.com','Nurse'),(3,'2025-0003','Mr','Nana','Kwaku','Darko','Male','2006-02-17','Nigerian','ndarko@uarms.local','+233200000006','Hostel C, Room 21','Berekuso','Eastern','Ghana',2,2025,2029,200,'Active','WAEC SSCE','Kings College Lagos','Self','Kweku Darko','Father','+234800000006',NULL,'Trader'),(4,'2025-0004','Ms','Adwoa',NULL,'Sarpong','Female','2006-07-23','Ghanaian','asarpong@uarms.local','+233200000013','Hostel A, Room 30','Berekuso','Eastern','Ghana',3,2025,2029,200,'Active','WASSCE','Mfantsipim School','Scholarship','Ama Sarpong','Mother','+233240000013','ama.s@mail.com','Teacher'),(5,'2024-0001','Mr','Kwesi',NULL,'Appiah','Male','2005-03-03','Ghanaian','kappiah@uarms.local','+233200000014','Hostel D, Room 8','Berekuso','Eastern','Ghana',4,2024,2028,300,'Active','WASSCE','Prempeh College','Parent','Yaw Appiah','Father','+233240000014',NULL,'Pharmacist'),(6,'2026-0001','Ms','Fatima',NULL,'Ibrahim','Female','2007-09-12','Ghanaian','fibrahim@uarms.local','+233200000015','Hostel B, Room 17','Berekuso','Eastern','Ghana',1,2026,2030,100,'Active','WASSCE','Tamale Senior High School','Scholarship','Alhaji Ibrahim','Father','+233240000015',NULL,'Business Owner'),(7,'2022-0001','Mr','Emmanuel',NULL,'Osei','Male','2003-11-28','Ghanaian','eosei@uarms.local','+233200000016','Off-campus','Kwabenya','Greater Accra','Ghana',2,2022,2026,400,'Active','WASSCE','Presbyterian Boys SHS','Parent','Grace Osei','Mother','+233240000016','g.osei@mail.com','Banker'),(8,'2025-0005','Ms','Grace','Afua','Nkrumah','Female','2006-04-14','Ghanaian','gnkrumah@uarms.local','+233200000017','Hostel C, Room 5','Berekuso','Eastern','Ghana',4,2025,2029,200,'Suspended','WASSCE','Aburi Girls SHS','Parent','Kofi Nkrumah','Father','+233240000017',NULL,'Farmer'),(9,'2022-0002','Mr','Samuel',NULL,'Quartey','Male','2002-12-09','Ghanaian','squartey@uarms.local','+233200000018','Off-campus','Madina','Greater Accra','Ghana',1,2022,2026,400,'Graduated','WASSCE','St. Augustine\'s College','Parent','Esther Quartey','Mother','+233240000018','e.quartey@mail.com','Lawyer');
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
  `username` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL,
  `password_hash` char(64) COLLATE utf8mb4_unicode_ci NOT NULL,
  `password_salt` char(32) COLLATE utf8mb4_unicode_ci NOT NULL,
  `role` enum('Student','Lecturer','Admin') COLLATE utf8mb4_unicode_ci NOT NULL,
  `student_id` int unsigned DEFAULT NULL,
  `faculty_id` int unsigned DEFAULT NULL,
  `admin_id` int unsigned DEFAULT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT '1',
  `failed_attempts` tinyint unsigned NOT NULL DEFAULT '0',
  `last_login` datetime DEFAULT NULL,
  PRIMARY KEY (`user_id`),
  UNIQUE KEY `username` (`username`),
  UNIQUE KEY `student_id` (`student_id`),
  UNIQUE KEY `faculty_id` (`faculty_id`),
  UNIQUE KEY `admin_id` (`admin_id`),
  CONSTRAINT `fk_account_admin` FOREIGN KEY (`admin_id`) REFERENCES `admin_staff` (`admin_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_account_faculty` FOREIGN KEY (`faculty_id`) REFERENCES `faculty` (`faculty_id`) ON DELETE CASCADE,
  CONSTRAINT `fk_account_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`student_id`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=19 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `user_accounts`
--

LOCK TABLES `user_accounts` WRITE;
/*!40000 ALTER TABLE `user_accounts` DISABLE KEYS */;
INSERT INTO `user_accounts` VALUES (1,'admin','d4c3415014f73b9a38b6083cc64d88b04b3a33d58d3a275a29d20f8806506b1d','8765ce066c4dbb90354977a500b87d5f','Admin',NULL,NULL,1,1,0,'2026-12-05 09:12:00'),(2,'yboakye','08af1f35594904d0225064c3672ddc61770e91d598f69248cccadd402517e860','b1c50037b480491bdf1cb839d74471c7','Admin',NULL,NULL,2,1,0,'2026-12-04 14:30:00'),(3,'equaye','c031d1ac2f99f81cd32b0af84c6ebf1e7ff7e9d3038f7bc95e4196c9608384fb','8237445d7e3c9d87a1fe0114bcd1a43c','Admin',NULL,NULL,3,1,0,NULL),(4,'kmensah','dc5c1e141220949a9ba3130b0d630f77fcc2e4cac5fa6ef2f386ae86e032b0e5','8062f748d29addd928a8889fae9d28fc','Lecturer',NULL,1,NULL,1,0,'2026-12-05 11:02:00'),(5,'easante','5beb1f2a009b3203682a1dbec40e1eac6b733abbd72758e63c3867236bc2446d','97582535c0ecda25e41efb42e2e0073a','Lecturer',NULL,2,NULL,1,0,'2026-12-03 08:45:00'),(6,'kampofo','a3cc26bd5db6ee15638c53b2cd95d8a6fef2fc498c3c8db2a1038eb470140b18','fbe912861314733ccadef7b12d31404d','Lecturer',NULL,3,NULL,1,0,NULL),(7,'afrimpong','ad7ddeb3b65a294a514404645d506cd53e8d0e620b8d18c383d98d7f29e47b0f','1181b06775f08dbe3508f3da8ab8e128','Lecturer',NULL,4,NULL,1,0,NULL),(8,'sagbeko','31ebab847f7e7285b3891609cfc93db5e33f6784c0a03e80788b9b68c2c75d6a','edb7830f64d8c8d46b650734136d9e89','Lecturer',NULL,5,NULL,1,0,NULL),(9,'dtetteh','7ef98b420f0660f5875680cd7b7016244813edc420e380c332f0607b6b2f1582','750a879dd45a12055fae3a3d31fb5bbd','Lecturer',NULL,6,NULL,1,0,NULL),(10,'aowusu','0be81eb7c12e98d61af46fcd2eca42b2f985e5d4aa192fc3505aa08be50fea23','57498b3f76c9dc6e46e2cf6e7958fc56','Student',1,NULL,NULL,1,0,'2026-12-02 19:20:00'),(11,'kadjei','52855360e6ca124cf439803e762c6f97eaea54865a9ab28dbd2c954f65cb9f7d','80e1513b792639c4f61bcd2e243b8dcd','Student',2,NULL,NULL,1,0,NULL),(12,'ndarko','5f3ef23144bcba0a46cb7134cfe5662dfbf9cc5da0758e39d42047a9a6583174','93238e71f3ada3a5f04d8c8476fcaeff','Student',3,NULL,NULL,1,0,NULL),(13,'asarpong','d73a4b50893b7f9aa5a34385f1a396e3f1e153f7476b61cf6ee2a7a26aa7bf4f','3f77bd69bd18f2c39ac46709ae2dcb44','Student',4,NULL,NULL,1,0,NULL),(14,'kappiah','46eff1b580b444250c5dc34cf7db4cceb279d5eab2e179813a39fd4ea5d8f998','b30d977c06c0937b93873ad8387bab30','Student',5,NULL,NULL,1,0,NULL),(15,'fibrahim','058f7bb421fe17882dd00bcbc74e2ea8f3bc8ee8925c5349ae7bf418849b10b0','e86456112738e6e5e5dba9699ad45df4','Student',6,NULL,NULL,1,0,NULL),(16,'eosei','20a6bf28a049e1c0691aa071d6872bf5c8f800123ff51378353dd9112283e008','4735060e312b95b7679890a9ea7ed9b5','Student',7,NULL,NULL,1,0,NULL),(17,'gnkrumah','e0616814c227eb27c2d4c155e184044b8204897cb1de9fd28614187474c73631','c2682b924ad8cf4828a33d4ffcc398f2','Student',8,NULL,NULL,0,0,NULL),(18,'squartey','a3bf32b15a0c3109a5e988d4d547b8f55da2c20819d2356ba83b89feb08973d8','350debc1d403286225b2eaf0790cf748','Student',9,NULL,NULL,1,0,NULL);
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
 1 AS `index_number`,
 1 AS `student_name`,
 1 AS `programme_id`,
 1 AS `status`,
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
 1 AS `index_number`,
 1 AS `student_name`,
 1 AS `expected_graduation_year`,
 1 AS `programme_id`,
 1 AS `programme_code`,
 1 AS `programme`,
 1 AS `credits_attempted`,
 1 AS `credits_earned`,
 1 AS `cgpa`,
 1 AS `degree_class`,
 1 AS `rank_order`*/;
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
 1 AS `index_number`,
 1 AS `student_name`,
 1 AS `credits_attempted`,
 1 AS `credits_earned`,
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
 1 AS `index_number`,
 1 AS `student_name`,
 1 AS `semester_id`,
 1 AS `academic_year`,
 1 AS `term`,
 1 AS `course_id`,
 1 AS `course_code`,
 1 AS `course_title`,
 1 AS `credits`,
 1 AS `score`,
 1 AS `letter`,
 1 AS `grade_point`,
 1 AS `quality_points`*/;
SET character_set_client = @saved_cs_client;

--
-- Dumping events for database 'uarms'
--

--
-- Dumping routines for database 'uarms'
--
/*!50003 DROP PROCEDURE IF EXISTS `sp_graduating_list` */;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = utf8mb3 */ ;
/*!50003 SET character_set_results = utf8mb3 */ ;
/*!50003 SET collation_connection  = utf8mb3_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
CREATE PROCEDURE `sp_graduating_list`(IN p_year INT, IN p_programme_id INT)
BEGIN
    SELECT  student_id, index_number, student_name, expected_graduation_year,
            programme_id, programme_code, programme, credits_earned, cgpa, degree_class
    FROM    v_graduating_list
    WHERE   (p_year IS NULL OR p_year = 0 OR expected_graduation_year = p_year)
      AND   (p_programme_id IS NULL OR p_programme_id = 0 OR programme_id = p_programme_id)
    ORDER BY rank_order, cgpa DESC, student_name;
END ;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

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
/*!50001 VIEW `v_fee_balance` AS select `s`.`student_id` AS `student_id`,`s`.`index_number` AS `index_number`,concat(`s`.`first_name`,' ',`s`.`last_name`) AS `student_name`,`s`.`programme_id` AS `programme_id`,`s`.`status` AS `status`,`sem`.`semester_id` AS `semester_id`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,coalesce((select sum(`fi`.`amount`) from `fee_items` `fi` where ((`fi`.`semester_id` = `sem`.`semester_id`) and (`fi`.`programme_id` = `s`.`programme_id`))),0) AS `billed`,coalesce((select sum(`fp`.`amount`) from `fee_payments` `fp` where ((`fp`.`semester_id` = `sem`.`semester_id`) and (`fp`.`student_id` = `s`.`student_id`))),0) AS `paid` from (`students` `s` join `semesters` `sem`) where (cast(left(`sem`.`academic_year`,4) as unsigned) >= `s`.`admission_year`) */;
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
/*!50001 VIEW `v_graduating_list` AS select `cg`.`student_id` AS `student_id`,`cg`.`index_number` AS `index_number`,`cg`.`student_name` AS `student_name`,`s`.`expected_graduation_year` AS `expected_graduation_year`,`pr`.`programme_id` AS `programme_id`,`pr`.`code` AS `programme_code`,`pr`.`name` AS `programme`,`cg`.`credits_attempted` AS `credits_attempted`,`cg`.`credits_earned` AS `credits_earned`,`cg`.`cgpa` AS `cgpa`,`dc`.`class_name` AS `degree_class`,`dc`.`rank_order` AS `rank_order` from (((`v_student_cgpa` `cg` join `students` `s` on((`s`.`student_id` = `cg`.`student_id`))) join `programmes` `pr` on((`pr`.`programme_id` = `s`.`programme_id`))) join `degree_classes` `dc` on((`cg`.`cgpa` between `dc`.`min_cgpa` and `dc`.`max_cgpa`))) where ((`cg`.`credits_earned` >= `pr`.`required_credits`) and (`s`.`status` in ('Active','Graduated'))) */;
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
/*!50001 VIEW `v_student_cgpa` AS select `v_transcript`.`student_id` AS `student_id`,`v_transcript`.`index_number` AS `index_number`,`v_transcript`.`student_name` AS `student_name`,sum(`v_transcript`.`credits`) AS `credits_attempted`,sum(if((`v_transcript`.`grade_point` > 0),`v_transcript`.`credits`,0)) AS `credits_earned`,round((sum(`v_transcript`.`quality_points`) / sum(`v_transcript`.`credits`)),2) AS `cgpa` from `v_transcript` group by `v_transcript`.`student_id`,`v_transcript`.`index_number`,`v_transcript`.`student_name` */;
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
/*!50001 VIEW `v_transcript` AS select `s`.`student_id` AS `student_id`,`s`.`index_number` AS `index_number`,concat(`s`.`first_name`,' ',`s`.`last_name`) AS `student_name`,`sem`.`semester_id` AS `semester_id`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,`c`.`course_id` AS `course_id`,`c`.`code` AS `course_code`,`c`.`title` AS `course_title`,`c`.`credits` AS `credits`,`g`.`score` AS `score`,`g`.`letter` AS `letter`,`g`.`grade_point` AS `grade_point`,(`c`.`credits` * `g`.`grade_point`) AS `quality_points` from (((((`grades` `g` join `enrollments` `e` on((`e`.`enrollment_id` = `g`.`enrollment_id`))) join `students` `s` on((`s`.`student_id` = `e`.`student_id`))) join `course_offerings` `o` on((`o`.`offering_id` = `e`.`offering_id`))) join `courses` `c` on((`c`.`course_id` = `o`.`course_id`))) join `semesters` `sem` on((`sem`.`semester_id` = `o`.`semester_id`))) where (`e`.`status` = 'Registered') */;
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
