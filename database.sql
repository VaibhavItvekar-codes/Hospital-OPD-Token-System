
CREATE DATABASE IF NOT EXIST opd_db;

USE opd_db;


CREATE TABLE patients (
    patient_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    age INT,
    phone VARCHAR(10)
);


CREATE TABLE doctors (
    doctor_id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    specialization VARCHAR(30)
);


CREATE TABLE tokens (
    token_no INT AUTO_INCREMENT PRIMARY KEY,
    patient_id INT NOT NULL,
    doctor_id INT NOT NULL,
    status VARCHAR(10) NOT NULL DEFAULT 'WAITING',
    notes VARCHAR(200),
    visit_date DATE NOT NULL,

    FOREIGN KEY (patient_id)
        REFERENCES patients(patient_id),

    FOREIGN KEY (doctor_id)
        REFERENCES doctors(doctor_id)
);


INSERT INTO doctors
(doctor_id, name, specialization)
VALUES
(101, 'Dr. Amit', 'Cardiology'),
(102, 'Dr. Priya', 'Neurology'),
(103, 'Dr. Rahul', 'Orthopedics');


INSERT INTO patients (name, age, phone)
VALUES
('Rahul Sharma', 25, '9876543210'),
('Aman Verma', 30, '9876543211'),
('Priya Patil', 22, '9876543212');


SELECT * FROM patients;
SELECT * FROM doctors;
SELECT * FROM tokens;
