# MERO WALLET

A console-based digital wallet system written in **C** for a **CS 101** semester project. It supports user registration and login, PIN entry masking on Windows consoles, fund deposits, peer-to-peer transfers, transaction history logging, and an admin dashboard for managing users and viewing logs.

## Features

* **User Registration & Authentication**
  * Registers new accounts using a unique 10-digit numeric phone number, full name (supports spaces), and a numeric PIN.
  * Prevents duplicate account creation for already registered phone numbers.
  * Logs in existing users by matching phone number and PIN.
  * Masks PIN entry with `*` characters and supports backspace editing via `getch()`.
* **User Dashboard**
  * Displays current account name and balance (`Rs.`).
  * **View Detail:** Shows profile details (`Full Name`, `Phone Number`, `Balance`) and filters `transactions.txt` to display deposits, sent transfers, and received transfers for the logged-in user.
  * **Transfer Amount:** Validates receiver phone number, transfer amount (must be greater than `0` and within current balance), and PIN confirmation before updating sender and receiver balances.
  * **Deposit:** Adds funds (`Rs.`) to the logged-in user's account up to a maximum limit of `Rs. 1,000,000` per deposit.
* **Admin Dashboard**
  * Authenticates using hardcoded admin credentials (`ADMIN_PHONE` and `ADMIN_PIN`).
  * **View User Detail:** Lists all registered users (`S.N.`, `Full Name`, `Phone Number`, `Balance`) and total user count.
  * **View User Transaction:** Searches `transactions.txt` for all records where a specified phone number appears as sender or recipient.
  * **Delete User:** Removes a user account from memory and rewrites `users.txt` after confirmation.
* **File Persistence**
  * Loads user accounts from `users.txt` at startup and rewrites `users.txt` whenever accounts are created, updated, or deleted.
  * Appends every deposit and transfer to `transactions.txt`.

## Project Structure & Data Files

* `main.c` *(or your source filename)* — Complete C implementation including menus, file I/O, input validation, user actions, and admin actions.
* `users.txt` — Auto-generated CSV-style text file storing user records in the format:
  ```text
  phone,pin,name,balance
