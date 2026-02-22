# TROUBLESHOOTING GUIDE - Vehicle Sharing System

Complete guide to resolve common issues when setting up and running the Vehicle Sharing System.

---

## 🔧 TROUBLESHOOTING BY ERROR MESSAGE

### Error: "No suitable driver found for jdbc:mysql://localhost:3306/vehicle_sharing_db"

**Cause:** MySQL JDBC driver (Connector/J) not in classpath

**Solutions:**

**1. In Eclipse:**
- Right-click Project → Build Path → Configure Build Path
- Libraries tab → Add External JARs
- Select `mysql-connector-java-8.0.33.jar`
- Apply and Close

**2. In IntelliJ:**
- File → Project Structure → Libraries
- Click + (Plus) → Java
- Select `mysql-connector-java-8.0.33.jar`
- OK

**3. Verify JAR Location:**
```bash
# Confirm JAR file exists
dir mysql-connector-java-8.0.33.jar

# Check CLASSPATH includes JAR
echo %CLASSPATH%
```

**4. Download if Missing:**
- Visit: https://dev.mysql.com/downloads/connector/j/
- Download latest mysql-connector-java JAR
- Add to project lib folder

---

### Error: "Access denied for user 'root'@'localhost'"

**Cause:** Incorrect MySQL password in `DBConnection.java`

**Solution:**

**Step 1:** Verify MySQL password
```bash
# Test MySQL connection
mysql -u root -p
# Enter your actual MySQL password
```

**Step 2:** Update DBConnection.java
```java
// Open DBConnection.java
private static final String DB_PASSWORD = "your_actual_mysql_password";
// Change to your real password
```

**Step 3:** Test connection again

**Common Passwords to Try:**
```
- "" (blank/empty)
- "root"
- "123456"
- "password"
```

**Step 4:** Reset MySQL Password (if forgotten)
```
Windows: Use MySQL Workbench
Mac/Linux: Use command line
See MySQL documentation for password reset
```

---

### Error: "Unknown database 'vehicle_sharing_db'"

**Cause:** Database not created

**Solution:**

**Option 1: Using MySQL Command Line**
```bash
# Connect to MySQL
mysql -u root -p

# Create database
CREATE DATABASE vehicle_sharing_db;

# Verify creation
SHOW DATABASES;
```

**Option 2: Using MySQL Workbench**
1. Open MySQL Workbench
2. Right-click on Schemas
3. Create New Schema
4. Name: `vehicle_sharing_db`
5. Apply

**Option 3: Run Setup Script**
1. Copy entire content of `database_setup.sql`
2. Open MySQL Command Line or Workbench
3. Paste and execute

---

### Error: "Table 'vehicle_sharing_db.users' doesn't exist"

**Cause:** Tables not created

**Solution:**

**Step 1:** Verify database exists
```sql
SHOW DATABASES;
-- Should show: vehicle_sharing_db
```

**Step 2:** Create tables using `database_setup.sql`
```sql
USE vehicle_sharing_db;
-- Copy and paste entire database_setup.sql content
-- Execute all SQL statements
```

**Step 3:** Verify tables created
```sql
USE vehicle_sharing_db;
SHOW TABLES;
-- Should show: users, vehicles, bookings
```

---

### Error: "Class not found: com.mysql.cj.jdbc.Driver"

**Cause:** JDBC driver JAR not found during compilation

**Solution:**

**1. Check JAR file exists:**
```bash
ls lib/mysql-connector-java*.jar
# Or on Windows:
dir lib\mysql-connector-java*.jar
```

**2. Add to classpath during compilation:**
```bash
javac -cp mysql-connector-java-8.0.33.jar src/VehicleSharingSystem/*.java
```

**3. Add to classpath during execution:**
```bash
java -cp bin:mysql-connector-java-8.0.33.jar VehicleSharingSystem.Main
# Or on Windows:
java -cp bin;mysql-connector-java-8.0.33.jar VehicleSharingSystem.Main
```

---

### Error: "Connection refused (Connection refused)"

**Cause:** MySQL server not running

**Solution:**

**Windows:**
1. Check Services:
   - Press Windows + R
   - Type: services.msc
   - Find MySQL service
   - Right-click → Start

**Or use Command Line:**
```bash
# Start MySQL
net start MySQL80

# Or for different versions
net start MySQL57
```

**Mac:**
```bash
# Using Homebrew (if installed)
brew services start mysql

# Or directly
mysql.server start
```

**Linux:**
```bash
# Using systemctl
sudo systemctl start mysql

# Or
sudo service mysql start

# Or
systemctl start mysqld
```

**Verify MySQL is Running:**
```bash
# Try to connect
mysql -u root -p

# If successful, MySQL is running
```

---

### Error: "Cannot find symbol - class Scanner/ArrayList/etc"

**Cause:** Missing imports or JDK issue

**Solution:**

**1. Check imports in Main.java:**
```java
import java.util.List;
import java.util.ArrayList;
import java.util.Scanner;
import VehicleSharingSystem.*;
```

**2. Verify JDK installed:**
```bash
java -version
# Should show JDK 8 or higher
```

**3. Check IDE JDK configuration:**
- Eclipse: Window → Preferences → Java → Installed JREs
- IntelliJ: File → Project Structure → SDKs

**4. Set IDE to use correct JDK:**
- Use JDK 8+ (1.8 or later)
- Not JRE (Runtime Environment)

---

### Error: "SQLException: no more data"

**Cause:** Empty ResultSet or query issue

**Solution:**

**1. Check database has data:**
```sql
SELECT * FROM users;
SELECT * FROM vehicles;
SELECT * FROM bookings;
```

**2. Verify data inserted correctly:**
```sql
-- Sample query for users
SELECT COUNT(*) FROM users;
-- Should show: 3 (from sample data)

-- Sample query for vehicles
SELECT COUNT(*) FROM vehicles;
-- Should show: 10 (from sample data)
```

**3. Check SQL queries in DAO files:**
- Verify table names are correct
- Verify column names match database
- Ensure WHERE clauses match data

---

### Error: "NullPointerException" When Accessing Object

**Cause:** Object is null (login failed, user not found, etc.)

**Solution:**

**1. Check login credentials are correct:**
```sql
SELECT * FROM users WHERE email = 'your_email@example.com';
-- If no results, user doesn't exist in database
```

**2. Check registration successful:**
- Register user again
- Verify in database with SQL query above

**3. Add null checks in code:**
```java
User user = UserDAO.loginUser(email, password);
if (user != null) {
    // Process
} else {
    System.out.println("User not found");
}
```

---

### Error: "Input mismatch exception" When Entering Numbers

**Cause:** Non-numeric input for numeric field

**Solution:**

**1. When booking, enter valid number:**
```
Vehicle ID: 1 (not "one")
Hours: 5 (not "five")
```

**2. Use only digits for numeric fields**

**3. Error message will show:**
"Invalid vehicle ID" or "Invalid number of hours"

**4. Try again with numeric input**

---

### Error: "JDBC Connection String Syntax Error"

**Cause:** Incorrect connection string format

**Solution:**

**Correct Format:**
```java
jdbc:mysql://host:port/database_name
```

**Example:**
```java
"jdbc:mysql://localhost:3306/vehicle_sharing_db"
```

**Common Issues:**
- Extra spaces in URL
- Wrong port number (should be 3306)
- Typo in database name
- Missing slashes

**Verify in DBConnection.java:**
```java
private static final String DB_URL = "jdbc:mysql://localhost:3306/vehicle_sharing_db";
// Should be exactly as shown above
```

---

## 🚀 COMMON SETUP ISSUES

### Issue: Project Won't Compile

**Checklist:**
- [ ] All Java files in correct package location
- [ ] Package statement matches directory structure
- [ ] All imports are correct
- [ ] No syntax errors (check IDE error markers)
- [ ] JDK 8+ installed
- [ ] Project build path configured correctly

**Fix:**
1. Clean project: Project → Clean
2. Rebuild: Project → Build All
3. Check console for specific errors
4. Fix errors and rebuild

---

### Issue: Application Runs But Database Operations Fail

**Checklist:**
- [ ] MySQL server running
- [ ] Database created: `vehicle_sharing_db`
- [ ] All 3 tables created (users, vehicles, bookings)
- [ ] Sample data inserted
- [ ] Correct credentials in DBConnection.java
- [ ] JDBC driver in classpath

**Verify Database:**
```sql
-- Connect to MySQL
mysql -u root -p your_password

-- Check database exists
SHOW DATABASES;

-- Check tables
USE vehicle_sharing_db;
SHOW TABLES;

-- Check sample data
SELECT COUNT(*) FROM users;
SELECT COUNT(*) FROM vehicles;
```

---

### Issue: Incorrect Display/Formatting

**Problem:** Menu or output not formatting correctly

**Solution:**
1. Check console window size (should be wide enough)
2. Verify character encoding is UTF-8
3. Terminal should support box-drawing characters
4. Try different terminal/console

**Fix in IDE:**
- Eclipse: Window → Preferences → General → Workspace → Text File Encoding → UTF-8
- IntelliJ: File → Settings → Editor → File Encodings → UTF-8

---

### Issue: Can't Find Source Files in Project

**Solution:**

**Eclipse:**
1. Check src folder exists in project
2. Check files are in: src/VehicleSharingSystem/
3. Right-click project → Refresh (F5)
4. Files should appear

**IntelliJ:**
1. Right-click project → Mark Directory As → Sources Root
2. Check files appear in Project view

---

### Issue: Previous Session Data Lost

**Problem:** User or booking data disappears after restart

**Cause:** Database connection issue or data not committed

**Solution:**
1. Check MySQL is running
2. Verify database and tables exist
3. Query database directly:
```sql
SELECT * FROM users;
SELECT * FROM bookings;
```
4. If data exists in database, application will show it
5. If not, data wasn't committed properly

---

## 📊 VERIFICATION COMMANDS

### Test MySQL Installation

```bash
# Test MySQL server running
mysql -u root -p

# If successful, exit with:
EXIT;
```

### Test JDBC Driver

```bash
# Check JAR file
ls mysql-connector-java-8.0.33.jar

# Verify in classpath
echo %CLASSPATH%
```

### Test Database Setup

```sql
-- Connect to MySQL
mysql -u root -p

-- Run these commands:
SELECT COUNT(*) FROM vehicle_sharing_db.users;
-- Should return: 3

SELECT COUNT(*) FROM vehicle_sharing_db.vehicles;
-- Should return: 10

SELECT COUNT(*) FROM vehicle_sharing_db.bookings;
-- Should return: 0 or more
```

### Test Java Installation

```bash
# Check JDK version
java -version
# Should show JDK 8 or higher, NOT JRE

# Should display something like:
# openjdk version "11.0.13" 2021-10-19
```

---

## 🆘 IF ALL ELSE FAILS

### Step 1: Verify Prerequisites
- [ ] MySQL installed and running
- [ ] JDK 8+ installed (not JRE)
- [ ] MySQL JDBC driver downloaded
- [ ] IDE (Eclipse/IntelliJ) installed

### Step 2: Start Fresh
```bash
# Delete bin folder
rm -rf bin
# or on Windows:
rmdir /s bin

# Rebuild project
# Eclipse: Project → Clean → OK
# IntelliJ: Build → Rebuild Project
```

### Step 3: Recreate Database
```sql
-- Drop and recreate database
DROP DATABASE vehicle_sharing_db;

-- Create new database
CREATE DATABASE vehicle_sharing_db;
USE vehicle_sharing_db;

-- Run entire database_setup.sql script
```

### Step 4: Update Credentials
- Open `DBConnection.java`
- Verify and update all connection parameters
- Verify MySQL password is correct

### Step 5: Test Again
- Right-click Main.java
- Run As → Java Application
- Follow prompts

---

## 📝 Getting Help

### Check These Resources:
1. **README.md** - Full documentation
2. **IDE-SETUP.md** - Detailed IDE configuration
3. **PROJECT_STRUCTURE.md** - Visual architecture
4. **Code Comments** - Inline documentation in each file

### Online Resources:
- [MySQL Official Docs](https://dev.mysql.com/doc/)
- [Java JDBC Guide](https://docs.oracle.com/javase/tutorial/jdbc/)
- [Eclipse Help](https://help.eclipse.org/)
- [IntelliJ Help](https://www.jetbrains.com/help/idea/)

### Test Cases:
- See **TEST_PLAN.md** for expected behavior
- Run test cases to identify specific failures

---

## ✅ TROUBLESHOOTING CHECKLIST

Use this comprehensive checklist:

- [ ] MySQL server is running
- [ ] Database `vehicle_sharing_db` exists
- [ ] Tables: users, vehicles, bookings exist
- [ ] Sample data inserted in vehicles (10 records)
- [ ] JDBC driver JAR added to project classpath
- [ ] Password updated in DBConnection.java
- [ ] Project compiles without errors
- [ ] JDK 8+ installed (not JRE)
- [ ] IDE correctly configured
- [ ] Can connect to MySQL from command line
- [ ] Application starts without errors
- [ ] Can register new user
- [ ] Can login with registered user
- [ ] Can view available vehicles list
- [ ] Can book a vehicle
- [ ] Can view booking history

**All checked = System working!** ✅

---

## 🆘 CONTACTING SUPPORT

Before contacting support, provide:

1. **Error message** (exact text)
2. **When error occurs** (registration, login, booking, etc.)
3. **Steps to reproduce** (what you did before error)
4. **System info:**
   - MySQL version
   - JDK version
   - IDE and version
   - Operating system

---

**Last Updated:** February 22, 2026  
**Troubleshooting Guide v1.0**  
**Status:** ✅ Complete

Remember: Most issues are resolved by verifying MySQL is running and credentials are correct! 🚀
