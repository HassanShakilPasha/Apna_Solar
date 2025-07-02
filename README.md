# 🌞 ApnaSolar - Personalized Solar Solution System

Welcome to **ApnaSolar**, a powerful C++ console-based application designed to guide users in planning and estimating the ideal solar system for their household based on their energy usage, budget, and preferences. This tool helps streamline the process of selecting solar panels, inverters, battery types, and more, tailored to customer profiles.

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-brightgreen)
![Status](https://img.shields.io/badge/Status-Active-green)

---

## 🔍 Features

- 📋 **Customer Profile Management**  
  Create, update, and view detailed customer records including energy needs and personal data.

- 🔧 **Smart Solar System Recommendation**  
  Suggests solar panel sizes, inverters, and battery types based on house size and appliance usage.

- 🧮 **Accurate Cost Calculation**  
  Calculates cost for solar panels, inverters, batteries, frames, and labor.

- 📂 **Data Storage**  
  Automatically generates `.txt` files for each customer and a master backup log (`Master_file.txt` + `Records.csv`).

- 🏗️ **Scalable Architecture**  
  Modular functions for easy extension and maintenance.

---

## 🚀 Getting Started

### 🔧 Requirements

- A modern C++ compiler (e.g., GCC, Clang, MSVC)
- C++17 or later
- Terminal or command prompt

### 🛠️ Build and Run

1. Clone this repository:

   ```bash
   git clone https://github.com/yourusername/ApnaSolar.git
   cd ApnaSolar


# 🧑‍💻 Interactive Options
When you run the program, you’ll see the main menu:
MAIN MENU

1) Create New Profile
2) Update Profile
3) Delete Profile
4) View All Profiles
5) Exit

Each profile walks through a detailed setup that includes:

👤 Name, CNIC, Phone, Age

🏠 House size, number of rooms

⚡ Appliance-level energy estimation

☀️ Solar panel company and size selection

🔋 Battery type, number and size

💸 Final cost summary and output file

# 📁 Output Files
Individual customer record: CNIC.txt

Backup of all profiles: Master_file.txt

Tabular CSV summary: Records.csv

Profile tracking: ivalue.txt


# ✨ Acknowledgements
Developed by students of FAST-NUCES

Created to promote awareness and adoption of renewable solar energy

Built with ❤️ and lots of cin >> prompts


