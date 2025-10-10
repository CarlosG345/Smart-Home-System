# Smart Home System

## Overview  
This project was developed as part of the **Advanced Programming** module at **Sheffield Hallam University**.  
It consists of a **Smart Home System** implemented in **C++**, designed to manage and interact with multiple smart devices through a **command-line interface (CLI)**.  
The system applies advanced **object-oriented programming (OOP)** principles, focusing on flexibility, scalability, and maintainable design.

---

## Purpose  
The goal of this project is to demonstrate a solid understanding of OOP concepts, modular architecture, encapsulation, inheritance, polymorphism, and memory management in C++.  
It also incorporates design patterns such as the **Factory Pattern** to dynamically create devices based on user input.

---

## Supported Devices  
The system supports the following smart devices and their respective features:

| Device | Features |
|---------|-----------|
| **Light** | On/Off, brightness adjustment, sleep timer |
| **Speaker** | On/Off, volume control, Play/Pause one-click action |
| **Heating Thermostat** | On/Off, schedule management, Boost mode |
| **Socket / Plug** | On/Off, scheduling, sleep timer, live & historic energy usage |
| **Temperature & Humidity Sensor** | Live and historic readings |
| **Radiator Valve** | On/Off, current temperature, scheduling |

---

## System Features  
- Interactive command-line interface (CLI)  
- Load and save devices automatically from/to a single file  
- Add, delete, update, and manage devices  
- Sort devices by name or type  
- One-click actions triggered by typing the device name  
- Individual device management submenus  
- Robust user input validation  
- Use of inheritance, polymorphism, and function overloading  
- Implementation of the **Factory Pattern** for dynamic object creation  

---

## 🧠 Key OOP Concepts  
- **Encapsulation & Abstraction:** Controlled attribute access via getters and setters  
- **Inheritance & Polymorphism:** Hierarchical structure with virtual methods  
- **Dynamic Memory Management:** Proper allocation and deallocation of resources  
- **Factory Pattern:** Efficient device instantiation based on type  
- **Persistence:** Data loading and saving to a single file for consistency  

---

## How to Run  
1. Open the project in **Visual Studio 2022**.  
2. Build the solution (`Ctrl + Shift + B`).  
3. Run the program (`Ctrl + F5`).  

If a `devices.txt` file exists, the system will load devices automatically.  
Upon exiting, all modifications will be saved back to the same file.

---

## Technologies Used  
- **Language:** C++  
- **IDE:** Visual Studio 2022  
- **Paradigm:** Object-Oriented Programming (OOP)  

---

## Author  
**Carlos Eduardo Guimaraes Escalante**  
Sheffield Hallam University – *Advanced Programming Module*  
(Developed as part of the 2024–2025 academic year coursework.)

