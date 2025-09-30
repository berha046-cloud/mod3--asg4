#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SEAT_CAPACITY 24
#define MAX_NAME_LENGTH 50

// Structure to represent a seat
typedef struct {
    int seat_id;
    int is_assigned;  // 0 = empty, 1 = assigned
    char last_name[MAX_NAME_LENGTH];
    char first_name[MAX_NAME_LENGTH];
} Seat;

// Global arrays for outbound and inbound flights
Seat outbound_flight[SEAT_CAPACITY];
Seat inbound_flight[SEAT_CAPACITY];

// Function prototypes
void initialize_flights();
void show_main_menu();
void show_flight_menu();
int get_choice();
void handle_flight_operations(Seat* flight, const char* flight_name);
void show_empty_seats_count(Seat* flight);
void show_empty_seats_list(Seat* flight);
void show_alphabetical_list(Seat* flight);
void assign_seat(Seat* flight);
void delete_assignment(Seat* flight);
void clear_input_buffer();
int compare_by_name(const void* a, const void* b);
void print_seat_info(const Seat* seat);

int main() {
    char main_choice;
    
    // Initialize both flights
    initialize_flights();
    
    printf("=== Welcome to Colossus Airlines Reservation System ===\n\n");
    
    while (1) {
        show_main_menu();
        main_choice = get_choice();
        
        switch (main_choice) {
            case 'a':
            case 'A':
                handle_flight_operations(outbound_flight, "Outbound");
                break;
            case 'b':
            case 'B':
                handle_flight_operations(inbound_flight, "Inbound");
                break;
            case 'c':
            case 'C':
                printf("Thank you for using Colossus Airlines Reservation System!\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a, b, or c.\n\n");
        }
    }
    
    return 0;
}

void initialize_flights() {
    // Initialize outbound flight
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        outbound_flight[i].seat_id = i + 1;
        outbound_flight[i].is_assigned = 0;
        strcpy(outbound_flight[i].last_name, "");
        strcpy(outbound_flight[i].first_name, "");
    }
    
    // Initialize inbound flight
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        inbound_flight[i].seat_id = i + 1;
        inbound_flight[i].is_assigned = 0;
        strcpy(inbound_flight[i].last_name, "");
        strcpy(inbound_flight[i].first_name, "");
    }
}

void show_main_menu() {
    printf("=== MAIN MENU ===\n");
    printf("To choose a function, enter its letter label:\n");
    printf("a) Outbound Flight\n");
    printf("b) Inbound Flight\n");
    printf("c) Quit\n");
    printf("Your choice: ");
}

void show_flight_menu() {
    printf("\n=== FLIGHT MENU ===\n");
    printf("a) Show number of empty seats\n");
    printf("b) Show list of empty seats\n");
    printf("c) Show alphabetical list of seats\n");
    printf("d) Assign a customer to a seat\n");
    printf("e) Delete a seat assignment\n");
    printf("f) Return to Main menu\n");
    printf("Your choice: ");
}

int get_choice() {
    char choice;
    scanf(" %c", &choice);
    clear_input_buffer();
    return choice;
}

void handle_flight_operations(Seat* flight, const char* flight_name) {
    char flight_choice;
    
    while (1) {
        printf("\n=== %s Flight Operations ===\n", flight_name);
        show_flight_menu();
        flight_choice = get_choice();
        
        switch (flight_choice) {
            case 'a':
            case 'A':
                show_empty_seats_count(flight);
                break;
            case 'b':
            case 'B':
                show_empty_seats_list(flight);
                break;
            case 'c':
            case 'C':
                show_alphabetical_list(flight);
                break;
            case 'd':
            case 'D':
                assign_seat(flight);
                break;
            case 'e':
            case 'E':
                delete_assignment(flight);
                break;
            case 'f':
            case 'F':
                printf("Returning to main menu...\n\n");
                return;
            default:
                printf("Invalid choice. Please enter a, b, c, d, e, or f.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
}

void show_empty_seats_count(Seat* flight) {
    int empty_count = 0;
    
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        if (!flight[i].is_assigned) {
            empty_count++;
        }
    }
    
    printf("\nNumber of empty seats: %d out of %d\n", empty_count, SEAT_CAPACITY);
}

void show_empty_seats_list(Seat* flight) {
    int empty_count = 0;
    
    printf("\nEmpty seats: ");
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        if (!flight[i].is_assigned) {
            printf("%d ", flight[i].seat_id);
            empty_count++;
        }
    }
    
    if (empty_count == 0) {
        printf("No empty seats available.");
    }
    printf("\n");
}

void show_alphabetical_list(Seat* flight) {
    // Create a temporary array of assigned seats for sorting
    Seat assigned_seats[SEAT_CAPACITY];
    int assigned_count = 0;
    
    // Copy assigned seats to temporary array
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        if (flight[i].is_assigned) {
            assigned_seats[assigned_count] = flight[i];
            assigned_count++;
        }
    }
    
    if (assigned_count == 0) {
        printf("\nNo seats are currently assigned.\n");
        return;
    }
    
    // Sort the assigned seats alphabetically by last name, then first name
    qsort(assigned_seats, assigned_count, sizeof(Seat), compare_by_name);
    
    printf("\nAlphabetical list of assigned seats:\n");
    printf("Seat ID | Passenger Name\n");
    printf("--------|---------------\n");
    
    for (int i = 0; i < assigned_count; i++) {
        printf("   %2d   | %s, %s\n", 
               assigned_seats[i].seat_id,
               assigned_seats[i].last_name,
               assigned_seats[i].first_name);
    }
}

void assign_seat(Seat* flight) {
    int seat_number;
    char first_name[MAX_NAME_LENGTH];
    char last_name[MAX_NAME_LENGTH];
    char confirm;
    
    printf("\n=== Seat Assignment ===\n");
    
    // Show available seats first
    show_empty_seats_list(flight);
    
    printf("\nEnter seat number (1-%d) or 0 to abort: ", SEAT_CAPACITY);
    scanf("%d", &seat_number);
    clear_input_buffer();
    
    // Check if user wants to abort
    if (seat_number == 0) {
        printf("Seat assignment aborted.\n");
        return;
    }
    
    // Validate seat number
    if (seat_number < 1 || seat_number > SEAT_CAPACITY) {
        printf("Invalid seat number. Please enter a number between 1 and %d.\n", SEAT_CAPACITY);
        return;
    }
    
    // Check if seat is already assigned
    if (flight[seat_number - 1].is_assigned) {
        printf("Seat %d is already assigned to %s, %s.\n", 
               seat_number,
               flight[seat_number - 1].last_name,
               flight[seat_number - 1].first_name);
        return;
    }
    
    // Get passenger information
    printf("Enter passenger's first name (or 'abort' to cancel): ");
    fgets(first_name, sizeof(first_name), stdin);
    first_name[strcspn(first_name, "\n")] = 0;  // Remove newline
    
    if (strcasecmp(first_name, "abort") == 0) {
        printf("Seat assignment aborted.\n");
        return;
    }
    
    printf("Enter passenger's last name: ");
    fgets(last_name, sizeof(last_name), stdin);
    last_name[strcspn(last_name, "\n")] = 0;  // Remove newline
    
    // Confirm assignment
    printf("\nConfirm assignment:\n");
    printf("Seat: %d\n", seat_number);
    printf("Passenger: %s %s\n", first_name, last_name);
    printf("Confirm? (y/n): ");
    scanf(" %c", &confirm);
    clear_input_buffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        // Assign the seat
        flight[seat_number - 1].is_assigned = 1;
        strcpy(flight[seat_number - 1].first_name, first_name);
        strcpy(flight[seat_number - 1].last_name, last_name);
        
        printf("Seat %d successfully assigned to %s %s.\n", 
               seat_number, first_name, last_name);
    } else {
        printf("Seat assignment cancelled.\n");
    }
}

void delete_assignment(Seat* flight) {
    int seat_number;
    char confirm;
    
    printf("\n=== Delete Seat Assignment ===\n");
    
    // Show assigned seats
    printf("Currently assigned seats:\n");
    int has_assignments = 0;
    for (int i = 0; i < SEAT_CAPACITY; i++) {
        if (flight[i].is_assigned) {
            printf("Seat %d: %s, %s\n", 
                   flight[i].seat_id,
                   flight[i].last_name,
                   flight[i].first_name);
            has_assignments = 1;
        }
    }
    
    if (!has_assignments) {
        printf("No seats are currently assigned.\n");
        return;
    }
    
    printf("\nEnter seat number to delete (1-%d) or 0 to abort: ", SEAT_CAPACITY);
    scanf("%d", &seat_number);
    clear_input_buffer();
    
    // Check if user wants to abort
    if (seat_number == 0) {
        printf("Delete operation aborted.\n");
        return;
    }
    
    // Validate seat number
    if (seat_number < 1 || seat_number > SEAT_CAPACITY) {
        printf("Invalid seat number. Please enter a number between 1 and %d.\n", SEAT_CAPACITY);
        return;
    }
    
    // Check if seat is assigned
    if (!flight[seat_number - 1].is_assigned) {
        printf("Seat %d is not currently assigned.\n", seat_number);
        return;
    }
    
    // Confirm deletion
    printf("\nConfirm deletion:\n");
    printf("Seat: %d\n", seat_number);
    printf("Current passenger: %s %s\n", 
           flight[seat_number - 1].first_name,
           flight[seat_number - 1].last_name);
    printf("Delete this assignment? (y/n): ");
    scanf(" %c", &confirm);
    clear_input_buffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        // Delete the assignment
        flight[seat_number - 1].is_assigned = 0;
        strcpy(flight[seat_number - 1].first_name, "");
        strcpy(flight[seat_number - 1].last_name, "");
        
        printf("Seat %d assignment successfully deleted.\n", seat_number);
    } else {
        printf("Delete operation cancelled.\n");
    }
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int compare_by_name(const void* a, const void* b) {
    const Seat* seat_a = (const Seat*)a;
    const Seat* seat_b = (const Seat*)b;
    
    // First compare by last name
    int last_name_cmp = strcmp(seat_a->last_name, seat_b->last_name);
    if (last_name_cmp != 0) {
        return last_name_cmp;
    }
    
    // If last names are the same, compare by first name
    return strcmp(seat_a->first_name, seat_b->first_name);
}

void print_seat_info(const Seat* seat) {
    if (seat->is_assigned) {
        printf("Seat %d: %s, %s\n", 
               seat->seat_id, 
               seat->last_name, 
               seat->first_name);
    } else {
        printf("Seat %d: Empty\n", seat->seat_id);
    }
}