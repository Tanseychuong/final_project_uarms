#include "services/AuthService.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"

using namespace System;

namespace UARMS
{
AuthService^ AuthService::getInstance()
{
    if (instance == nullptr)
        instance = gcnew AuthService();
    return instance;
}

Person^ AuthService::login(String^ username, String^ password)
{
    if (String::IsNullOrWhiteSpace(username) || String::IsNullOrEmpty(password))
        throw gcnew ValidationException("Enter your username and password.");

    auto accounts = gcnew UserAccountRepository();
    auto audit = gcnew AuditRepository();
    UserAccount^ account = accounts->getByUsername(username->Trim());

    // Same message for "no such user" and "wrong password", so usernames cannot be probed.
    if (account == nullptr)
    {
        audit->logAs(0, "LOGIN_FAIL", "user_accounts", 0, nullptr, "username=" + username->Trim());
        throw gcnew ValidationException("Invalid username or password.");
    }
    if (!account->IsActive)
    {
        audit->logAs(account->UserId, "LOGIN_FAIL", "user_accounts", account->UserId, nullptr, "account disabled");
        throw gcnew ValidationException("This account is disabled. Contact the Registry.");
    }
    if (!account->verifyPassword(password))
    {
        account->recordFailedAttempt();
        accounts->update(account);
        audit->logAs(account->UserId, "LOGIN_FAIL", "user_accounts", account->UserId, nullptr,
                     "attempt " + account->FailedAttempts.ToString());
        if (!account->IsActive)
            throw gcnew ValidationException("Too many wrong passwords: the account has been locked. "
                                            "Contact the Registry to unlock it.");
        throw gcnew ValidationException("Invalid username or password.");
    }

    // Load the person behind the login, as the most specific class.
    Person^ owner = nullptr;
    if (account->StudentKey > 0)
        owner = (gcnew StudentRepository())->getById(account->StudentKey);
    else if (account->FacultyKey > 0)
        owner = (gcnew FacultyRepository())->getAsRole(account->FacultyKey);
    else if (account->AdminKey > 0)
        owner = (gcnew AdminStaffRepository())->getById(account->AdminKey);
    if (owner == nullptr)
        throw gcnew ValidationException("This login is not linked to a person record.");

    account->Owner = owner;
    account->AccountRole = owner->getRole(); // Lecturer becomes HeadOfDepartment when they head a department
    account->FailedAttempts = 0;
    account->LastLogin = DateTime::Now;
    accounts->update(account);

    user = account;
    person = owner;
    DatabaseManager::getInstance()->setSessionUser(account->UserId);
    audit->log("LOGIN", "user_accounts", account->UserId, nullptr, EnumText::toText(account->AccountRole));
    return owner;
}

void AuthService::logout()
{
    if (user != nullptr)
    {
        try
        {
            (gcnew AuditRepository())->log("LOGOUT", "user_accounts", user->UserId, nullptr, nullptr);
            DatabaseManager::getInstance()->setSessionUser(0);
        }
        catch (Exception^)
        {
            // logging out must always succeed
        }
    }
    user = nullptr;
    person = nullptr;
}

Role AuthService::currentRole()
{
    if (person == nullptr)
        throw gcnew AccessDeniedException("Please log in first.");
    return person->getRole();
}

int AuthService::personKey()
{
    return person == nullptr ? 0 : person->PersonId;
}

bool AuthService::can(Permission action, Object^ record)
{
    if (person == nullptr)
        return false;
    Role role = person->getRole();
    if (role == Role::Admin)
        return true; // the Registry may do everything (Figure 2b)

    bool lecturer = role == Role::Lecturer || role == Role::HeadOfDepartment;
    Student^ student = dynamic_cast<Student^>(record);
    Enrollment^ enrollment = dynamic_cast<Enrollment^>(record);
    CourseOffering^ offering = dynamic_cast<CourseOffering^>(record);
    if (enrollment != nullptr)
    {
        student = enrollment->EnrolledStudent;
        if (offering == nullptr)
            offering = enrollment->Offering;
    }
    bool isSelf = role == Role::Student && student != nullptr && student->PersonId == personKey();
    bool teaches = lecturer && offering != nullptr && offering->Lecturer != nullptr &&
                   offering->Lecturer->PersonId == personKey();

    switch (action)
    {
    case Permission::ViewStudent:
        return isSelf || lecturer;
    case Permission::RequestCourse:
        return lecturer;
    case Permission::WithdrawRequest:
        return lecturer && enrollment != nullptr && enrollment->RequestedBy != nullptr &&
               enrollment->RequestedBy->UserId == user->UserId;
    case Permission::DecideRequest:
    {
        auto head = dynamic_cast<HeadOfDepartment^>(person);
        return head != nullptr && head->HeadedDepartment != nullptr && offering != nullptr &&
               offering->OfferedCourse->OwningDepartment->DepartmentId == head->HeadedDepartment->DepartmentId;
    }
    case Permission::RegisterCourse:
    case Permission::DropCourse:
    case Permission::ViewGrades:
    case Permission::ViewFees:
        return isSelf;
    case Permission::EnterGrade:
    case Permission::ViewClassList:
        return teaches;
    default: // management, payments, official reports, audit log: Registry only
        return false;
    }
}

void AuthService::demand(Permission action, Object^ record)
{
    if (person == nullptr)
        throw gcnew AccessDeniedException("Please log in first.");
    if (!can(action, record))
    {
        String^ what;
        switch (action)
        {
        case Permission::RequestCourse: what = "request courses (lecturers request them for students)"; break;
        case Permission::WithdrawRequest: what = "withdraw requests made by someone else"; break;
        case Permission::DecideRequest: what = "decide on requests outside the department you head"; break;
        case Permission::EnterGrade: what = "grade students in courses you do not teach"; break;
        case Permission::ViewClassList: what = "see class lists for courses you do not teach"; break;
        case Permission::RegisterCourse:
        case Permission::DropCourse: what = "change another student's registration"; break;
        case Permission::ViewGrades:
        case Permission::ViewFees: what = "see another student's records"; break;
        default: what = "do this (Registry staff only)"; break;
        }
        throw gcnew AccessDeniedException("As " + EnumText::toText(person->getRole()) + " you may not " + what + ".");
    }
}

void AuthService::changePassword(String^ oldPassword, String^ newPassword)
{
    if (user == nullptr)
        throw gcnew AccessDeniedException("Please log in first.");
    auto accounts = gcnew UserAccountRepository();
    UserAccount^ fresh = accounts->getById(user->UserId);
    if (fresh == nullptr || !fresh->verifyPassword(oldPassword))
        throw gcnew ValidationException("The current password is wrong.");
    fresh->setPassword(newPassword);
    accounts->update(fresh);
    user->PasswordHash = fresh->PasswordHash;
    user->PasswordSalt = fresh->PasswordSalt;
    (gcnew AuditRepository())->log("PASSWORD", "user_accounts", user->UserId, nullptr, "changed own password");
}
} // namespace UARMS
