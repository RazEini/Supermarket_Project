# Supermarket Management System (C)

A modular console-based Supermarket Management System written in **C**.\
This repository serves as the clean, ongoing codebase for the course assignment, structured to easily support upcoming extensions (including **Parts 3 and 4**).

---

## Features

* **Store Management**: Initialize and display supermarket details, inventory, and registered customers.
* **Product Inventory**:
  * Add new products with automatically generated, unique 7-character barcodes (e.g., `SH12345`, `FZ54321`, `FR67890`, `FV11223`).
  * Support for four product categories: **Shelf (`SH`)**, **Frozen (`FZ`)**, **Fridge (`FR`)**, and **Fruit/Vegetable (`FV`)**.
  * Restock existing products by barcode with overflow protection.
  * Filter and display products by category.
  * Expiration date validation (`DDMMYYYY`, years `2026–2040`).
* **Customer Management**:
  * Register customers with unique 9-digit IDs.
  * Automatic normalization and validation of first and last names (English letters only).
* **Shopping & Cart System**:
  * Interactive shopping session with real-time stock deduction.
  * View a customer's shopping cart and total bill.
  * Pay (finalize purchase) or cancel (automatically restore inventory stock).
  * Automatic prompt to resolve pending carts on program exit.
* **Memory & Input Safety**:
  * Dynamic memory allocation with proper cleanup (`freeMarket`, `freeProducts`, `freeCustomers`, `freeShoppingCart`).
  * Safe input handling helpers in `General.c` to prevent buffer overflows and invalid parsing.

---

## Project Structure

```text
Supermarket_Project/
├── main.c / main.h                 # Program entry point & menu enum
├── Supermarket.c / Supermarket.h   # Core store logic, menu loop, and flow control
├── Customer.c / Customer.h         # Customer struct, ID/name validation, and memory management
├── Product.c / Product.h           # Product struct, barcode validation, and category helpers
├── Date.c / Date.h                 # Date struct, parsing, and validation (2026–2040)
├── ShoppingCart.c / ShoppingCart.h # Dynamic shopping cart operations
├── ShoppingItem.c / ShoppingItem.h # Individual cart item creation and printing
├── General.c / General.h           # Safe input reading and string utilities
├── Makefile                        # Build configuration for GCC (Linux / WSL)
├── Supermarket.sln                 # Visual Studio solution file
├── Supermarket.vcxproj             # Visual Studio project file
└── .gitignore                      # Git ignore rules for VS and GCC build artifacts
```

---

## Getting Started

### Option 1: Visual Studio (Windows)

1. Open `Supermarket.sln` in Visual Studio.
2. Build the solution (`Ctrl + Shift + B`).
3. Run the project (`Ctrl + F5`).

### Option 2: Linux / WSL (GCC & Makefile)

1. Compile the project:

   ```bash
   make
   ```
2. Run the executable:

   ```bash
   ./supermarket
   ```
3. Clean build artifacts:

   ```bash
   make clean
   ```

---

## Interactive Menu

| Option | Action |
| :---: | :--- |
| `1` | Show store details, all products, and all customers |
| `2` | Add a new product or restock an existing one |
| `3` | Register a new customer |
| `4` | Start a shopping session for a registered customer |
| `5` | Print a customer's shopping cart |
| `6` | Pay for or cancel a customer's shopping cart |
| `7` | Display products filtered by type |
| `8` | Exit (prompts to resolve any pending carts) |

---

## Roadmap

* \[x\] **Part 2 (Current):** Core supermarket system, dynamic arrays, input validation, and shopping cart management.
* \[ \] **Part 3:** *Upcoming assignment requirements.*
* \[ \] **Part 4:** *Upcoming assignment requirements.*

---

## Git Workflow Tips

To keep each assignment part clean and organized:

```bash
# Start working on Part 3 in a new branch
git checkout -b part-3

# Commit your changes as you progress
git add .
git commit -m "Implement Part 3 features"
git push -u origin part-3
```