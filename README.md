Airline Seating Reservation System
Problem Statement
Build a reservation system for Colossus Airlines. The plane has 24 seats and makes two flights daily (outbound and inbound). The program should allow users to:

View empty seats
Assign seats to passengers
Delete seat assignments
View assigned seats alphabetically

Solution Description
The program uses:

A Seat structure to store seat number, assignment status, and passenger name
Two arrays (one for outbound, one for inbound flight)
A two-level menu system for navigation
Functions for each operation (assign, delete, display seats)

The program starts with all 24 seats empty for both flights. Users select a flight, then perform operations like assigning seats or viewing availability.
Pros and Cons
Pros

Easy to use with clear menus
Validates all user inputs
Can abort operations safely
Sorts passengers alphabetically
Handles both flights separately

Cons

Only works for 24 seats (not flexible)
Data is lost when program closes
No file saving
Can't search by passenger name
No advanced features (seat types, contact info)
