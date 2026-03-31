# ⚡ IoT Cloud Enabled Intelligent Hybrid Solar–Wind E-Station

## 📌 Overview
This project presents the design and implementation of an **IoT-based Hybrid Renewable Energy System** that integrates **solar and wind energy sources** with **battery storage** and **real-time cloud monitoring**.

The system ensures continuous and reliable power supply by combining renewable sources, storing excess energy in a lithium-ion battery, and monitoring system performance using an ESP32 microcontroller and cloud platform.

---

## 🎯 Objectives
- Integrate solar and wind energy into a hybrid system
- Ensure continuous power supply using battery backup
- Monitor voltage, current, and power in real-time
- Upload system data to cloud (ThingSpeak)
- Develop a scalable and cost-effective renewable energy solution

---

## 🔧 System Architecture


---

## ⚙️ Hardware Components

| Component | Description |
|----------|-------------|
| Solar Panel (12V, 10W) | Primary energy source |
| Wind Source (DC Simulation) | Secondary energy source |
| ESP32 | Microcontroller with Wi-Fi |
| INA219 Sensors (3x) | Current & voltage measurement |
| 18650 Li-ion Battery (3S) | Energy storage |
| 3S BMS | Battery protection |
| Schottky Diodes | Source isolation |
| Capacitors (2200µF, 25V) | Voltage filtering |
| DC Motor (12V) | Load |
| Wires & PCB | Connections |

---

## 🔋 Circuit Configuration

### Solar Source
- Solar (+) → Capacitor → Diode → INA219 → DC Bus

### Wind Source
- DC Source (+) → Capacitor → Diode → INA219 → DC Bus

### Battery
- DC Bus → BMS (P+, P-)
- Battery → BMS (B+, B-, B1, B2)

### Load
- BMS P+ → INA219 → Motor → BMS P-

---

## 📡 ESP32 & Sensor Connections

### I2C Configuration
- SDA → GPIO 21  
- SCL → GPIO 22  
- VCC → 3.3V  
- GND → GND  

### INA219 Addresses

| Sensor | Address |
|--------|--------|
| Solar  | 0x40 |
| Wind   | 0x41 |
| Load   | 0x44 |

---

## ☁️ Cloud Integration (ThingSpeak)

- Data sent via Wi-Fi
- Parameters monitored:
  - Solar Voltage & Current
  - Wind Voltage & Current
  - Load Voltage & Current
  - Power Calculation

---

## 💻 Software

### Tools Used
- Arduino IDE
- ThingSpeak Cloud

### Features
- Real-time monitoring
- Data logging
- Power calculation
- Cloud visualization

---

## 📊 Output Example

---

## 🚀 Working Principle

- Solar and wind sources generate energy
- Output is filtered and isolated using capacitors and diodes
- Energy is combined into a common DC bus
- Battery stores excess energy via BMS
- Load is powered continuously
- ESP32 monitors and sends data to cloud

---

## ⚠️ Safety Considerations

- Use proper BMS for battery protection
- Ensure correct polarity connections
- Use Schottky diodes to prevent reverse current
- Maintain common ground across system
- Use appropriate voltage-rated capacitors

---

## 🔮 Future Enhancements

- MPPT (Maximum Power Point Tracking)
- Real wind turbine integration
- AI-based energy prediction
- Smart grid connectivity
- Mobile app monitoring

---

## 📁 Project Structure

---

## 🧠 Applications

- Smart EV Charging Stations
- Off-grid Power Systems
- Rural Electrification
- Renewable Energy Research

---

## 👨‍💻 Author

**Jaya Prasad P**  
Cloud & Embedded Systems Enthusiast  

---

## 📜 License

This project is for academic and educational purposes.