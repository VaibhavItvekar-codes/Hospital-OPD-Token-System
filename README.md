# Hospital-OPD-Token-System
A Hospital OPD Token System using C and MYSQL
🏥 Hospital OPD Token Management System

A C-based Hospital OPD Token Management System integrated with MySQL and Data Structures to manage patient registration, doctor appointments and token queues efficiently.

🚀 Features

- Patient Registration: Register patients and generate unique Patient IDs.
- Patient Search: Search patient records and view visit history.
- Token Booking: Book OPD tokens for selected doctors.
- Queue Management: Maintain separate FIFO queues for each doctor.
- Token Cancellation: Cancel waiting tokens.
- Patient Consultation: Call the next patient and record consultation notes.
- Daily Reports: Rank doctors based on the number of patients attended.

🛠️ Technologies Used

- C Programming
- MySQL
- Visual Studio Code

🌳 Data Structures Used

Data Structure| Application
Binary Search Tree| Patient management
Linked List| Patient visit history
Queue| Doctor-wise token management
Array| Doctor records
Insertion Sort| Daily doctor ranking

🗄️ Database

Database Name: "opd_db"

Tables:

- "patients" – Stores patient information.
- "doctors" – Stores doctor information.
- "tokens" – Stores token bookings and consultation records.

📂 Project Structure

Hospital-OPD-Token-System/
│
├── main.c
├── structures.h
├── functions.h
├── booking2.c
├── BST.c
├── history.c
├── doctor3.c
├── patirnt.c
├── token.c
├── queue.c
├── report.c
├── database.sql
└── README.md

⚙️ Setup

1. Install and configure MySQL.
2. Execute "database.sql" to create the database and tables.
3. Configure MySQL credentials in the application.
4. Compile and run the project with the required MySQL libraries.

🎯 Objective

To demonstrate the practical implementation of Data Structures and Database Management concepts through a real-world hospital OPD token management application.
