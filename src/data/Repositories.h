#pragma once
// =============================================================================
// Repositories (Figure 6): one per aggregate, each implementing IRepository<T>
// over DatabaseManager. Besides CRUD they offer the finder methods the forms
// and domain classes need.
// =============================================================================
#include "data/IRepository.h"
#include "models/AdminStaff.h"
#include "models/Academic.h"
#include "models/AuditEntry.h"
#include "models/Enrollment.h"
#include "models/Faculty.h"
#include "models/Fees.h"
#include "models/Grade.h"
#include "models/Student.h"
#include "models/UserAccount.h"

namespace UARMS
{
using System::String;
using System::Collections::Generic::List;

// ----------------------------------------------------------------------------- people
public ref class StudentRepository : public IRepository<Student^>
{
  public:
    virtual int create(Student^ item);
    virtual Student^ getById(int id);
    virtual List<Student^>^ getAll();
    virtual void update(Student^ item);
    virtual void remove(int id);

    /// Name, email or index number containing text.
    List<Student^>^ search(String^ text);
    List<Student^>^ getByProgramme(int programmeId);
    Student^ getByIndexNumber(String^ indexNumber);

  private:
    static String^ selectSql();
    static Student^ fromRow(System::Data::DataRow^ row);
    static List<Student^>^ list(System::Data::DataTable^ t);
};

public ref class FacultyRepository : public IRepository<Faculty^>
{
  public:
    virtual int create(Faculty^ item);
    virtual Faculty^ getById(int id);
    virtual List<Faculty^>^ getAll();
    virtual void update(Faculty^ item);
    virtual void remove(int id);

    List<Faculty^>^ getByDepartment(int departmentId);
    /// The department this lecturer heads (nullptr if none).
    Department^ getHeadedDepartment(int facultyId);
    /// Loads the person as HeadOfDepartment when they head a department, else as Faculty.
    Faculty^ getAsRole(int facultyId);

  private:
    static String^ selectSql();
    static void fill(Faculty^ f, System::Data::DataRow^ row);
    static List<Faculty^>^ list(System::Data::DataTable^ t);
    static void loadQualifications(Faculty^ f);
    static void saveQualifications(Faculty^ f);
};

public ref class AdminStaffRepository : public IRepository<AdminStaff^>
{
  public:
    virtual int create(AdminStaff^ item);
    virtual AdminStaff^ getById(int id);
    virtual List<AdminStaff^>^ getAll();
    virtual void update(AdminStaff^ item);
    virtual void remove(int id);

  private:
    static AdminStaff^ fromRow(System::Data::DataRow^ row);
};

public ref class UserAccountRepository : public IRepository<UserAccount^>
{
  public:
    virtual int create(UserAccount^ item);
    virtual UserAccount^ getById(int id);
    virtual List<UserAccount^>^ getAll();
    virtual void update(UserAccount^ item);
    virtual void remove(int id);

    UserAccount^ getByUsername(String^ username);
    /// The login of a student / lecturer / admin (nullptr if they have none).
    UserAccount^ getForPerson(Role role, int personId);
    /// Display name of the person behind a login ("" if unknown).
    String^ getOwnerName(int userId);

  private:
    static String^ selectSql();
    static UserAccount^ fromRow(System::Data::DataRow^ row);
};

// ----------------------------------------------------------------------------- catalogue
public ref class DepartmentRepository : public IRepository<Department^>
{
  public:
    virtual int create(Department^ item);
    virtual Department^ getById(int id);
    virtual List<Department^>^ getAll();
    virtual void update(Department^ item);
    virtual void remove(int id);

  private:
    static Department^ fromRow(System::Data::DataRow^ row);
};

public ref class ProgrammeRepository : public IRepository<Programme^>
{
  public:
    virtual int create(Programme^ item);
    virtual Programme^ getById(int id);
    virtual List<Programme^>^ getAll();
    virtual void update(Programme^ item);
    virtual void remove(int id);

    List<Programme^>^ getByDepartment(int departmentId);
    /// Curriculum rows: course_id, code, title, credits, level, type (Required / Elective).
    System::Data::DataTable^ getCurriculum(int programmeId);
    void addToCurriculum(int programmeId, int courseId, bool required);
    void removeFromCurriculum(int programmeId, int courseId);

  private:
    static Programme^ fromRow(System::Data::DataRow^ row);
};

public ref class CourseRepository : public IRepository<Course^>
{
  public:
    virtual int create(Course^ item);
    virtual Course^ getById(int id);
    virtual List<Course^>^ getAll();
    virtual void update(Course^ item);
    virtual void remove(int id);

    List<Course^>^ getByDepartment(int departmentId);
    List<Course^>^ getByProgramme(int programmeId);
    /// Replaces the course's prerequisite list.
    void setPrerequisites(int courseId, List<int>^ prerequisiteIds);
    /// True if the course has ever been offered (then it can only be retired).
    bool hasOfferings(int courseId);

  private:
    static String^ selectSql();
    static Course^ fromRow(System::Data::DataRow^ row);
    static List<Course^>^ list(System::Data::DataTable^ t);
    static void loadPrerequisites(Course^ c);
};

public ref class SemesterRepository : public IRepository<Semester^>
{
  public:
    virtual int create(Semester^ item);
    virtual Semester^ getById(int id);
    virtual List<Semester^>^ getAll();
    virtual void update(Semester^ item);
    virtual void remove(int id);

    /// Semesters that have not ended yet (for new requests and offerings).
    List<Semester^>^ getCurrentAndFuture();
    /// The semester whose registration is open (nullptr if none).
    Semester^ getOpenForRegistration();

  private:
    static Semester^ fromRow(System::Data::DataRow^ row);
    static List<Semester^>^ list(System::Data::DataTable^ t);
};

public ref class CourseOfferingRepository : public IRepository<CourseOffering^>
{
  public:
    virtual int create(CourseOffering^ item);
    virtual CourseOffering^ getById(int id);
    virtual List<CourseOffering^>^ getAll();
    virtual void update(CourseOffering^ item);
    virtual void remove(int id);

    List<CourseOffering^>^ getBySemester(int semesterId);
    /// Offerings taught by a lecturer; semesterId 0 = all semesters.
    List<CourseOffering^>^ getByLecturer(int facultyId, int semesterId);
    /// Offerings in semesters that have not ended.
    List<CourseOffering^>^ getUpcoming();

  private:
    static String^ selectSql();
    static CourseOffering^ fromRow(System::Data::DataRow^ row);
    static List<CourseOffering^>^ list(System::Data::DataTable^ t);
};

// ----------------------------------------------------------------------------- enrollments and grades
public ref class EnrollmentRepository : public IRepository<Enrollment^>
{
  public:
    virtual int create(Enrollment^ item);
    virtual Enrollment^ getById(int id);
    virtual List<Enrollment^>^ getAll();
    virtual void update(Enrollment^ item);
    virtual void remove(int id);

    /// semesterId 0 = all semesters.
    List<Enrollment^>^ getByStudent(int studentId, int semesterId);
    /// Registered students of an offering, with their grades.
    List<Enrollment^>^ getClassList(int offeringId);
    /// Pending requests for courses owned by a department.
    List<Enrollment^>^ getPendingForDepartment(int departmentId);
    List<Enrollment^>^ getRequestedBy(int userId);
    /// status "" = every status.
    List<Enrollment^>^ getByStatus(String^ status);

    /// Has the student passed the course (grade point above zero)?
    bool hasPassed(int studentId, int courseId);
    /// Passed, or registered for it right now (counts for prerequisites).
    bool hasPassedOrTaking(int studentId, int courseId);
    /// A Pending / Approved / Registered enrollment for the course in that semester (nullptr if none).
    Enrollment^ findOpen(int studentId, int courseId, int semesterId);

  private:
    static String^ selectSql();
    static Enrollment^ fromRow(System::Data::DataRow^ row);
    static List<Enrollment^>^ list(System::Data::DataTable^ t);
};

public ref class GradeRepository : public IRepository<Grade^>
{
  public:
    virtual int create(Grade^ item);
    virtual Grade^ getById(int id);
    virtual List<Grade^>^ getAll();
    virtual void update(Grade^ item);
    virtual void remove(int id);

    Grade^ getByEnrollment(int enrollmentId);

  private:
    static Grade^ fromRow(System::Data::DataRow^ row);
};

// ----------------------------------------------------------------------------- fees
public ref class FeeItemRepository : public IRepository<FeeItem^>
{
  public:
    virtual int create(FeeItem^ item);
    virtual FeeItem^ getById(int id);
    virtual List<FeeItem^>^ getAll();
    virtual void update(FeeItem^ item);
    virtual void remove(int id);

    List<FeeItem^>^ getBySemester(int semesterId);

  private:
    static String^ selectSql();
    static FeeItem^ fromRow(System::Data::DataRow^ row);
    static List<FeeItem^>^ list(System::Data::DataTable^ t);
};

public ref class FeePaymentRepository : public IRepository<FeePayment^>
{
  public:
    virtual int create(FeePayment^ item);
    virtual FeePayment^ getById(int id);
    virtual List<FeePayment^>^ getAll();
    virtual void update(FeePayment^ item);
    virtual void remove(int id);

    List<FeePayment^>^ getByStudent(int studentId);
    /// Per-semester billed / paid / balance rows for one student (v_fee_balance).
    System::Data::DataTable^ getBalances(int studentId);

  private:
    static String^ selectSql();
    static FeePayment^ fromRow(System::Data::DataRow^ row);
    static List<FeePayment^>^ list(System::Data::DataTable^ t);
};

// ----------------------------------------------------------------------------- audit
/// Append-only access to audit_log (not a full IRepository: entries are never edited).
public ref class AuditRepository
{
  public:
    /// Logs an action by the logged-in user.
    void log(String^ action, String^ table, int recordId, String^ oldValue, String^ newValue);
    /// Logs an action by a specific user id (0 = unknown, e.g. a failed login).
    void logAs(int userId, String^ action, String^ table, int recordId, String^ oldValue, String^ newValue);
    List<AuditEntry^>^ getRecent(int limit);
};
} // namespace UARMS
