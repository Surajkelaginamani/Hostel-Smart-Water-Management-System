require('dotenv').config();
const express = require('express');
const mongoose = require('mongoose');
const cors = require('cors');

const app = express();
const PORT = 3000;

// Middleware
app.use(cors());
app.use(express.json()); // Allows Express to understand the JSON from your ESP32

// Connect to MongoDB Atlas
mongoose.connect(process.env.MONGO_URI)
  .then(() => console.log('✅ Connected to MongoDB Atlas'))
  .catch((err) => console.error('❌ MongoDB Connection Error:', err));

// Create a Schema (The blueprint for your data)
const waterSchema = new mongoose.Schema({
  room: String,
  total_Liters: Number,
  flowRate_L_min: Number,
  timestamp: { type: Date, default: Date.now }
});

// Select the database and collection you made earlier
const WaterData = mongoose.model('WaterUsage', waterSchema, 'WaterUsage');

// ---- THE API ENDPOINT ----
// This is where the ESP32 sends the data
app.post('/api/data', async (req, res) => {
  try {
    const newData = new WaterData({
      room: req.body.room,
      total_Liters: req.body.total_Liters,
      flowRate_L_min: req.body.flowRate_L_min
    });
    
    await newData.save();
    console.log(`💧 Saved data for Room ${req.body.room}: ${req.body.total_Liters}L`);
    res.status(201).json({ message: "Data saved successfully" });
  } catch (error) {
    console.error("Error saving data:", error);
    res.status(500).json({ error: "Failed to save data" });
  }
});
// ---- NEW ROUTE FOR THE DASHBOARD ----
// This sends the most recent data to the frontend
// ---- UPGRADED ROUTE FOR THE DASHBOARD ----
// Sends the latest data AND calculates Today's Consumption
// ---- UPGRADED ROUTE FOR THE DASHBOARD (DAILY & WEEKLY) ----
app.get('/api/data/latest', async (req, res) => {
  try {
    // 1. Define our timeframes
    const startOfDay = new Date();
    startOfDay.setHours(0, 0, 0, 0);

    const startOfWeek = new Date();
    startOfWeek.setDate(startOfWeek.getDate() - 7); // Look back exactly 7 days

    // 2. Fetch the data points from the database
    const latestData = await WaterData.findOne({ room: "311" }).sort({ timestamp: -1 });
    const firstDataToday = await WaterData.findOne({ room: "311", timestamp: { $gte: startOfDay } }).sort({ timestamp: 1 });
    const firstDataWeek = await WaterData.findOne({ room: "311", timestamp: { $gte: startOfWeek } }).sort({ timestamp: 1 });

    if (latestData) {
      let dailyTotal = 0;
      let weeklyTotal = 0;
      
      // 3. Calculate Today's Usage
      if (firstDataToday) {
        dailyTotal = latestData.total_Liters - firstDataToday.total_Liters;
        if (dailyTotal < 0) dailyTotal = latestData.total_Liters; // Safety fallback
      } else {
        dailyTotal = latestData.total_Liters;
      }

      // 4. Calculate This Week's Usage
      if (firstDataWeek) {
        weeklyTotal = latestData.total_Liters - firstDataWeek.total_Liters;
        if (weeklyTotal < 0) weeklyTotal = latestData.total_Liters; // Safety fallback
      } else {
        weeklyTotal = latestData.total_Liters;
      }

      // 5. Send everything to the frontend
      res.status(200).json({
        ...latestData.toObject(),
        dailyConsumption: dailyTotal,
        weeklyConsumption: weeklyTotal
      });
    } else {
      res.status(404).json({ message: "No data found" });
    }
  } catch (error) {
    console.error("Error fetching data:", error);
    res.status(500).json({ error: "Failed to fetch data" });
  }
});
// Start the server
app.listen(PORT, '0.0.0.0', () => {
  console.log(`🚀 Server running on port ${PORT}`);
});