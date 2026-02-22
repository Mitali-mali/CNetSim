package VehicleSharingSystem;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * Booking DAO Class
 * Handles database operations for Booking entity
 */
public class BookingDAO {

    /**
     * Create a new booking in the database
     * 
     * @param booking the Booking object to create
     * @return true if booking creation is successful, false otherwise
     */
    public static boolean createBooking(Booking booking) {
        String query = "INSERT INTO bookings (user_id, vehicle_id, hours, total_amount) VALUES (?, ?, ?, ?)";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setInt(1, booking.getUserId());
            statement.setInt(2, booking.getVehicleId());
            statement.setInt(3, booking.getHours());
            statement.setDouble(4, booking.getTotalAmount());
            
            int rowsInserted = statement.executeUpdate();
            return rowsInserted > 0;
            
        } catch (SQLException e) {
            System.err.println("Error creating booking: " + e.getMessage());
            return false;
        }
    }

    /**
     * Retrieve all bookings for a specific user
     * 
     * @param userId the user ID
     * @return List of Booking objects for the user
     */
    public static List<Booking> getBookingsByUserId(int userId) {
        List<Booking> bookings = new ArrayList<>();
        String query = "SELECT * FROM bookings WHERE user_id = ? ORDER BY id DESC";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setInt(1, userId);
            
            try (ResultSet resultSet = statement.executeQuery()) {
                while (resultSet.next()) {
                    int id = resultSet.getInt("id");
                    int vehicleId = resultSet.getInt("vehicle_id");
                    int hours = resultSet.getInt("hours");
                    double totalAmount = resultSet.getDouble("total_amount");
                    
                    bookings.add(new Booking(id, userId, vehicleId, hours, totalAmount));
                }
            }
            
        } catch (SQLException e) {
            System.err.println("Error retrieving bookings: " + e.getMessage());
        }
        
        return bookings;
    }

    /**
     * Get a booking by ID from the database
     * 
     * @param bookingId the booking ID
     * @return Booking object if found, null otherwise
     */
    public static Booking getBookingById(int bookingId) {
        String query = "SELECT * FROM bookings WHERE id = ?";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setInt(1, bookingId);
            
            try (ResultSet resultSet = statement.executeQuery()) {
                if (resultSet.next()) {
                    int userId = resultSet.getInt("user_id");
                    int vehicleId = resultSet.getInt("vehicle_id");
                    int hours = resultSet.getInt("hours");
                    double totalAmount = resultSet.getDouble("total_amount");
                    
                    return new Booking(bookingId, userId, vehicleId, hours, totalAmount);
                }
            }
            
        } catch (SQLException e) {
            System.err.println("Error retrieving booking: " + e.getMessage());
        }
        
        return null;
    }

    /**
     * Get all bookings from the database
     * 
     * @return List of all Booking objects
     */
    public static List<Booking> getAllBookings() {
        List<Booking> bookings = new ArrayList<>();
        String query = "SELECT * FROM bookings ORDER BY id DESC";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query);
             ResultSet resultSet = statement.executeQuery()) {
            
            while (resultSet.next()) {
                int id = resultSet.getInt("id");
                int userId = resultSet.getInt("user_id");
                int vehicleId = resultSet.getInt("vehicle_id");
                int hours = resultSet.getInt("hours");
                double totalAmount = resultSet.getDouble("total_amount");
                
                bookings.add(new Booking(id, userId, vehicleId, hours, totalAmount));
            }
            
        } catch (SQLException e) {
            System.err.println("Error retrieving all bookings: " + e.getMessage());
        }
        
        return bookings;
    }
}
