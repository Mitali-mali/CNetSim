package VehicleSharingSystem;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * Vehicle DAO Class
 * Handles database operations for Vehicle entity
 */
public class VehicleDAO {

    /**
     * Fetch all available vehicles from the database
     * 
     * @return List of available Vehicle objects
     */
    public static List<Vehicle> getAllAvailableVehicles() {
        List<Vehicle> vehicles = new ArrayList<>();
        String query = "SELECT * FROM vehicles WHERE available = true";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query);
             ResultSet resultSet = statement.executeQuery()) {
            
            while (resultSet.next()) {
                int id = resultSet.getInt("id");
                String type = resultSet.getString("type");
                String model = resultSet.getString("model");
                double rentPerHour = resultSet.getDouble("rent_per_hour");
                boolean available = resultSet.getBoolean("available");
                
                vehicles.add(new Vehicle(id, type, model, rentPerHour, available));
            }
            
        } catch (SQLException e) {
            System.err.println("Error fetching available vehicles: " + e.getMessage());
        }
        
        return vehicles;
    }

    /**
     * Get a vehicle by ID from the database
     * 
     * @param vehicleId the vehicle ID
     * @return Vehicle object if found, null otherwise
     */
    public static Vehicle getVehicleById(int vehicleId) {
        String query = "SELECT * FROM vehicles WHERE id = ?";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setInt(1, vehicleId);
            
            try (ResultSet resultSet = statement.executeQuery()) {
                if (resultSet.next()) {
                    String type = resultSet.getString("type");
                    String model = resultSet.getString("model");
                    double rentPerHour = resultSet.getDouble("rent_per_hour");
                    boolean available = resultSet.getBoolean("available");
                    
                    return new Vehicle(vehicleId, type, model, rentPerHour, available);
                }
            }
            
        } catch (SQLException e) {
            System.err.println("Error fetching vehicle: " + e.getMessage());
        }
        
        return null;
    }

    /**
     * Update the availability status of a vehicle
     * 
     * @param vehicleId the vehicle ID
     * @param available the new availability status
     * @return true if update is successful, false otherwise
     */
    public static boolean updateVehicleAvailability(int vehicleId, boolean available) {
        String query = "UPDATE vehicles SET available = ? WHERE id = ?";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setBoolean(1, available);
            statement.setInt(2, vehicleId);
            
            int rowsUpdated = statement.executeUpdate();
            return rowsUpdated > 0;
            
        } catch (SQLException e) {
            System.err.println("Error updating vehicle availability: " + e.getMessage());
            return false;
        }
    }

    /**
     * Fetch all vehicles from the database
     * 
     * @return List of all Vehicle objects
     */
    public static List<Vehicle> getAllVehicles() {
        List<Vehicle> vehicles = new ArrayList<>();
        String query = "SELECT * FROM vehicles";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query);
             ResultSet resultSet = statement.executeQuery()) {
            
            while (resultSet.next()) {
                int id = resultSet.getInt("id");
                String type = resultSet.getString("type");
                String model = resultSet.getString("model");
                double rentPerHour = resultSet.getDouble("rent_per_hour");
                boolean available = resultSet.getBoolean("available");
                
                vehicles.add(new Vehicle(id, type, model, rentPerHour, available));
            }
            
        } catch (SQLException e) {
            System.err.println("Error fetching all vehicles: " + e.getMessage());
        }
        
        return vehicles;
    }

    /**
     * Add a new vehicle to the database
     * 
     * @param vehicle the Vehicle object to add
     * @return true if insertion is successful, false otherwise
     */
    public static boolean addVehicle(Vehicle vehicle) {
        String query = "INSERT INTO vehicles (type, model, rent_per_hour, available) VALUES (?, ?, ?, ?)";
        
        try (Connection connection = DBConnection.getConnection();
             PreparedStatement statement = connection.prepareStatement(query)) {
            
            statement.setString(1, vehicle.getType());
            statement.setString(2, vehicle.getModel());
            statement.setDouble(3, vehicle.getRentPerHour());
            statement.setBoolean(4, vehicle.isAvailable());
            
            int rowsInserted = statement.executeUpdate();
            return rowsInserted > 0;
            
        } catch (SQLException e) {
            System.err.println("Error adding vehicle: " + e.getMessage());
            return false;
        }
    }
}
