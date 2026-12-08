#pragma once
// =============================================================================
// The windows of UARMS (Figure 6, presentation layer):
//   LoginForm  - UC01 Log in
//   MainForm   - the role-based shell: a menu on the left, the chosen page on the right
// and every page shown inside MainForm, grouped by actor (Figures 2a and 2b).
// =============================================================================
#include "core/Enums.h"
#include "ui/Ui.h"

namespace UARMS
{
ref class Person;
ref class Student;
ref class Faculty;
ref class CourseOffering;
ref class Semester;

// ----------------------------------------------------------------------------- windows
public ref class LoginForm : public System::Windows::Forms::Form
{
  public:
    LoginForm();

  private:
    void onLogin(System::Object^ sender, System::EventArgs^ e);
    /// Keeps the card in the middle of the window whenever the window changes size.
    void onResize(System::Object^ sender, System::EventArgs^ e);
    void onTogglePassword(System::Object^ sender, System::EventArgs^ e);
    System::Windows::Forms::Panel^ card;
    System::Windows::Forms::TextBox^ username;
    System::Windows::Forms::TextBox^ password;
    System::Windows::Forms::Label^ message;
};

/// Closing with DialogResult::Retry means "log out and show the login again".
public ref class MainForm : public System::Windows::Forms::Form
{
  public:
    MainForm(Person^ user) : MainForm(user, nullptr) {}
    /// startPage: the menu entry to open first (nullptr = Dashboard).
    MainForm(Person^ user, System::String^ startPage);
    /// After closing with DialogResult::Yes (colours changed): the page to open in the rebuilt window.
    property System::String^ ReopenPage;
    /// Builds the page behind a menu entry for the logged-in user (also used by --selftest).
    static System::Windows::Forms::Control^ createPage(System::String^ page);
    /// The menu entries a role sees (Figures 2a and 2b).
    static array<System::String^>^ menuFor(Person^ user);
    /// The grey line under a page's title.
    static System::String^ subtitleFor(System::String^ page);
    /// Opens a menu entry (used by --selftest for screenshots).
    void showPage(System::String^ page);

  private:
    void addMenu(System::String^ text);
    void addMenuHeading(System::String^ text);
    void onMenuClick(System::Object^ sender, System::EventArgs^ e);
    void onMenuPaint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e);
    void onMenuHover(System::Object^ sender, System::EventArgs^ e);
    void onUserClick(System::Object^ sender, System::EventArgs^ e);
    void onProfile(System::Object^ sender, System::EventArgs^ e);
    void onAppearance(System::Object^ sender, System::EventArgs^ e);
    void onSearch(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);
    void onChangePassword(System::Object^ sender, System::EventArgs^ e);
    void onLogout(System::Object^ sender, System::EventArgs^ e);
    void show(System::String^ page);

    Person^ user;
    System::String^ currentPage;
    System::Windows::Forms::FlowLayoutPanel^ menu;
    System::Windows::Forms::Panel^ content;
    System::Windows::Forms::TextBox^ searchBox;
    System::Windows::Forms::ContextMenuStrip^ userMenu;
};

/// The first page after logging in: key figures, two charts, upcoming dates and recent activity,
/// chosen for the user's role.
public ref class DashboardPage : public System::Windows::Forms::UserControl
{
  public:
    DashboardPage(Person^ person);

  private:
    void addStat(System::String^ icon, System::String^ title, System::String^ value, System::String^ note,
                 System::Drawing::Color accent);
    System::Windows::Forms::Panel^ addCard(System::Windows::Forms::TableLayoutPanel^ row, System::String^ title);
    void addChart(System::String^ title, System::Data::DataTable^ data, System::String^ format);
    void addUpcoming();
    void addActivity(System::String^ title, System::Data::DataTable^ rows);
    void forAdmin();
    void forStudent(Student^ student);
    void forLecturer(Faculty^ lecturer);
    static int currentSemesterId();

    System::Windows::Forms::TableLayoutPanel^ stats;
    System::Windows::Forms::TableLayoutPanel^ middle;
    System::Windows::Forms::Panel^ bottom;
};

// ----------------------------------------------------------------------------- shared
/// UC02 View profile: the logged-in person's own details (uses the virtual displayProfile).
public ref class ProfilePage : public System::Windows::Forms::UserControl
{
  public:
    ProfilePage(Person^ person);
};

/// UC09 / UC08: one course offering's class list, with grade entry and the class list report.
public ref class ClassListPage : public GridPage
{
  public:
    ClassListPage(CourseOffering^ offering);
    virtual void reload() override;
    /// Opens the page in its own window.
    static void showFor(CourseOffering^ offering);

  private:
    void enterGrade();
    void removeGrade();
    void printList();
    CourseOffering^ offering;
};

/// Requests and enrollments (Figure 7). One page, three uses:
///   Lecturer  - the requests I made: request a course for a student (UC10), withdraw (UC11)
///   Approvals - Head of Department: pending requests for my department (UC12)
///   Registry  - every enrollment with a status filter and every transition
public enum class EnrollmentView { Lecturer, Approvals, Registry };

public ref class EnrollmentsPage : public GridPage
{
  public:
    EnrollmentsPage(EnrollmentView view);
    virtual void reload() override;

  private:
    void request();
    void approve();
    void reject();
    void withdraw();
    void registerApproved();
    void registerDirectly();
    void drop();
    System::Object^ pickEnrollment();
    EnrollmentView view;
    System::Windows::Forms::ComboBox^ statusFilter;
};

// ----------------------------------------------------------------------------- student
/// UC03-UC05: a student's courses; register approved requests and drop registered courses.
public ref class MyCoursesPage : public GridPage
{
  public:
    MyCoursesPage(Student^ student);
    virtual void reload() override;

  private:
    void registerCourse();
    void dropCourse();
    Student^ student;
    System::Windows::Forms::ComboBox^ semesterFilter;
};

/// UC06 View grades / transcript (also used by the Registry for any student).
public ref class TranscriptPage : public GridPage
{
  public:
    TranscriptPage(Student^ student);
    virtual void reload() override;

  private:
    void openReport();
    Student^ student;
};

/// UC07 View fee balance: billed, paid and owed per semester, and the payments made.
public ref class MyFeesPage : public GridPage
{
  public:
    MyFeesPage(Student^ student);
    virtual void reload() override;

  private:
    Student^ student;
    System::Windows::Forms::DataGridView^ payments;
};

// ----------------------------------------------------------------------------- lecturer
/// UC08: the offerings a lecturer teaches; opens the class list and grade entry.
public ref class MyClassesPage : public GridPage
{
  public:
    MyClassesPage(Faculty^ lecturer);
    virtual void reload() override;

  private:
    void openClass();
    Faculty^ lecturer;
    System::Windows::Forms::ComboBox^ semesterFilter;
};

// ----------------------------------------------------------------------------- registry (admin)
public ref class StudentsPage : public GridPage
{
  public:
    StudentsPage();
    virtual void reload() override;

    /// The student form (Personal, Academic, Guardian tabs), shared by editing and registration.
    static FieldDialog^ buildForm(System::String^ title, Student^ s);
    /// Copies the form into s, validates it and saves it through AdminStaff::captureStudent.
    static void saveForm(FieldDialog^ d, Student^ s);

    /// Shows the students matching text (used by the search box in the top bar).
    void searchFor(System::String^ text);

  private:
    void edit();
    void remove();
    void transcript();
    void createLogin();
    System::Windows::Forms::TextBox^ search;
};

/// UC13 "Register student": a page of its own, separate from the student list.
public ref class StudentRegistrationPage : public System::Windows::Forms::UserControl
{
  public:
    StudentRegistrationPage();

  private:
    void newForm();
    void onRegister(System::Object^ sender, System::EventArgs^ e);
    void onClear(System::Object^ sender, System::EventArgs^ e);
    System::Windows::Forms::Panel^ host;
    FieldDialog^ form;
    Student^ student;
};

public ref class FacultyPage : public GridPage
{
  public:
    FacultyPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void createLogin();
    void editFaculty(Faculty^ f);
};

public ref class AdminStaffPage : public GridPage
{
  public:
    AdminStaffPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void createLogin();
    void editStaff(System::Object^ staff);
};

public ref class AccountsPage : public GridPage
{
  public:
    AccountsPage();
    virtual void reload() override;
    /// Creates a login for a person (UC15); used by the people pages too.
    static void createFor(Role role, int personId, System::String^ suggestedUsername, System::String^ name);

  private:
    void resetPassword();
    void enable();
    void disable();
    void remove();
};

public ref class DepartmentsPage : public GridPage
{
  public:
    DepartmentsPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void editDepartment(System::Object^ department);
};

public ref class ProgrammesPage : public GridPage
{
  public:
    ProgrammesPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void curriculum();
    void editProgramme(System::Object^ programme);
};

/// The courses of one programme's curriculum.
public ref class CurriculumPage : public GridPage
{
  public:
    CurriculumPage(System::Object^ programme);
    virtual void reload() override;

  private:
    void addCourse();
    void removeCourse();
    System::Object^ programme;
};

public ref class CoursesPage : public GridPage
{
  public:
    CoursesPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void retire();
    void remove();
    void editCourse(System::Object^ course);
    System::Windows::Forms::ComboBox^ departmentFilter;
};

public ref class SemestersPage : public GridPage
{
  public:
    SemestersPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void open();
    void close();
    void remove();
    void editSemester(Semester^ s);
};

public ref class OfferingsPage : public GridPage
{
  public:
    OfferingsPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void classList();
    void editOffering(CourseOffering^ o);
    System::Windows::Forms::ComboBox^ semesterFilter;
};

public ref class FeeItemsPage : public GridPage
{
  public:
    FeeItemsPage();
    virtual void reload() override;

  private:
    void add();
    void edit();
    void remove();
    void balances();
    void editItem(System::Object^ item);
    System::Windows::Forms::ComboBox^ semesterFilter;
};

public ref class PaymentsPage : public GridPage
{
  public:
    PaymentsPage();
    virtual void reload() override;

  private:
    void record();
    void remove();
    System::Windows::Forms::TextBox^ search;
};

/// UC19 / UC20 and the extra reports, each with its options.
public ref class ReportsPage : public System::Windows::Forms::UserControl
{
  public:
    ReportsPage();

  private:
    void onTranscript(System::Object^ sender, System::EventArgs^ e);
    void onGraduating(System::Object^ sender, System::EventArgs^ e);
    void onFees(System::Object^ sender, System::EventArgs^ e);
    void onClassList(System::Object^ sender, System::EventArgs^ e);
    System::Windows::Forms::Panel^ group(System::String^ title, System::String^ description);
    System::Windows::Forms::ComboBox^ combo(System::Collections::IEnumerable^ items, bool allowAll);

    System::Windows::Forms::FlowLayoutPanel^ body;
    System::Windows::Forms::ComboBox^ transcriptStudent;
    System::Windows::Forms::NumericUpDown^ graduatingYear;
    System::Windows::Forms::ComboBox^ graduatingProgramme;
    System::Windows::Forms::ComboBox^ feeSemester;
    System::Windows::Forms::CheckBox^ feeOwingOnly;
    System::Windows::Forms::ComboBox^ classOffering;
};

/// UC23 View audit log.
public ref class AuditPage : public GridPage
{
  public:
    AuditPage();
    virtual void reload() override;

  private:
    System::Windows::Forms::ComboBox^ limitFilter;
};
} // namespace UARMS
