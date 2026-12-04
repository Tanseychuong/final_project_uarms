# How we work

## Branches

- `main` must **always build and run**. Nobody pushes to it directly; changes go in through pull requests.
- Make one branch per task, named `<type>/<short-name>`:
  - `feature/student-crud`, `feature/grade-entry`, `feature/transcript-report`
  - `fix/login-crash`
  - `docs/uml-class-diagram`, `db/fees-tables`

```bash
git checkout main
git pull
git checkout -b feature/student-crud
# ...work, commit often...
git push -u origin feature/student-crud
# open a Pull Request on GitHub and ask one teammate to review
```

## Commits

Write commit messages in the imperative with a short prefix:

```
feat: add StudentRepository with full CRUD
fix: handle empty result in transcript report
db: add index on enrollments.offering_id
docs: export class diagram to PDF
```

Commit small and often. Pull `main` into your branch before opening a PR (`git pull origin main`).

## Pull requests

- One feature per PR. Keep it small enough to review in 10 minutes.
- It must build (Debug x64) and you must have run it.
- If you changed the DB, update `database/schema.sql` (and `seed.sql` if useful) **in the same PR**, and say so in the PR description so everyone re-runs the scripts.
- At least one teammate approves before merging. Use *Squash and merge*.

## Avoiding merge conflicts

- Claim a task in [`docs/PLAN.md`](docs/PLAN.md) before starting.
- `UARMS/frmMain.h`, `UARMS/UARMS.vcxproj` and `database/schema.sql` are shared hot spots. Keep your edits there small and merge them quickly.
- Put new logic in **new files** (your own repository/service class) rather than growing shared ones.

## Code style

- Follow the lab format: one form per `frmXxx.h` (+ `.resx`), designer code inside `#pragma region`, event handlers below it.
- Name controls by type: `txtName`, `cboDepartment`, `btnSave`, `dataGridView1`/`dgvXxx`, `lblXxx`, `numXxx`, `chkXxx`.
- Classes `PascalCase`; methods `PascalCase` (`LoadData`, `ClearForm`); local variables `camelCase`.
- Everything goes in `namespace UARMS`.
- Every form/class starts with a short comment saying what it does; non-obvious handlers get a one-line comment. Documentation is 10% of the grade.
- **Never** build SQL by joining user input into the text. Always use `@parameters`:
  ```cpp
  cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim());
  ```
- Wrap database calls in `try { ... } catch (Exception^ ex) { MessageBox::Show(Db::FriendlyError(ex), ...); }`.
- Call `Db::Audit(user->UserId, "CREATE"/"UPDATE"/"DELETE", table, id, details)` after changes.
- Never commit `config/db.ini`, `x64/`, `.vs/` or `*.vcxproj.user`.
