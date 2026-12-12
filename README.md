# Event Ticket Sales System

**CS212 – Data Structures**
Team 29 · Academic Year 2026 – 2027
Misr University for Science and Technology, College of Information Technology

---

## Repository layout

| Path | Contents |
| --- | --- |
| `Report/` | Full project documentation, as DOCX and PDF |
| `Screenshots/` | Screenshots of the running application |
| `Source_Code/` | `main.cpp`, the complete source code |
| `Tests/` | `TestCases.docx`, the documented test cases |
| `README.md` | This file |

---

## 1. Requirements

- A C++ compiler that supports C++11 or newer (g++ 7+, MinGW, MSVC, Code::Blocks or Visual Studio).
- No external libraries, no third-party packages and no database. Everything is implemented manually in a single source file.

## 2. Setup

1. Install a C++ compiler if you do not already have one.
2. Download or clone this repository to a local folder.
3. Open a terminal (Command Prompt or PowerShell on Windows) in the `Source_Code` folder.

## 3. Compile

Windows (MinGW / g++):

```
g++ -std=c++11 main.cpp -o ticket.exe
```

Linux / macOS:

```
g++ -std=c++11 main.cpp -o ticket
```

Using an IDE (Code::Blocks, Visual Studio, Dev-C++): open `main.cpp`, then choose Build (or press F9 / Ctrl+F5).

If the source file has a different name in your copy, replace `main.cpp` above with the actual file name.

## 4. Run

Windows:

```
ticket.exe
```

Linux / macOS:

```
./ticket
```

## 5. How to use the application

The application is menu driven. Type the number of the option and press Enter. Invalid choices and invalid data are rejected and the menu is shown again.

| # | Option | What it does |
| --- | --- | --- |
| 1 | Add event | Create a new event with a name, type, date, time, price and number of seats |
| 2 | Delete event | Remove an event. Refused if the event still has active or voided tickets |
| 3 | Search event and show seats | Show every seat and the available ones |
| 4 | Show all events | List all events with their details |
| 5 | Add customer to queue | Add a customer to the waiting queue |
| 6 | Show front customer | Show who is first in the queue |
| 7 | Show waiting customers | List the whole waiting queue |
| 8 | Sell ticket to next customer | Sell a ticket to the customer at the front of the queue, then remove them |
| 9 | Remove front customer | Remove the first customer without selling |
| 10 | Search ticket by ID | Look a ticket up in the binary search tree |
| 11 | Change ticket seat | Move a ticket to another free seat |
| 12 | Show tickets (Inorder) | List tickets sorted by ticket ID |
| 13 | Show tickets (Preorder) | List tickets in preorder |
| 14 | Void ticket | Cancel a ticket and push it onto the stack |
| 15 | Restore last voided ticket | Re-activate the last voided ticket |
| 16 | Show last voided ticket | Peek at the top of the stack |
| 17 | Show all voided tickets | List every voided ticket on the stack |
| 18 | Show counts | Events, waiting customers, active tickets, voided tickets |
| 19 | Sort events by price | Bubble sort on the events linked list |
| 20 | Update event details | Edit the name, type, date, time or price of an existing event |
| 0 | Exit | Close the program |

## 6. Data structures used

| Structure | Where it is used |
| --- | --- |
| Singly linked list | Events, and the seats inside each event |
| Queue (linked) | The waiting list of customers, first in first out |
| Binary search tree | Active tickets, keyed by ticket ID |
| Stack (array) | Voided tickets, so the last one can be restored |

Sorting algorithm: Bubble Sort, used to sort events by price.
Searching algorithm: binary search in the BST for tickets, and linear search for events by ID.

## 7. Notes and limitations

- The stack of voided tickets holds a maximum of 100 tickets.
- Data is kept in memory only; it is not saved to a file, so everything is lost when the program exits.
- Event IDs and ticket IDs must be unique positive integers.
