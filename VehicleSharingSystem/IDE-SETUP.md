# IDE SETUP GUIDE - Vehicle Sharing System

Complete step-by-step guide to set up the Vehicle Sharing System in Eclipse or IntelliJ IDEA.

---

## 🌙 ECLIPSE IDE SETUP

### Step 1: Create New Java Project

1. **File → New → Java Project**
2. **Project Name:** `VehicleSharingSystem`
3. **JRE:** Use default JRE (1.8+)
4. Click **Next**
5. Click **Finish**

### Step 2: Create Package

1. Right-click on **src** folder
2. **New → Package**
3. **Package Name:** `VehicleSharingSystem`
4. Click **Finish**

### Step 3: Create Java Classes

**Create the following files one by one:**

1. **DBConnection.java**
   - Right-click package → New → Class
   - Name: `DBConnection`
   - Create and add code from provided file

2. **User.java**
   - Right-click package → New → Class
   - Name: `User`
   - Add code

3. **Vehicle.java**
   - Right-click package → New → Class
   - Name: `Vehicle`
   - Add code

4. **Booking.java**
   - Right-click package → New → Class
   - Name: `Booking`
   - Add code

5. **UserDAO.java**
   - Right-click package → New → Class
   - Name: `UserDAO`
   - Add code

6. **VehicleDAO.java**
   - Right-click package → New → Class
   - Name: `VehicleDAO`
   - Add code

7. **BookingDAO.java**
   - Right-click package → New → Class
   - Name: `BookingDAO`
   - Add code

8. **Main.java**
   - Right-click package → New → Class
   - Name: `Main`
   - Add code

### Step 4: Add MySQL JDBC Driver

1. **Create folder:**
   - Right-click project → Folder → Create new folder
   - Name: `lib`

2. **Add JAR file:**
   - Copy `mysql-connector-java-8.0.33.jar` to `lib` folder
   - Or download from: https://dev.mysql.com/downloads/connector/j/

3. **Configure Build Path:**
   - Right-click project → **Build Path → Configure Build Path**
   - Go to **Libraries** tab
   - Click **Add External JARs**
   - Navigate to `lib` folder
   - Select `mysql-connector-java-8.0.33.jar`
   - Click **Open**
   - Click **Apply and Close**

### Step 5: Update Database Connection

1. Open **DBConnection.java**
2. Update these lines:
   ```java
   private static final String DB_URL = "jdbc:mysql://localhost:3306/vehicle_sharing_db";
   private static final String DB_USER = "root";
   private static final String DB_PASSWORD = "your_mysql_password"; // ← CHANGE THIS
   ```
3. Save file (Ctrl+S)

### Step 6: Run Application

1. **Right-click Main.java**
2. **Run As → Java Application**
3. Application starts in Console view

### Step 7: Stop Application

- Click the **Stop** button in console
- Or select console and press **Ctrl+C** if in terminal

---

## 💻 INTELLIJ IDEA SETUP

### Step 1: Create New Java Project

1. **File → New → Project**
2. **Language:** Select **Java**
3. **Build System:** Select **IntelliJ**
4. **JDK:** Select 1.8+ (or newer)
5. Click **Next**
6. **Project Name:** `VehicleSharingSystem`
7. **Project Location:** Your desired path
8. Click **Create**

### Step 2: Create Package and Classes

1. **Right-click src folder → New → Package**
2. **Package Name:** `VehicleSharingSystem`
3. Create 8 Java classes as listed above (same as Eclipse)

### Step 3: Add MySQL JDBC Driver as Library

**Method 1: Direct JAR Addition**

1. **File → Project Structure** (Ctrl+Alt+Shift+S)
2. **Libraries → + (Plus Icon) → Java**
3. Navigate to `mysql-connector-java-8.0.33.jar`
4. Select the JAR file
5. Click **OK**
6. Select **VehicleSharingSystem** from dropdown (or your project)
7. Click **OK**

**Method 2: Download from IDE**

1. **File → Project Structure → Libraries**
2. Click **+** and search for MySQL
3. Let IntelliJ download and configure automatically

### Step 4: Configure MySQL Connection Details

Same as Eclipse:
1. Open **DBConnection.java**
2. Update password and other credentials
3. Save (Ctrl+S)

### Step 5: Run Application

**Method 1: From Main.java**
1. Right-click **Main.java**
2. Select **Run 'Main'** (or Shift+F10)

**Method 2: From Run Menu**
1. **Run → Run 'Main'**

**Method 3: Keyboard Shortcut**
1. Place cursor in Main.java
2. Press **Ctrl+Shift+F10** (Windows/Linux)

### Step 6: View Output

- Output appears in **Run** tool window at bottom
- Errors appear in **Problems** tab

---

## 🔧 DATABASE SETUP (BOTH IDEs)

### Step 1: Start MySQL Server

**Windows:**
```bash
# If installed as service, it starts automatically
# Or start from Services management
```

**Mac/Linux:**
```bash
mysql.server start
# or
sudo systemctl start mysql
```

### Step 2: Create Database

**Option 1: MySQL Command Line**
```bash
mysql -u root -p
```
Enter password, then:
```sql
CREATE DATABASE IF NOT EXISTS vehicle_sharing_db;
USE vehicle_sharing_db;

-- Then copy and paste all SQL from database_setup.sql
```

**Option 2: MySQL Workbench**
1. Open MySQL Workbench
2. **File → Open SQL Script**
3. Select `database_setup.sql`
4. Click Execute (or Ctrl+Shift+Enter)

**Option 3: Eclipse/IntelliJ Database Tools**

**In Eclipse:**
1. **Window → Show View → Other → Database → Data Source Explorer**
2. Create new database connection
3. Run SQL script

**In IntelliJ:**
1. **View → Tool Windows → Database**
2. **+ → Data Source → MySQL**
3. Configure connection
4. Test connection
5. Run SQL script

### Step 3: Verify Database

```sql
USE vehicle_sharing_db;
SHOW TABLES;
SELECT COUNT(*) FROM users;
SELECT COUNT(*) FROM vehicles;
```

---

## 📋 BUILD AND RUN CHECKLIST

- [ ] JDK 8+ installed
- [ ] MySQL server installed and running
- [ ] MySQL database created with tables
- [ ] All 8 Java classes created in VehicleSharingSystem package
- [ ] MySQL JDBC JAR added to project
- [ ] DBConnection.java updated with credentials
- [ ] No compilation errors (red squiggles)
- [ ] Can run Main.java without errors

---

## 🐛 DEBUGGING

### Enable Breakpoints in Eclipse

1. **Window → Show View → Debug**
2. Click line number in editor to add breakpoint
3. Right-click Main.java → Debug As → Java Application
4. Program pauses at breakpoint
5. Use Step Over/Into to debug

### Enable Debugging in IntelliJ

1. Click line number to add breakpoint (red dot appears)
2. Right-click Main.java → Debug 'Main'
3. Use Debug view to step through code
4. View variables in Variables panel

---

## 🔗 IMPORTANT KEYBOARD SHORTCUTS

### Eclipse
| Action | Shortcut |
|--------|----------|
| Run | Ctrl+F11 |
| Debug | F11 |
| Stop | Ctrl+F2 |
| Save | Ctrl+S |
| Format Code | Ctrl+Shift+F |
| Import Packages | Ctrl+Shift+O |

### IntelliJ
| Action | Shortcut |
|--------|----------|
| Run | Shift+F10 |
| Debug | Shift+F9 |
| Stop | Ctrl+F2 |
| Save | Ctrl+S |
| Reformat Code | Ctrl+Alt+L |
| Optimize Imports | Ctrl+Alt+O |

---

## 📊 PROJECT STRUCTURE AFTER SETUP

```
VehicleSharingSystem/
├── src/
│   └── VehicleSharingSystem/
│       ├── DBConnection.java
│       ├── User.java
│       ├── Vehicle.java
│       ├── Booking.java
│       ├── UserDAO.java
│       ├── VehicleDAO.java
│       ├── BookingDAO.java
│       └── Main.java
├── lib/  (Optional, for JAR storage)
│   └── mysql-connector-java-8.0.33.jar
├── bin/  (Generated automatically)
├── .classpath
├── .project
├── database_setup.sql
├── README.md
├── QUICKSTART.md
└── IDE-SETUP.md
```

---

## ✅ VERIFICATION CHECKLIST

After setup, verify:

- [ ] All Java classes compile without errors
- [ ] MySQL database `vehicle_sharing_db` exists
- [ ] All tables (users, vehicles, bookings) created
- [ ] Sample data inserted in vehicles table
- [ ] Database connection test succeeds
- [ ] Main menu appears on application run
- [ ] Can register new user
- [ ] Can login with test user
- [ ] Can view available vehicles
- [ ] Can book a vehicle

---

## 🎯 NEXT STEPS

1. **Test the application thoroughly**
2. **Try all features from main menu**
3. **Review the code and understand OOP concepts**
4. **Modify and extend the system** with new features
5. **Deploy in production** (with proper security)

---

## 📞 SUPPORT

If issues arise:
1. Check MySQL is running
2. Verify MySQL JDBC JAR in classpath
3. Check database and tables exist
4. Review error messages in console
5. Check DBConnection.java credentials
6. Refer to README.md for detailed information

---

**Happy Coding! 🚀**
