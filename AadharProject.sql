CREATE DATABASE IF NOT EXISTS aadhaar_db;
USE aadhaar_db;

CREATE TABLE IF NOT EXISTS citizens (
    aadhaar_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dob VARCHAR(15) NOT NULL,
    gender VARCHAR(15) NOT NULL,
    address VARCHAR(100) NOT NULL,
    mobile VARCHAR(15) NOT NULL,
    enroll_status VARCHAR(15) DEFAULT 'Pending',
    aadhaar_status VARCHAR(15) DEFAULT 'Active'
);

CREATE TABLE IF NOT EXISTS record_history (
    log_id INT AUTO_INCREMENT PRIMARY KEY,
    aadhaar_id VARCHAR(20),
    action_desc VARCHAR(200),
    action_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
USE aadhaar_db;
SELECT * FROM citizens;
SELECT * FROM record_history;