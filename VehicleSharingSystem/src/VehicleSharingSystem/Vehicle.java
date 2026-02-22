package VehicleSharingSystem;

/**
 * Vehicle Model Class
 * Represents a vehicle in the Vehicle Sharing System
 */
public class Vehicle {
    private int id;
    private String type;
    private String model;
    private double rentPerHour;
    private boolean available;

    // Constructor with all parameters
    public Vehicle(int id, String type, String model, double rentPerHour, boolean available) {
        this.id = id;
        this.type = type;
        this.model = model;
        this.rentPerHour = rentPerHour;
        this.available = available;
    }

    // Constructor without id (for new vehicles)
    public Vehicle(String type, String model, double rentPerHour, boolean available) {
        this.type = type;
        this.model = model;
        this.rentPerHour = rentPerHour;
        this.available = available;
    }

    // Getters and Setters
    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public String getType() {
        return type;
    }

    public void setType(String type) {
        this.type = type;
    }

    public String getModel() {
        return model;
    }

    public void setModel(String model) {
        this.model = model;
    }

    public double getRentPerHour() {
        return rentPerHour;
    }

    public void setRentPerHour(double rentPerHour) {
        this.rentPerHour = rentPerHour;
    }

    public boolean isAvailable() {
        return available;
    }

    public void setAvailable(boolean available) {
        this.available = available;
    }

    @Override
    public String toString() {
        return "Vehicle{" +
                "id=" + id +
                ", type='" + type + '\'' +
                ", model='" + model + '\'' +
                ", rentPerHour=" + rentPerHour +
                ", available=" + available +
                '}';
    }
}
