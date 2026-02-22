package VehicleSharingSystem;

/**
 * Booking Model Class
 * Represents a booking in the Vehicle Sharing System
 */
public class Booking {
    private int id;
    private int userId;
    private int vehicleId;
    private int hours;
    private double totalAmount;

    // Constructor with all parameters
    public Booking(int id, int userId, int vehicleId, int hours, double totalAmount) {
        this.id = id;
        this.userId = userId;
        this.vehicleId = vehicleId;
        this.hours = hours;
        this.totalAmount = totalAmount;
    }

    // Constructor without id (for new bookings)
    public Booking(int userId, int vehicleId, int hours, double totalAmount) {
        this.userId = userId;
        this.vehicleId = vehicleId;
        this.hours = hours;
        this.totalAmount = totalAmount;
    }

    // Getters and Setters
    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public int getUserId() {
        return userId;
    }

    public void setUserId(int userId) {
        this.userId = userId;
    }

    public int getVehicleId() {
        return vehicleId;
    }

    public void setVehicleId(int vehicleId) {
        this.vehicleId = vehicleId;
    }

    public int getHours() {
        return hours;
    }

    public void setHours(int hours) {
        this.hours = hours;
    }

    public double getTotalAmount() {
        return totalAmount;
    }

    public void setTotalAmount(double totalAmount) {
        this.totalAmount = totalAmount;
    }

    @Override
    public String toString() {
        return "Booking{" +
                "id=" + id +
                ", userId=" + userId +
                ", vehicleId=" + vehicleId +
                ", hours=" + hours +
                ", totalAmount=" + totalAmount +
                '}';
    }
}
