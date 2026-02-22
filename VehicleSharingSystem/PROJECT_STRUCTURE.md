# PROJECT STRUCTURE - Vehicle Sharing System

## Complete Directory Layout

```
d:\ayush\mitali project\VehicleSharingSystem\
│
├── 📄 Documentation Files (Read in this order)
│   ├── INDEX.md                      ← File navigation & quick guide
│   ├── PROJECT_SUMMARY.md            ← Overview & checklists
│   ├── QUICKSTART.md                 ← 5-minute setup
│   ├── IDE-SETUP.md                  ← Eclipse/IntelliJ configuration
│   ├── README.md                     ← Complete documentation
│   └── PROJECT_STRUCTURE.md          ← This file
│
├── 🗄️ Database File
│   └── database_setup.sql            ← SQL script (run this in MySQL)
│
├── 📦 Source Code Package
│   └── src/
│       └── VehicleSharingSystem/     ← Main package (Java files)
│           │
│           ├── 🎯 Application Entry Point
│           │   └── Main.java         ← RUN THIS FILE (345 lines)
│           │
│           ├── 🗄️ Database Layer
│           │   └── DBConnection.java ← JDBC connection management (56 lines)
│           │
│           ├── 📊 Data Access Objects (DAO Layer)
│           │   ├── UserDAO.java      ← User database operations (115 lines)
│           │   ├── VehicleDAO.java   ← Vehicle database operations (145 lines)
│           │   └── BookingDAO.java   ← Booking database operations (117 lines)
│           │
│           └── 📋 Model Classes (Entity/Data Layer)
│               ├── User.java         ← User entity (64 lines)
│               ├── Vehicle.java      ← Vehicle entity (77 lines)
│               └── Booking.java      ← Booking entity (72 lines)
│
└── 📚 Optional Folders
    ├── lib/                          ← For JDBC JAR file
    │   └── mysql-connector-java-8.0.33.jar
    │
    └── bin/                          ← Generated during compilation
        └── VehicleSharingSystem/     ← Compiled .class files
```

---

## Hierarchical Layer View

```
┌─────────────────────────────────────────────────────────────────┐
│                  PRESENTATION LAYER                             │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │  Main.java - Menu-driven Console Interface              │   │
│  │  ├─ User Registration Form                              │   │
│  │  ├─ User Login Form                                    │   │
│  │  ├─ Vehicle Browsing Menu                              │   │
│  │  ├─ Vehicle Booking Interface                          │   │
│  │  ├─ Booking History View                               │   │
│  │  └─ Logout Function                                    │   │
│  └──────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
                            ↕↕↕
┌─────────────────────────────────────────────────────────────────┐
│                  BUSINESS LOGIC LAYER (DAO)                     │
│ ┌──────────────────┬──────────────────┬──────────────────┐      │
│ │  UserDAO.java    │ VehicleDAO.java  │ BookingDAO.java  │      │
│ │ ├─ Register      │ ├─ Get Available │ ├─ Create        │      │
│ │ ├─ Login         │ ├─ Get Details   │ ├─ Get by User   │      │
│ │ ├─ Check Email   │ ├─ Update Status │ ├─ Get by ID     │      │
│ │ └─ Get by ID     │ └─ Get All       │ └─ Get All       │      │
│ └──────────────────┴──────────────────┴──────────────────┘      │
└─────────────────────────────────────────────────────────────────┘
                            ↕↕↕
┌─────────────────────────────────────────────────────────────────┐
│                    MODEL/ENTITY LAYER                           │
│  ┌──────────────┬──────────────┬──────────────────────┐         │
│  │  User.java   │ Vehicle.java │  Booking.java        │         │
│  │ ├─ id        │ ├─ id        │  ├─ id               │         │
│  │ ├─ name      │ ├─ type      │  ├─ userId           │         │
│  │ ├─ email     │ ├─ model     │  ├─ vehicleId        │         │
│  │ └─ password  │ ├─ rent/hour │  ├─ hours            │         │
│  │              │ └─ available │  └─ totalAmount      │         │
│  └──────────────┴──────────────┴──────────────────────┘         │
└─────────────────────────────────────────────────────────────────┘
                            ↕↕↕
┌─────────────────────────────────────────────────────────────────┐
│               DATABASE CONNECTION LAYER                         │
│  ┌───────────────────────────────────────────────────────────┐  │
│  │  DBConnection.java - JDBC Connection Management         │  │
│  │  ├─ Connect to MySQL                                    │  │
│  │  ├─ Handle PreparedStatements                           │  │
│  │  └─ Close Connection Resources                          │  │
│  └───────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
                            ↕↕↕
┌─────────────────────────────────────────────────────────────────┐
│                      DATABASE LAYER                            │
│  ┌──────────────────────────────────────────────────────────┐  │
│  │         MySQL Database: vehicle_sharing_db              │  │
│  │ ┌─────────────┬──────────────┬─────────────────┐        │  │
│  │ │  users      │  vehicles    │  bookings       │        │  │
│  │ ├─ id (PK)   │ ├─ id (PK)   │ ├─ id (PK)      │        │  │
│  │ ├─ name      │ ├─ type      │ ├─ user_id (FK) │        │  │
│  │ ├─ email     │ ├─ model     │ ├─ vehicle_id   │        │  │
│  │ └─ password  │ ├─ rent_per  │ ├─ hours        │        │  │
│  │              │ └─ available │ └─ total_amount │        │  │
│  │ 3 Records    │ 10 + Records │ Dynamic Records │        │  │
│  └─────────────┴──────────────┴─────────────────┘        │  │
│  └──────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
```

---

## Data Flow Diagram

```
┌─────────┐
│  START  │
└────┬────┘
     │
     ↓
┌───────────────────────────────────┐
│   Main Menu (Main.java)           │
│  1. Register                      │
│  2. Login                         │
│  3. Exit                          │
└───────┬──────────────────────────┘
        │
        ├─→ Register ──→ User Input ──→ UserDAO.registerUser()
        │                                      ↓
        │                                 Save to DB
        │
        ├─→ Login ──→ User Input ──→ UserDAO.loginUser()
        │                                ↓
        │                           Verify in DB
        │                                ↓
        │                          [Logged In Menu]
        │                          1. View Vehicles
        │                          2. Book Vehicle
        │                          3. My Bookings
        │                          4. Logout
        │
        │        ┌────────────────────────────────────┐
        │        │   [After Login]                    │
        │        │   View Vehicles ──→ VehicleDAO.getAllAvailableVehicles()
        │        │                            ↓
        │        │                       Display List
        │        │
        │        │   Book Vehicle ──→ User Select + Hours
        │        │                        ↓
        │        │                  Calculate Cost
        │        │                        ↓
        │        │                  BookingDAO.createBooking()
        │        │                        ↓
        │        │                  VehicleDAO.updateVehicleAvailability(false)
        │        │                        ↓
        │        │                  Save to Database
        │        │
        │        │   My Bookings ──→ BookingDAO.getBookingsByUserId()
        │        │                        ↓
        │        │                   Display Bookings
        │        │
        │        │   Logout ──→ Clear Session ──→ Back to Main Menu
        │        └────────────────────────────────────┘
        │
        └─→ Exit ──→ Close Scanner ──→ System.exit(0)
            │
            ↓
        ┌───────────┐
        │   END     │
        └───────────┘
```

---

## Class Relationships Diagram

```
┌───────────────────────────────────────────────────────────────┐
│                         Main.java                             │
│                   (Application Controller)                    │
│                                                               │
│  Uses: UserDAO, VehicleDAO, BookingDAO                       │
│  Creates: User, Vehicle, Booking objects                     │
└───────────────────────────────────────────────────────────────┘
         ↑                ↑                      ↑
         │                │                      │
         │                │                      │
    Uses │            Uses │                 Uses│
         │                │                      │
         │                │                      │
┌────────┴─────┐  ┌───────┴─────────┐  ┌────────┴────────┐
│  UserDAO      │  │  VehicleDAO    │  │  BookingDAO    │
│               │  │                │  │                │
│ - register()  │  │ - getAll()     │  │ - create()     │
│ - login()     │  │ - getById()    │  │ - getByUserId()│
│ - checkEmail()│  │ - update()     │  │ - getById()    │
│ - getById()   │  │ - add()        │  │ - getAll()     │
│               │  │                │  │                │
└────────┬──────┘  └────────┬────────┘  └────────┬───────┘
         │                  │                    │
         └──→ All use DBConnection.java ←────────┘
                   (JDBC Connection)
                          │
                          ↓
                  ┌──────────────────────┐
                  │  MySQL Database      │
                  │                      │
                  │ - users table        │
                  │ - vehicles table     │
                  │ - bookings table     │
                  └──────────────────────┘


Models Used By DAOs:
┌─────────────┐  ┌───────────────┐  ┌──────────────┐
│  User.java  │  │ Vehicle.java  │  │ Booking.java │
│             │  │               │  │              │
│ - id        │  │ - id          │  │ - id         │
│ - name      │  │ - type        │  │ - userId     │
│ - email     │  │ - model       │  │ - vehicleId  │
│ - password  │  │ - rentPerHour │  │ - hours      │
│             │  │ - available   │  │ - totalAmount│
└─────────────┘  └───────────────┘  └──────────────┘
      ↑                 ↑                   ↑
      │Used By          │Used By           │Used By
      │UserDAO          │VehicleDAO        │BookingDAO
      └─────────────────┴───────────────────┘
```

---

## Database Schema Relationships

```
┌─────────────────────────────────────────────────────────────┐
│                                                             │
│  ┌─────────────────┐          ┌──────────────────────┐   │
│  │      users      │          │    vehicles          │     │
│  ├─────────────────┤          ├──────────────────────┤   │
│  │ id [PK]         │          │ id [PK]              │     │
│  │ name            │          │ type                 │     │
│  │ email [UNIQUE]  │          │ model                │     │
│  │ password        │          │ rent_per_hour        │     │
│  │ created_at      │          │ available [bool]     │     │
│  │                 │          │ created_at           │     │
│  └─────────────────┘          └──────────────────────┘     │
│         │                              │                   │
│         │ FK                           │ FK                │
│         │ (user_id)              (vehicle_id)              │
│         └──────────────┬────────────────┘                  │
│                        │                                    │
│              ┌─────────────────┐                           │
│              │    bookings     │                           │
│              ├─────────────────┤                           │
│              │ id [PK]         │                           │
│              │ user_id [FK]    │────→ users.id            │
│              │ vehicle_id [FK] │────→ vehicles.id          │
│              │ hours [INT]     │                           │
│              │ total_amount    │                           │
│              │ created_at      │                           │
│              └─────────────────┘                           │
│                                                             │
│  Relationships:                                             │
│  - One User can have Many Bookings                         │
│  - One Vehicle can have Many Bookings                      │
│  - One Booking belongs to One User and One Vehicle        │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

## File Dependencies

```
Main.java (Entry Point)
    │
    ├─→ Imports: UserDAO, VehicleDAO, BookingDAO
    ├─→ Imports: User, Vehicle, Booking (models)
    └─→ Uses: Scanner, List, String operations
    
    
UserDAO.java
    ├─→ Imports: User (model)
    └─→ Imports: DBConnection, SQL classes
    
    
VehicleDAO.java
    ├─→ Imports: Vehicle (model)
    ├─→ Imports: DBConnection, SQL classes
    └─→ Imports: ArrayList, List
    
    
BookingDAO.java
    ├─→ Imports: Booking (model)
    ├─→ Imports: DBConnection, SQL classes
    └─→ Imports: ArrayList, List
    
    
DBConnection.java
    ├─→ Imports: MySQL JDBC driver
    ├─→ Imports: java.sql.* (Connection, DriverManager, SQLException)
    └─→ Used by: UserDAO, VehicleDAO, BookingDAO


Model Classes (No Dependencies)
    ├─→ User.java - Standalone model
    ├─→ Vehicle.java - Standalone model
    └─→ Booking.java - Standalone model
```

---

## Configuration Files to Create/Modify

### For Development
```
Optional: lib/
    └── mysql-connector-java-8.0.33.jar
        (If not on system classpath)
```

### Files to Modify Before Running
1. **DBConnection.java**
   - Change `DB_PASSWORD` to your MySQL password
   
2. **database_setup.sql**
   - Run in MySQL before first execution

### No Other Configuration Needed!

---

## Compilation Order (If Compiling Manually)

```
1. Compile Base Classes (no dependencies)
   javac -d bin src/VehicleSharingSystem/User.java
   javac -d bin src/VehicleSharingSystem/Vehicle.java
   javac -d bin src/VehicleSharingSystem/Booking.java
   javac -d bin src/VehicleSharingSystem/DBConnection.java

2. Compile DAO Classes (depend on base classes)
   javac -d bin src/VehicleSharingSystem/UserDAO.java
   javac -d bin src/VehicleSharingSystem/VehicleDAO.java
   javac -d bin src/VehicleSharingSystem/BookingDAO.java

3. Compile Main Class (depends on everything)
   javac -d bin src/VehicleSharingSystem/Main.java

4. Run Application
   java -cp bin:mysql-connector-java-8.0.33.jar VehicleSharingSystem.Main
```

*(IDE handles this automatically)*

---

## File Size Summary

```
Source Code Files:
├── Main.java                345 lines     ~8 KB
├── DBConnection.java         56 lines     ~2 KB
├── UserDAO.java             115 lines     ~4 KB
├── VehicleDAO.java          145 lines     ~5 KB
├── BookingDAO.java          117 lines     ~4 KB
├── User.java                 64 lines     ~2 KB
├── Vehicle.java              77 lines     ~2.5 KB
└── Booking.java              72 lines     ~2.5 KB
                    ────────────────┬──────
                         Total:    ~30 KB

Documentation Files:
├── README.md               ~15 KB
├── QUICKSTART.md           ~5 KB
├── IDE-SETUP.md            ~8 KB
├── PROJECT_SUMMARY.md      ~8 KB
├── INDEX.md                ~10 KB
└── PROJECT_STRUCTURE.md    ~8 KB
                    ────────────────┬──────
                         Total:    ~54 KB

Database:
└── database_setup.sql      ~3 KB

        ────────────────────────────
        Grand Total:  ~87 KB
```

---

## Quick File Reference

| File | Size | Purpose | Edit? |
|------|------|---------|-------|
| Main.java | ~8KB | Run application | No* |
| DBConnection.java | ~2KB | DB connection | **YES** |
| UserDAO.java | ~4KB | User ops | No* |
| VehicleDAO.java | ~5KB | Vehicle ops | No* |
| BookingDAO.java | ~4KB | Booking ops | No* |
| User.java | ~2KB | Model | No* |
| Vehicle.java | ~2.5KB | Model | No* |
| Booking.java | ~2.5KB | Model | No* |
| database_setup.sql | ~3KB | Create tables | **YES** (Run once) |

*No = Only to extend with new features
**YES = Must edit/run before first use

---

## Navigation Map

```
                    START HERE
                        ↓
                   INDEX.md
                        ↓
        ┌───────────────┼───────────────┐
        ↓               ↓               ↓
   PROJECT_SUMMARY   QUICKSTART      IDE-SETUP
        ↓               ↓               ↓
   Overview      Quick Setup      Configure IDE
        ↓               ↓               ↓
    README                    RUN Main.java
        ↓
  Full Details
        ↓
  Review Code
        ↓
   UNDERSTAND
        ↓
   CUSTOMIZE
```

---

**Last Updated:** February 22, 2026  
**Status:** ✅ Complete  
**Version:** 1.0

Start with **INDEX.md** for navigation! 🚀
