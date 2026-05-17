Hostel Smart Water Management System

🎯 Overview
An end-to-end IoT and Full-Stack solution designed specifically to monitor, track, and limit water consumption in hostel rooms. Acting as a continuous hardware-to-cloud pipeline, this project seamlessly blends physical sensor data with an automated, cloud-hosted MERN-stack dashboard to provide real-time analytics and management capabilities for hostel rectors.

✨ Key Features

Calculates real-time water volume using hardware interrupts and flow sensors

Provides instant local feedback via a 16x2 I2C LCD and multi-tier 5V buzzer alarms

Automatically calculates and tracks daily, weekly, and all-time water usage metrics

Features a responsive, mobile-ready Single Page Application (SPA) for the Rector's office

Employs automated visual UI alerts (Normal, Warning, Limit Exceeded) based on live consumption

📊 System Highlights
Our hardware-software architecture revealed highly reliable data streams. Notable capabilities include:

Hybrid Dashboard Engine: Intelligently displays live data for active hardware nodes (Room 311) while maintaining a clean, "Awaiting Sensor" UI state for unconnected rooms.

Smart Alert Thresholds: Dynamically shifts UI states and hardware buzzer tones based on precise mathematical thresholds (e.g., 1.5L Warning, 2.0L Limit Exceeded).

Hardware Independence: The system calculates rolling temporal data (Today, Past 7 Days) entirely on the cloud backend, ensuring accurate metrics even if the local ESP32 temporarily loses power.

🛠️ Technical Implementation
Core Components

Hardware interrupt logic for high-frequency pulse counting

Decoupled frontend/backend architecture ensuring secure database interactions

Server-side temporal mathematical aggregation algorithms

Synchronized hardware/cloud upload cycles (10-second intervals to optimize database writes)

Technology Stack

Frontend: HTML5, CSS3, Vanilla JavaScript (DOM Manipulation)

Backend: Node.js, Express.js

Database: MongoDB Atlas & Mongoose

Hardware: ESP32 Microcontroller, YF-S201 Sensor, C++ (Arduino Core)

Deployment: Netlify (Client) & Render (Server)

📈 Performance & Architecture
The system efficiently processes real-time sensor data and performs:

Asynchronous RESTful API requests to securely post and fetch IoT data

10-second hardware upload delays to prevent database spam and optimize bandwidth

3-second frontend AJAX polling loops to ensure the Rector's dashboard reflects near-instant hardware changes

🚀 Getting Started
Backend Setup:

Clone the Backend repository containing server.js

Navigate into the directory and run npm install to grab Express, Mongoose, and CORS

Create a .env file with your MONGO_URI connection string

Start the server using npm start (or node server.js)

Frontend Setup:

Create an isolated folder for the dashboard UI

Open the index.html file

Ensure the API_URL variable in your JavaScript points to http://localhost:3000/api/data/latest (for local development)

Double-click the HTML file to run it directly in any modern browser

📝 Database Collections
The program generates and manages an optimized MongoDB collection:

WaterUsage: Stores extracted sensor data, including the assigned room number, exact flow rate, total liters consumed, and an automated ISO timestamp.

🔍 Future Scope

Digital Complaint Register integration for tracking broken fans or leaking pipes directly in the dashboard

IoT Water Cooler Monitoring utilizing TDS and Turbidity sensors to verify drinking water safety

Automated ultrasonic level sensing to detect if internal water containers require cleaning

Automated Solenoid Valve Control to physically shut off the water supply in cases of severe policy violations

💡 Technical Note
The current backend implementation utilizes a server-side temporal aggregation approach rather than relying on the microcontroller. This specific design choice guarantees that daily and weekly water consumption metrics are calculated dynamically using database timestamps. This ensures that if the ESP32 hardware experiences a power outage or reboot, the historic data remains perfectly intact and accurate, preventing system crashes or data loss.

👨‍💻 Built by: Suraj Kelaginamani | Computer Engineering Student
