
---

# 🌐 ESP32 Temperature Web Server

> **Simple Embedded C++ project** developed in the **Arduino IDE**. This application reads temperature data and serves a basic web interface using a **synchronous web server** to visualize history via tables and charts.

---

## 🖼️ Visuals

### Web Interface
![Project Simulation](visual/Demo.gif)
*Caption: The dashboard showing real-time updates and the temperature chart. (IT MAY TAKE 2 MINUTES TO LOAD)*

### Hardware Setup
![Hardware Configuration](visual/image.jpeg)
*Caption: The ESP32 connected to the sensor.*

---

## 🚀 Main Features

- **Synchronous Web Server:** A straightforward implementation that handles HTTP requests one by one.
- **Static File Hosting:** Serves the `index.html` file stored in the internal flash memory (**LittleFS**).
- **Frontend Visualization:** 
    - **DataTables:** For a searchable and paginated history of readings.
    - **Chart.js:** For a simple linear representation of temperature trends.
- **Polling Updates:** The client fetches new data from the `/data` endpoint every **10 seconds**.
- **JSON Data Exchange:** The backend provides sensor readings in a basic JSON format for easy parsing.

---

## 🧩 Project Logic

The system works by hosting a local website and providing a raw data endpoint that the browser calls periodically.

### Endpoint Structure
| Route | Content | Description |
|--------|------------|------------|
| `/` | `index.html` | The main UI served from the `data/` folder. |
| `/data` | JSON | A list of recent timestamps and temperature values. |

### Frontend Polling
The interface is not "pushed" from the server; instead, the browser asks for updates using a simple timer:
- **Interval:** 10,000ms (10 seconds).
- **Process:** `fetch("/data")` -> Parse JSON -> Update Table -> Update Chart.

---

## 🛠️ Tech Stack

- **Language:** C++ (Arduino Framework)
- **Frontend:** HTML, CSS, JavaScript (jQuery)
- **UI Libraries:** DataTables (v1.13.6), Chart.js
- **Hardware:** ESP32
- **Filesystem:** LittleFS

---

## ⚙️ Installation & Execution

Follow these steps to deploy the project to your ESP32:

1.  **Hardware & Libraries:**
    - Connect your temperature sensor to the ESP32.
    - In the Arduino IDE, ensure you have the necessary libraries installed (`WiFi`, `WebServer`,  `Adafruit BME280 ` (for sensor), `LittleFS`, etc).

2.  **Upload the Code:**
    - Connect the ESP32 to your PC via USB.
    - Fill in the code with the wifi network name and password.
    - Click the **Upload** button in the Arduino IDE to flash the firmware.

3.  **Initialize the Board:**
    - Once the upload is finished, press the physical **Reboot/Reset** button on the ESP32 to ensure the new code starts running.

4.  **Upload the Filesystem (LittleFS):**
    - Look for the local IP address assigned to your ESP32 (e.g., `192.168.1.XX`) and copy it.
    - **Important:** After copying the IP address displayed in the "Serial Monitor", it must be closed, otherwise the next command will give an error!.
    - Press `Ctrl + Shift + P` to open the command palette.
    - Search for and select the command: **"Upload LittleFS to Pico/ESP8266/ESP32"**.
    - A window will appear showing the progress of the upload. Close this window once it finishes.

5.  **Access the Interface:**
    - Paste IP address it into your web browser to view the monitor.

---