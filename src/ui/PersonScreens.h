#pragma once
/**
 * @file PersonScreens.h
 * @brief The three concrete people screens used by the Admin menu.
 */
#include "repositories/AdminStaffRepository.h"
#include "repositories/FacultyRepository.h"
#include "repositories/StudentRepository.h"
#include "ui/PersonScreen.h"

namespace uarms
{

/// Admin captures and maintains student records (Admission Application form).
class StudentScreen : public PersonScreen<Student>
{
  public:
    StudentScreen(Database& db, const Session& session)
        : PersonScreen(db, session, "MANAGE STUDENTS"), repo_(db)
    {
    }

  protected:
    PersonRepository<Student>& repo() override { return repo_; }
    void fillDetails(Student& s, bool isNew) override;
    std::vector<std::string> columns() const override;
    std::vector<std::string> cells(const Student& s) const override;
    void addExtraItems(std::vector<MenuItem>& items) override;

  private:
    void changeStatus();
    void viewEnrollments();
    void transcriptPdf();
    StudentRepository repo_;
};

/// Admin maintains lecturer records (Academic Staff Application form).
class FacultyScreen : public PersonScreen<Faculty>
{
  public:
    FacultyScreen(Database& db, const Session& session)
        : PersonScreen(db, session, "MANAGE FACULTY"), repo_(db)
    {
    }

  protected:
    PersonRepository<Faculty>& repo() override { return repo_; }
    void fillDetails(Faculty& f, bool isNew) override;
    std::vector<std::string> columns() const override;
    std::vector<std::string> cells(const Faculty& f) const override;

  private:
    FacultyRepository repo_;
};

/// Admin maintains registry / admin staff records.
class AdminStaffScreen : public PersonScreen<AdminStaff>
{
  public:
    AdminStaffScreen(Database& db, const Session& session)
        : PersonScreen(db, session, "MANAGE ADMIN STAFF"), repo_(db)
    {
    }

  protected:
    PersonRepository<AdminStaff>& repo() override { return repo_; }
    void fillDetails(AdminStaff& a, bool isNew) override;
    std::vector<std::string> columns() const override;
    std::vector<std::string> cells(const AdminStaff& a) const override;

  private:
    AdminStaffRepository repo_;
};

} // namespace uarms
