-- Vehicle Sharing System - Database Setup Script
-- Run this script in MySQL to create the required database and tables

-- Create Database
CREATE DATABASE IF NOT EXISTS vehicle_sharing_db;

-- Use the created database
USE vehicle_sharing_db;

-- Create users table
CREATE TABLE IF NOT EXISTS users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100) NOT NULL,
    email VARCHAR(100) NOT NULL UNIQUE,
    password VARCHAR(100) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Create vehicles table
CREATE TABLE IF NOT EXISTS vehicles (
    id INT PRIMARY KEY AUTO_INCREMENT,
    type VARCHAR(50) NOT NULL,
    model VARCHAR(100) NOT NULL,
    rent_per_hour DOUBLE NOT NULL,
    available BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Create bookings table
CREATE TABLE IF NOT EXISTS bookings (
    id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    vehicle_id INT NOT NULL,
    hours INT NOT NULL,
    total_amount DOUBLE NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(id) ON DELETE CASCADE
);

-- Create indexes for better query performance
CREATE INDEX idx_user_email ON users(email);
CREATE INDEX idx_booking_user ON bookings(user_id);
CREATE INDEX idx_booking_vehicle ON bookings(vehicle_id);
CREATE INDEX idx_vehicle_available ON vehicles(available);

-- Insert Sample Data (Optional)
-- Sample Users
INSERT INTO users (name, email, password) VALUES
('Ayush Kumar', 'ayush@example.com', 'password123'),
('Mitali Singh', 'mitali@example.com', 'password456'),
('Rajesh Patel', 'rajesh@example.com', 'password789');

-- Sample Vehicles
INSERT INTO vehicles (type, model, rent_per_hour, available) VALUES
('Car', 'Maruti Swift', 50.00, TRUE),
('Car', 'Hyundai i20', 60.00, TRUE),
('Car', 'Tata Nexon', 70.00, TRUE),
('Bike', 'Honda CB-150', 20.00, TRUE),
('Bike', 'Royal Enfield Classic', 25.00, TRUE),
('Bus', 'Ashok Leyland', 200.00, TRUE),
('Auto', 'Bajaj Auto', 15.00, TRUE),
('SUV', 'MG Hector', 100.00, TRUE),
('Sedan', 'Toyota Fortuner', 120.00, TRUE),
('Hatchback', 'Volkswagen Polo', 55.00, TRUE);

-- Display the tables
SELECT 'Users Table:' AS '';
SELECT * FROM users;

SELECT 'Vehicles Table:' AS '';
SELECT * FROM vehicles;

SELECT 'Bookings Table:' AS '';
SELECT * FROM bookings;
