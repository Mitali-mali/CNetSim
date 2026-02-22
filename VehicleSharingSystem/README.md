# Vehicle Sharing System - Java Console Application

A complete **Object-Oriented Programming (OOP)** based Java console application for managing vehicle sharing services. This project uses **JDBC** for database connectivity with **MySQL**.

## 📋 Project Overview

The Vehicle Sharing System is a menu-driven console application where users can:
- **Register** and **login** to the system
- **View available vehicles** for rent
- **Book vehicles** with automatic cost calculation
- **View their booking history**
- **Manage vehicle availability** automatically

## 🏗️ Project Architecture

### Package Structure
```
VehicleSharingSystem/
├── src/
│   └── VehicleSharingSystem/
│       ├── DBConnection.java       (Database connection management)
│       ├── User.java               (User model class)
│       ├── Vehicle.java            (Vehicle model class)
│       ├── Booking.java            (Booking model class)
│       ├── UserDAO.java            (User database operations)
│       ├── VehicleDAO.java         (Vehicle database operations)
│       ├── BookingDAO.java         (Booking database operations)
│       └── Main.java               (Main application with menu)
├── database_setup.sql              (SQL script to create tables)
└── README.md                       (This file)
```

## 🗄️ Database Schema

### users Table
```sql
CREATE TABLE users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100),
    email VARCHAR(100) UNIQUE,
    password VARCHAR(100),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

### vehicles Table
```sql
CREATE TABLE vehicles (
    id INT PRIMARY KEY AUTO_INCREMENT,
    type VARCHAR(50),
    model VARCHAR(100),
    rent_per_hour DOUBLE,
    available BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

### bookings Table
```sql
CREATE TABLE bookings (
    id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    vehicle_id INT NOT NULL,
    hours INT,
    total_amount DOUBLE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id),
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(id)
);
```

## 🎯 Features

### User Side Features
✅ **User Registration**
- Register with name, email, and password
- Email validation (must be unique)
- Password validation (minimum 4 characters)

✅ **User Login**
- Secure login with email and password
- Session management

✅ **View Available Vehicles**
- Display all available vehicles
- Shows vehicle type, model, and hourly rent

✅ **Book a Vehicle**
- Select vehicle and specify hours
- Automatic cost calculation
- Booking confirmation
- Vehicle availability update

✅ **View Bookings**
- Display all bookings of logged-in user
- Shows booking ID, vehicle, hours, and amount

✅ **Logout**
- Safely logout and return to main menu

### System Features
✅ **Database Security**
- Uses `PreparedStatement` to prevent SQL injection
- Proper exception handling
- Resource management (connection closing)

✅ **Menu-Driven Interface**
- Clean and formatted console output
- Easy navigation
- Input validation

✅ **Data Persistence**
- All data stored in MySQL
- Automatic vehicle availability management
- Transaction support

## 🚀 Installation and Setup

### Prerequisites
- **Java Development Kit (JDK 8+)**
- **MySQL Server** (5.7 or later)
- **MySQL Connector/J** (JDBC driver)
- **IDE**: Eclipse, IntelliJ IDEA, or VS Code with Java extensions

### Step 1: Download and Install Prerequisites

#### Install MySQL
1. Download MySQL from [https://dev.mysql.com/downloads/mysql/](https://dev.mysql.com/downloads/mysql/)
2. Install MySQL Server and remember the root password
3. Install MySQL Workbench (optional, for database management)

#### Install JDK
1. Download JDK from [https://www.oracle.com/java/technologies/downloads/](https://www.oracle.com/java/technologies/downloads/)
2. Install JDK and set JAVA_HOME environment variable

### Step 2: Download MySQL JDBC Driver
1. Download MySQL Connector/J from [https://dev.mysql.com/downloads/connector/j/](https://dev.mysql.com/downloads/connector/j/)
2. Extract the ZIP file
3. Copy `mysql-connector-java-x.x.xx.jar` to your project's `lib` folder (create if doesn't exist)

### Step 3: Create Database and Tables

#### Using MySQL Command Line:
```bash
mysql -u root -p
```

Then copy and paste the entire content of `database_setup.sql` file.

#### Using MySQL Workbench:
1. Open MySQL Workbench
2. Connect to your MySQL server
3. File → Open SQL Script → Select `database_setup.sql`
4. Execute all queries (Ctrl + Shift + Enter)

#### Verify Database Creation:
```sql
USE vehicle_sharing_db;
SHOW TABLES;
SELECT * FROM users;
SELECT * FROM vehicles;
```

### Step 4: Update Database Credentials in DBConnection.java

Open [DBConnection.java](src/VehicleSharingSystem/DBConnection.java) and update the connection parameters:

```java
private static final String DB_URL = "jdbc:mysql://localhost:3306/vehicle_sharing_db";
private static final String DB_USER = "root";
private static final String DB_PASSWORD = "your_mysql_password"; // Change this
private static final String DB_DRIVER = "com.mysql.cj.jdbc.Driver";
```

### Step 5: Setup Project in Eclipse

#### Method 1: Create New Java Project
1. Open Eclipse
2. **File → New → Java Project**
3. Project name: `VehicleSharingSystem`
4. Click **Next**
5. In **Libraries** tab:
   - Click **Add External JARs**
   - Select `mysql-connector-java-x.x.xx.jar`
   - Click **Finish**

#### Method 2: Import Existing Project
1. **File → Open Projects from File System**
2. Select the project folder
3. Click **Finish**
4. Right-click project → **Build Path → Configure Build Path**
5. **Libraries → Add External JARs** → Select MySQL connector jar

### Step 6: Setup Project in IntelliJ IDEA

#### Method 1: Create New Project
1. **File → New → Project**
2. Select **Java**
3. Click **Next**
4. Project name: `VehicleSharingSystem`
5. Click **Finish**
6. Copy the `VehicleSharingSystem` package to `src` folder

#### Method 2: Add JDBC Driver
1. **File → Project Structure**
2. **Libraries → + (Plus icon) → Java**
3. Select `mysql-connector-java-x.x.xx.jar`
4. Click **OK**

#### Method 3: Add as Maven Project (Optional)
1. Create `pom.xml` in project root:

```xml
<project>
    <modelVersion>4.0.0</modelVersion>
    <groupId>com.vehiclesharing</groupId>
    <artifactId>VehicleSharingSystem</artifactId>
    <version>1.0</version>
    
    <dependencies>
        <dependency>
            <groupId>mysql</groupId>
            <artifactId>mysql-connector-java</artifactId>
            <version>8.0.33</version>
        </dependency>
    </dependencies>
</project>
```

2. **Right-click project → Configure → Convert to Maven Project**

## 💻 How to Run

### In Eclipse:
1. Right-click on `Main.java` in Package Explorer
2. Select **Run As → Java Application**
3. The console will display the menu

### In IntelliJ IDEA:
1. Right-click on `Main.java`
2. Select **Run 'Main'** (or press Ctrl + Shift + F10)

### From Command Line:
```bash
# Compile
javac -cp ".:mysql-connector-java-8.0.33.jar" src/VehicleSharingSystem/*.java

# Run
java -cp "src:mysql-connector-java-8.0.33.jar" VehicleSharingSystem.Main
```

## 📱 User Interface Walkthrough

### Main Menu (Logged Out)
```
════════════════ MAIN MENU ════════════════
1. Register
2. Login
3. Exit
─────────────────────────────────────────
```

### Main Menu (Logged In)
```
════════════════ MAIN MENU ════════════════
Logged in as: Ayush Kumar (ayush@example.com)
─────────────────────────────────────────
1. View Available Vehicles
2. Book a Vehicle
3. View My Bookings
4. Logout
5. Exit
─────────────────────────────────────────
```

### Registration Example
```
═══════════════ USER REGISTRATION ═════════════════
Enter your name: Rahul Kumar
Enter your email: rahul@example.com
Enter your password: securepass123
✅ Registration successful! Please login with your credentials.
```

### Login Example
```
═══════════════════ USER LOGIN ═════════════════════
Enter your email: rahul@example.com
Enter your password: securepass123
✅ Login successful! Welcome, Rahul Kumar!
```

### Booking Vehicle Example
```
═════════════ AVAILABLE VEHICLES ═════════════
ID    | Type        | Model           | Per Hour    
─────────────────────────────────────────────────
1     | Car         | Maruti Swift    | Rs. 50.00
2     | Car         | Hyundai i20     | Rs. 60.00
3     | Bike        | Honda CB-150    | Rs. 20.00
─────────────────────────────────────────────────

Enter vehicle ID to book: 1
Enter number of hours: 3

━━━━━━━━━━━━━━━━━━ BOOKING SUMMARY ━━━━━━━━━━━━━━━━━━
Vehicle Type   : Car
Vehicle Model  : Maruti Swift
Rent Per Hour  : Rs. 50.00
Hours          : 3
─────────────────────────────────────────────────
Total Amount   : Rs. 150.00
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

Confirm booking? (yes/no): yes
✅ Booking confirmed!
✅ Vehicle has been marked as unavailable.
```

## 📝 Sample Test Cases

### Test Case 1: User Registration
1. Input: Name="John", Email="john@example.com", Password="123456"
2. Output: Registration successful message
3. Verify: User appears in database

### Test Case 2: Duplicate Email Registration
1. Try registering with existing email
2. Output: "Email already registered" message

### Test Case 3: User Login
1. Input: Email="john@example.com", Password="123456"
2. Output: Success message with welcome
3. Verify: User session starts

### Test Case 4: Vehicle Booking
1. Select available vehicle
2. Enter hours
3. Confirm booking
4. Output: Booking confirmed, vehicle marked unavailable

### Test Case 5: View Bookings
1. Login as user with existing bookings
2. Select "View My Bookings"
3. Output: List of all bookings with details

## 🔒 Security Features

✅ **SQL Injection Prevention**
- Uses `PreparedStatement` for all database queries
- Parameters are properly escaped

✅ **Error Handling**
- Try-catch blocks for exception handling
- Informative error messages

✅ **Input Validation**
- Email format validation
- Password strength validation
- Numeric input validation

✅ **Resource Management**
- Proper connection closing
- Try-with-resources for automatic resource management

## 🛠️ Troubleshooting

### Issue: "No suitable driver found"
**Solution:** Ensure MySQL JDBC driver is in classpath and correct version is used.

### Issue: "Access denied for user 'root'"
**Solution:** Check MySQL password in `DBConnection.java` matches your MySQL installation.

### Issue: "Class not found: com.mysql.cj.jdbc.Driver"
**Solution:** Add MySQL Connector JAR to project classpath/build path.

### Issue: "Unknown database 'vehicle_sharing_db'"
**Solution:** Run the `database_setup.sql` script to create database and tables.

### Issue: "Table doesn't exist"
**Solution:** Verify all tables were created by running:
```sql
USE vehicle_sharing_db;
SHOW TABLES;
```

## 🎓 OOP Concepts Used

✅ **Encapsulation**
- Model classes with private variables and public getters/setters

✅ **Abstraction**
- DAO classes abstract database operations
- DBConnection class abstracts connection management

✅ **Single Responsibility Principle**
- Each class has single responsibility
- Model classes for data, DAO for operations, Main for UI

✅ **Reusability**
- DAO methods are reusable across application
- Model classes used across multiple operations

## 📚 File Descriptions

### DBConnection.java
Manages MySQL database connection using JDBC.
- `getConnection()`: Establishes database connection
- `closeConnection()`: Closes database connection safely

### User.java
Model class representing a user with getters and setters.

### Vehicle.java
Model class representing a vehicle with availability tracking.

### Booking.java
Model class representing a booking with cost details.

### UserDAO.java
Database operations for users:
- `registerUser()`: Insert new user
- `loginUser()`: Verify credentials
- `emailExists()`: Check email uniqueness
- `getUserById()`: Fetch user details

### VehicleDAO.java
Database operations for vehicles:
- `getAllAvailableVehicles()`: Get available vehicles
- `getVehicleById()`: Get specific vehicle
- `updateVehicleAvailability()`: Update availability status
- `getAllVehicles()`: Get all vehicles
- `addVehicle()`: Add new vehicle

### BookingDAO.java
Database operations for bookings:
- `createBooking()`: Create new booking
- `getBookingsByUserId()`: Get user's bookings
- `getBookingById()`: Get specific booking
- `getAllBookings()`: Get all bookings

### Main.java
Console application with:
- Menu-driven interface
- User authentication
- Vehicle booking system
- Booking history display

## 🎯 Future Enhancements

- Graphical User Interface (GUI) using Swing/JavaFX
- Payment gateway integration
- Rating and review system
- Booking cancellation and refunds
- Advanced search filters
- Email notifications
- Admin dashboard
- Vehicle maintenance tracking

## 📄 License

This project is open source and available for educational purposes.

## 👨‍💼 Author

Vehicle Sharing System - A Complete Java JDBC Project
Developed for learning Object-Oriented Programming and Database Management

---

**For questions or support, please refer to the code comments and documentation provided in each Java class.**

Happy Coding! 🚀
