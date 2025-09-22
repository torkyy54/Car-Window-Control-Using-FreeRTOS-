# 🚗 Car Window Control System using FreeRTOS

This project implements an **automotive car window control system** on the **TM4C123GH6PM (Tiva C) microcontroller** using **FreeRTOS**.  
It demonstrates real-time multitasking, synchronization, and safety mechanisms for driver and passenger window operation.  

---

## 📌 Overview
- Developed a **real-time control system** for driver and passenger car windows.  
- Implemented **manual** and **automatic** up/down operations.  
- Added **safety features** such as:
  - **Jam protection**: reverses window direction if an obstacle is detected.  
  - **Passenger lock**: allows the driver to disable passenger controls.  
- Used **FreeRTOS tasks, queues, and semaphores** for concurrent operations.  
- Handled interrupts for **jam detection** and **passenger lock signals**.  

---

## 🔧 Features
- **Driver Control**
  - Manual and automatic window movement (up/down).  
- **Passenger Control**
  - Manual and automatic operation (enabled/disabled by driver).  
- **Safety**
  - Jam detection using external interrupt → window reverses to prevent injury/damage.  
  - Passenger lock via driver button.  
- **RTOS Integration**
  - Tasks for driver, passenger, queue management, lock, and jam handling.  
  - Binary semaphores for **lock** and **jam** events.  
  - Queue for **motor commands** (UP, DOWN, STOP).  
  - Mutex for shared resource protection.  

---

## ⚙️ Technical Details
- **Microcontroller**: TM4C123GH6PM (Tiva C Series).  
- **RTOS**: FreeRTOS.  
- **Concurrency**:
  - `Driver` Task → Handles driver input.  
  - `Passenger` Task → Handles passenger input.  
  - `Queue` Task → Manages motor commands.  
  - `LockPassenger` Task → Manages passenger lock state.  
  - `Jam` Task → Responds to jam detection.  
- **Synchronization**: Queues, Binary Semaphores, Mutex.  
- **Interrupts**:  
  - `PortEInterrupt()` for **Jam** and **Lock** detection.  
  - `Timer0` for delay and motor control timing.  

---

## ▶️ Usage
1. Clone the repository:  
   ```bash
   git clone https://github.com/torkyy54/Car-Window-Control-Using-FreeRTOS.git


## 🎥 Demo Video
[Watch Demo Video](https://drive.google.com/drive/folders/1Pq2fwDPlbYiIWwTqoSVLOLzVng2JxACB)
