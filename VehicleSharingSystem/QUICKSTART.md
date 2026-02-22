# QUICK START GUIDE - Vehicle Sharing System

## ⚡ Quick Setup (5 Minutes)

### 1️⃣ Install Prerequisites
```
- Java JDK 8+ (from oracle.com)
- MySQL Server (from mysql.com)
- MySQL Connector/J JAR file
```

### 2️⃣ Create Database
Open MySQL and run:
```sql
CREATE DATABASE vehicle_sharing_db;
USE vehicle_sharing_db;
```

Then copy and paste entire content of `database_setup.sql` file and execute.

### 3️⃣ Update DBConnection.java
```java
private static final String DB_USER = "root";
private static final String DB_PASSWORD = "your_password"; // ← Change this
```

### 4️⃣ Add JDBC Driver to Project

**In Eclipse:**
- Right-click Project → Build Path → Configure Build Path
- Libraries → Add External JAR → Select mysql-connector-java-x.x.xx.jar
- Apply and Close

**In IntelliJ:**
- File → Project Structure → Libraries → + → Java
- Select mysql-connector-java-x.x.xx.jar
- OK

### 5️⃣ Run Application
- Right-click Main.java → Run As → Java Application
- Or Run 'Main' in IntelliJ

---

## 📦 Project Files Structure

```
VehicleSharingSystem/
├── src/VehicleSharingSystem/
│   ├── DBConnection.java        ← Updates needed (password)
│   ├── User.java
│   ├── Vehicle.java
│   ├── Booking.java
│   ├── UserDAO.java
│   ├── VehicleDAO.java
│   ├── BookingDAO.java
│   └── Main.java               ← Run this file
├── database_setup.sql          ← Execute this in MySQL
├── README.md                   ← Full documentation
└── QUICKSTART.md              ← This file
```

---

## 🧪 Test the Application

### Test Scenario:
1. **Register** → Create account with email/password
2. **Login** → Use registered credentials
3. **View Vehicles** → See available vehicles list
4. **Book Vehicle** → Select car, enter hours, confirm
5. **View Bookings** → See all your bookings
6. **Logout** → Return to main menu

### Sample Test Data:
```
Email: ayush@example.com
Password: password123
```

---

## 🚨 Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| "No suitable driver found" | Add MySQL JDBC jar to classpath |
| "Access denied for user 'root'" | Check password in DBConnection.java |
| "Unknown database" | Run database_setup.sql script |
| "Connection refused" | Check MySQL server is running |

---

## 📝 Database Credentials (DEFAULT)

```
Host:     localhost
Port:     3306
Database: vehicle_sharing_db
Username: root
Password: (blank or your password)
```

Update password in `DBConnection.java` if needed.

---

## 💡 Features at a Glance

| Feature | Status |
|---------|--------|
| User Registration | ✅ |
| User Login | ✅ |
| View Vehicles | ✅ |
| Book Vehicle | ✅ |
| View Bookings | ✅ |
| Auto Cost Calculation | ✅ |
| Availability Management | ✅ |
| Security (PreparedStatement) | ✅ |

---

## 🔗 Important Links

- [JDK Download](https://www.oracle.com/java/technologies/downloads/)
- [MySQL Download](https://dev.mysql.com/downloads/mysql/)
- [MySQL Connector/J](https://dev.mysql.com/downloads/connector/j/)
- [Eclipse IDE](https://www.eclipse.org/)
- [IntelliJ IDEA](https://www.jetbrains.com/idea/)

---

## 📞 Support

For detailed information, see **README.md**

For code documentation, check comments in each **Java file**

---

**Ready to start? Run Main.java now!** 🚀
