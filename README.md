# Pet Health Tracking System (C++)

A structured, console-based C++ application for managing pet health records, including **weight**, **vaccine history**, and **disease status**, with **persistent storage** across application restarts.

---

## Features

- Add multiple pets
- View detailed health information for all pets
- Update pet weight
- Update disease status
- Add vaccine records with date
- Automatic data persistence using file storage
- Data is loaded on startup and saved on exit

---

## Project Structure

├── Pet.h # Pet class declaration
├── Pet.cpp # Pet class implementation and serialization logic
├── main.cpp # Menu-driven application logic
└── pets.db # Persistent data file (auto-generated)


---

## Persistence Design

- Uses a plain text file (`pets.db`) for storage
- The first line stores the number of pets
- Each pet is serialized sequentially with its attributes
- No third-party libraries required
- Human-readable and easy to debug

---

## Build Instructions

### Requirements
- C++11 or newer
- GCC, Clang, or MSVC

### Compile
```bash
g++ main.cpp Pet.cpp -o pet_health
```

## RUN
```
./pet_health
```

### Usage

On launch, the following menu is displayed:

1. Add Pet
2. View All Pets
3. Update Pet
4. Exit


All modifications are saved automatically when exiting the application.

### Design Principles

- Object-oriented design
- Encapsulation and const-correctness
- Clear separation of responsibilities
- Minimal and readable codebase
- Easily extensible for future enhancements

### License

This project is provided for educational and personal use.
No warranty is expressed or implied.
