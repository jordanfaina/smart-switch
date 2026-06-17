-- Create database
CREATE DATABASE IF NOT EXISTS edge_device;

USE edge_device;

-- Create data log table
CREATE TABLE IF NOT EXISTS data_logs (
    entry_id INT AUTO_INCREMENT PRIMARY KEY,
    
    device_id VARCHAR(50) NOT NULL,
    
    servo_pos ENUM('UP', 'DOWN') NOT NULL,
    
    light_state BOOLEAN NOT NULL,
    
    trigger_source ENUM('BUTTON', 'WIFI') NOT NULL,
    
    time_activated TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);