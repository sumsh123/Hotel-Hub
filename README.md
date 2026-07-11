# Hotel Hub - Hotel Booking Management System

Hotel Hub is a desktop-based hotel management application built using C++ and wxWidgets. 
The system provides a graphical interface for managing hotel bookings, searching hotels, comparing prices, handling reviews, upgrading rooms, extending stays, and managing a gift shop.

The project demonstrates object-oriented programming, GUI development, file handling, data structures, and event-driven programming in C++.

---

## Features

## Hotel Booking System

- Browse available hotels
- Select hotels based on city
- Choose room types:
  - Standard
  - Deluxe
  - Luxury
- Select additional facilities:
  - WiFi
  - Breakfast
  - Pool
  - Gym
  - Spa
  - Bakery
- Automatic bill calculation
- 5% tax calculation
- Booking confirmation with invoice generation

---

## Hotel Management

- Add new hotels
- Store hotel information:
  - Hotel name
  - City
  - Room prices
  - Available facilities
  - Contact information

---

## Booking Management

- Search bookings using booking ID
- Cancel bookings
- Upgrade room types
- Extend hotel stays
- Check room availability based on dates
- Automatically update booking costs

---

## Hotel Comparison

- Compare two hotels
- Compare prices by room category:
  - Standard
  - Deluxe
  - Luxury
- Displays the cheaper option

---

## Review System

- Add hotel reviews
- View reviews for individual hotels
- Store reviews permanently using file handling

---

## Gift Shop

- Browse hotel souvenirs
- Search gift items
- Select multiple items
- Calculate total bill

Available items include:
- Keychains
- Mugs
- Perfumes
- Souvenir boxes
- Travel accessories
- Gift sets

---

## User Interface

Built with wxWidgets featuring:

- Custom themed GUI
- Dark modern interface
- Interactive buttons
- Hover effects
- Multiple application windows
- Forms and dialogs

---

## Technologies Used

- C++ Programming Language
- wxWidgets GUI Framework
- Standard C++ Libraries:
  - fstream
  - string
  - iostream

Concepts implemented:

- Object-Oriented Programming
- Classes and Objects
- Structures
- Arrays
- File Handling
- Event-driven Programming
- Lambda Functions
- GUI Development
- Data Persistence

---

## Project Structure

```
HotelHub/
│
├── main.cpp              # Main source code
├── hotels.txt            # Stored hotel information
├── bookings.txt          # Stored booking records
├── reviews.txt           # Stored customer reviews
└── README.md             # Project documentation
```

---

## How to Run

### Requirements

Install:

- C++ compiler (GCC/MinGW/MSVC)
- wxWidgets library

---

### Compile

Example using g++:

```bash
g++ main.cpp `wx-config --cxxflags --libs` -o HotelHub
```

---

### Run

Linux/macOS:

```bash
./HotelHub
```

Windows:

```bash
HotelHub.exe
```

---

## Application Flow

```
Welcome Screen
       |
       v
Hotel Hub Dashboard
       |
       +-- Add Hotel
       |
       +-- Book Hotel
       |
       +-- Search Booking
       |
       +-- Reviews
       |
       +-- Gift Shop
       |
       +-- Compare Hotels
       |
       +-- Manage Booking
            |
            +-- Upgrade Room
            +-- Extend Stay
            +-- Cancel Booking
```

---

## Data Storage

Hotel Hub uses text files for persistent storage:

### hotels.txt
Stores:
- Hotel details
- Prices
- Facilities

### bookings.txt
Stores:
- Guest information
- Booking dates
- Room type
- Facilities
- Invoice details

### reviews.txt
Stores:
- Hotel reviews
- Customer feedback

---

## Future Improvements

- Database integration using SQL
- Online payment system
- User accounts and authentication
- Real-time room availability
- Hotel images and maps
- Admin dashboard
- Cloud-based booking system

---

## Learning Outcomes

Through this project, I practiced:

- Developing a complete GUI application in C++
- Applying object-oriented programming principles
- Designing event-driven applications
- Managing application data using files
- Creating reusable components
- Building real-world software workflows

---

## Author

Your Name
