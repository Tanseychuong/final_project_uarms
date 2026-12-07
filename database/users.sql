-- =============================================================================
-- UARMS - optional least-privilege MySQL account for the application.
-- Run AFTER schema.sql, as root:
--     mysql -u root -p < database/users.sql
--
-- The application only needs to read and change rows and call
-- sp_graduating_list. With this account it
-- cannot DROP or ALTER tables, create users, or touch other databases, so a
-- leaked config/db.ini does far less damage than leaking the root password.
-- Then set user=uarms_app and the password below in config/db.ini.
-- CHANGE THE PASSWORD before using this anywhere real.
-- =============================================================================
CREATE USER IF NOT EXISTS 'uarms_app'@'localhost' IDENTIFIED BY 'Uarms#App2026';
GRANT SELECT, INSERT, UPDATE, DELETE, EXECUTE ON uarms.* TO 'uarms_app'@'localhost';
FLUSH PRIVILEGES;
