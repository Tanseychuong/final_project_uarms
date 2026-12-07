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
- It must build with **no warnings** (`/W4` is on).
- If you changed the DB, update `database/schema.sql` (and `seed.sql` if useful) **in the same PR**, and say so in the PR description so everyone re-runs the scripts.
- At least one teammate approves before merging. Use *Squash and merge*.

## Avoiding merge conflicts

- Claim a task in [`docs/PLAN.md`](docs/PLAN.md) before starting.
- `src/ui/Forms.h`, `src/ui/MainForms.cpp` (menus), `src/data/Repositories.h` and `database/schema.sql` are shared hot spots. Keep your edits there small and merge them quickly.
- Put new logic in **new files** (your own repository/service class) rather than growing shared ones.

## Code style

- C++/CLI (C++17), 4-space indent, braces on their own line (see `.clang-format`; in VS use *Ctrl+K, Ctrl+D* to format).
- Classes `PascalCase`; functions and variables `camelCase`; private members end in `_` (`studentNumber_`).
- Everything goes in `namespace uarms`.
- Each header starts with a `/** @file ... @brief ... */` comment, and public methods get a one-line `///` comment. Documentation is 10% of the grade.
- **Never** build SQL by concatenating user input. Always use `?` parameters:
  ```cpp
  db_.query("SELECT * FROM students WHERE student_number = ?", {number});
  ```
- Catch `DatabaseError` in the UI layer and show a friendly message. Don't let it crash the app.
- Never commit `config/db.ini`, build folders, or `.vs/`.
