# c-project-26011cseai0117# Shopping Cart Discount & Billing System

**Student Roll Number:** `26011CSEAI0117`  
**Course:** C Programming Language  
**Repository:** [c-project-26011CSEAI0117]

## Project Overview
This C program is a command-line **Shopping Cart Discount & Billing System**. It allows a user to enter up to 30 items with their individual prices and discount percentages, optionally update an item's price or discount, apply a promotional coupon code, and generate a complete itemized bill summary.

### Features
- **Item Entry & Validation:** Supports up to 30 items. Prevents negative prices and clamps discount percentages between `0%` and `100%`.
- **Optional Price/Discount Updater:** Lets users modify any entered item's price or discount before billing.
- **Itemized Summary:** Displays original price, discount percentage, and discounted price for each item in a formatted table.
- **Price Extremes:** Automatically identifies the most expensive and least expensive items (after item-level discounts).
- **Coupon System:** Supports 5 valid coupon codes for extra savings on top of item discounts:
  - `SAVE10` (10% off)
  - `FIRST20` (20% off)
  - `WELCOME5` (5% off)
  - `VIP15` (15% off)
  - `STUDENT10` (10% off)
- **Final Bill Summary:** Shows Original Total, Total After Item Discounts, Coupon Savings, Total Savings, and Final Price.

---

## How to Compile and Run

### Prerequisites
- A C compiler such as **GCC** (MinGW on Windows, or GCC/Clang on Linux/macOS).

### Compile
Open a terminal in the project folder and run:
```bash
gcc discount_billing.c -o discount_billing
