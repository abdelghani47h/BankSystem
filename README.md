# C++ Bank Management System

A simple **Command-Line Bank System** written in C++ to manage clients.  
This system allows users to **add, delete, update, find, and list clients**.  
All input/output is **centered on the console** for better readability, and colors are used to highlight different sections.

---

## Features

- **Add New Clients**  
  Add clients with account number, PIN code, name, phone, and account balance.  
  The system prevents duplicate account numbers.

- **Delete Clients**  
  Delete a client by account number with confirmation.  
  Deleted clients are removed from the storage file permanently.

- **Update Client Info**  
  Update a client’s PIN, name, phone, and balance.  
  Displays current client info before editing for confirmation.

- **Find Clients**  
  Search for a client by account number.  
  Displays client information in a **formatted card**.

- **List All Clients**  
  Show all clients in a **well-formatted table**.  
  Columns include Account Number, PIN, Name, Phone, and Balance.

- **Centered Input and Output**  
  All text and user input prompts are centered in the console for better UX.

- **Colorful Console**  
  Uses Windows console colors for titles, messages, and headers:
  - **Cyan** for titles and headers
  - **Green** for table headers
  - **Yellow** for success messages
  - **Red** for errors or warnings

---

## Client Data Format
AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance


> `#//#` is the delimiter used to separate fields.  
> Each line represents a single client.

---

## How to Run

1. Clone or download the repository.
2. Make sure you have a C++ compiler installed (e.g., **Visual Studio**, **Code::Blocks**, **g++**).
3. Open the project in your IDE or terminal.
4. Compile `main.cpp` and run the executable.
5. Use the **Main Menu** to navigate the system.

---

## Notes

- The system is designed for **Windows console** because it uses `SetConsoleTextAttribute()` for colors.
- All inputs are validated to prevent errors.
- Account numbers must be **unique**.
- Deleted clients are permanently removed from `Clients.txt`.
- Future updates can include **sorting, searching by name, and exporting data**.


Clients are stored in `Clients.txt` in the following format:

