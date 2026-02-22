package VehicleSharingSystem;

import java.util.List;
import java.util.Scanner;

/**
 * Main Application Class
 * Menu-driven console program for Vehicle Sharing System
 */
public class Main {
    private static Scanner scanner = new Scanner(System.in);
    private static User currentUser = null;

    public static void main(String[] args) {
        System.out.println("╔════════════════════════════════════════════╗");
        System.out.println("║   WELCOME TO VEHICLE SHARING SYSTEM        ║");
        System.out.println("╚════════════════════════════════════════════╝\n");

        mainMenu();
    }

    /**
     * Main menu for the application
     */
    private static void mainMenu() {
        boolean running = true;
        while (running) {
            System.out.println("\n════════════════ MAIN MENU ════════════════");
            if (currentUser != null) {
                System.out.println("Logged in as: " + currentUser.getName() + " (" + currentUser.getEmail() + ")");
                System.out.println("─────────────────────────────────────────");
                System.out.println("1. View Available Vehicles");
                System.out.println("2. Book a Vehicle");
                System.out.println("3. View My Bookings");
                System.out.println("4. Logout");
                System.out.println("5. Exit");
            } else {
                System.out.println("1. Register");
                System.out.println("2. Login");
                System.out.println("3. Exit");
            }
            System.out.println("─────────────────────────────────────────");

            System.out.print("Enter your choice: ");
            String choice = scanner.nextLine().trim();

            if (currentUser != null) {
                switch (choice) {
                    case "1":
                        viewAvailableVehicles();
                        break;
                    case "2":
                        bookVehicle();
                        break;
                    case "3":
                        viewMyBookings();
                        break;
                    case "4":
                        logout();
                        break;
                    case "5":
                        running = false;
                        break;
                    default:
                        System.out.println("❌ Invalid choice. Please try again.");
                }
            } else {
                switch (choice) {
                    case "1":
                        registerUser();
                        break;
                    case "2":
                        loginUser();
                        break;
                    case "3":
                        running = false;
                        break;
                    default:
                        System.out.println("❌ Invalid choice. Please try again.");
                }
            }
        }

        System.out.println("\n╔════════════════════════════════════════════╗");
        System.out.println("║     Thank you for using Vehicle Sharing!   ║");
        System.out.println("║               Goodbye!                     ║");
        System.out.println("╚════════════════════════════════════════════╝");
        scanner.close();
        System.exit(0);
    }

    /**
     * Register a new user
     */
    private static void registerUser() {
        System.out.println("\n═══════════════ USER REGISTRATION ═════════════════");

        System.out.print("Enter your name: ");
        String name = scanner.nextLine().trim();

        if (name.isEmpty()) {
            System.out.println("❌ Name cannot be empty.");
            return;
        }

        System.out.print("Enter your email: ");
        String email = scanner.nextLine().trim();

        if (email.isEmpty() || !email.contains("@")) {
            System.out.println("❌ Invalid email format.");
            return;
        }

        if (UserDAO.emailExists(email)) {
            System.out.println("❌ Email already registered. Please use a different email.");
            return;
        }

        System.out.print("Enter your password: ");
        String password = scanner.nextLine().trim();

        if (password.isEmpty()) {
            System.out.println("❌ Password cannot be empty.");
            return;
        }

        if (password.length() < 4) {
            System.out.println("❌ Password must be at least 4 characters long.");
            return;
        }

        User newUser = new User(name, email, password);

        if (UserDAO.registerUser(newUser)) {
            System.out.println("✅ Registration successful! Please login with your credentials.");
        } else {
            System.out.println("❌ Registration failed. Please try again.");
        }
    }

    /**
     * Login an existing user
     */
    private static void loginUser() {
        System.out.println("\n═══════════════════ USER LOGIN ═════════════════════");

        System.out.print("Enter your email: ");
        String email = scanner.nextLine().trim();

        System.out.print("Enter your password: ");
        String password = scanner.nextLine().trim();

        User user = UserDAO.loginUser(email, password);

        if (user != null) {
            currentUser = user;
            System.out.println("✅ Login successful! Welcome, " + user.getName() + "!");
        } else {
            System.out.println("❌ Invalid email or password. Please try again.");
        }
    }

    /**
     * View available vehicles
     */
    private static void viewAvailableVehicles() {
        System.out.println("\n═════════════ AVAILABLE VEHICLES ═════════════");
        
        List<Vehicle> vehicles = VehicleDAO.getAllAvailableVehicles();

        if (vehicles.isEmpty()) {
            System.out.println("❌ No vehicles available at the moment.");
        } else {
            System.out.println(String.format("%-5s | %-12s | %-15s | %-12s", "ID", "Type", "Model", "Per Hour"));
            System.out.println("─────────────────────────────────────────────────");
            
            for (Vehicle vehicle : vehicles) {
                System.out.println(String.format("%-5d | %-12s | %-15s | Rs. %-8.2f", 
                    vehicle.getId(), 
                    vehicle.getType(), 
                    vehicle.getModel(), 
                    vehicle.getRentPerHour()));
            }
        }
    }

    /**
     * Book a vehicle
     */
    private static void bookVehicle() {
        System.out.println("\n═══════════════════ BOOK VEHICLE ═════════════════════");

        List<Vehicle> vehicles = VehicleDAO.getAllAvailableVehicles();

        if (vehicles.isEmpty()) {
            System.out.println("❌ No vehicles available for booking.");
            return;
        }

        System.out.println("\nAvailable Vehicles:");
        System.out.println(String.format("%-5s | %-12s | %-15s | %-12s", "ID", "Type", "Model", "Per Hour"));
        System.out.println("─────────────────────────────────────────────────");
        
        for (Vehicle vehicle : vehicles) {
            System.out.println(String.format("%-5d | %-12s | %-15s | Rs. %-8.2f", 
                vehicle.getId(), 
                vehicle.getType(), 
                vehicle.getModel(), 
                vehicle.getRentPerHour()));
        }

        System.out.print("\nEnter vehicle ID to book: ");
        int vehicleId;
        try {
            vehicleId = Integer.parseInt(scanner.nextLine().trim());
        } catch (NumberFormatException e) {
            System.out.println("❌ Invalid vehicle ID.");
            return;
        }

        Vehicle selectedVehicle = VehicleDAO.getVehicleById(vehicleId);

        if (selectedVehicle == null || !selectedVehicle.isAvailable()) {
            System.out.println("❌ Invalid vehicle ID or vehicle is not available.");
            return;
        }

        System.out.print("Enter number of hours: ");
        int hours;
        try {
            hours = Integer.parseInt(scanner.nextLine().trim());
            if (hours <= 0) {
                System.out.println("❌ Hours must be greater than 0.");
                return;
            }
        } catch (NumberFormatException e) {
            System.out.println("❌ Invalid number of hours.");
            return;
        }

        double totalAmount = selectedVehicle.getRentPerHour() * hours;

        System.out.println("\n━━━━━━━━━━━━━━━━━━ BOOKING SUMMARY ━━━━━━━━━━━━━━━━━━");
        System.out.println("Vehicle Type   : " + selectedVehicle.getType());
        System.out.println("Vehicle Model  : " + selectedVehicle.getModel());
        System.out.println("Rent Per Hour  : Rs. " + String.format("%.2f", selectedVehicle.getRentPerHour()));
        System.out.println("Hours          : " + hours);
        System.out.println("─────────────────────────────────────────────────");
        System.out.println("Total Amount   : Rs. " + String.format("%.2f", totalAmount));
        System.out.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");

        System.out.print("\nConfirm booking? (yes/no): ");
        String confirmation = scanner.nextLine().trim().toLowerCase();

        if (!confirmation.equals("yes")) {
            System.out.println("❌ Booking cancelled.");
            return;
        }

        Booking booking = new Booking(currentUser.getId(), vehicleId, hours, totalAmount);

        if (BookingDAO.createBooking(booking)) {
            if (VehicleDAO.updateVehicleAvailability(vehicleId, false)) {
                System.out.println("✅ Booking confirmed!");
                System.out.println("✅ Vehicle has been marked as unavailable.");
            } else {
                System.out.println("⚠️  Booking created but vehicle availability update failed.");
            }
        } else {
            System.out.println("❌ Booking failed. Please try again.");
        }
    }

    /**
     * View user's bookings
     */
    private static void viewMyBookings() {
        System.out.println("\n════════════════ MY BOOKINGS ════════════════");

        List<Booking> bookings = BookingDAO.getBookingsByUserId(currentUser.getId());

        if (bookings.isEmpty()) {
            System.out.println("❌ You have no bookings yet.");
        } else {
            System.out.println(String.format("%-5s | %-12s | %-7s | %-12s", "ID", "Vehicle ID", "Hours", "Amount"));
            System.out.println("─────────────────────────────────────────────────");
            
            for (Booking booking : bookings) {
                System.out.println(String.format("%-5d | %-12d | %-7d | Rs. %-8.2f", 
                    booking.getId(), 
                    booking.getVehicleId(), 
                    booking.getHours(), 
                    booking.getTotalAmount()));
            }
            
            System.out.println("─────────────────────────────────────────────────");
            System.out.println("Total Bookings: " + bookings.size());
        }
    }

    /**
     * Logout the current user
     */
    private static void logout() {
        if (currentUser != null) {
            System.out.println("✅ Logged out successfully. Goodbye, " + currentUser.getName() + "!");
            currentUser = null;
        }
    }
}
