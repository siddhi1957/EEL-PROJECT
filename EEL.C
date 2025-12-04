#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

// Structure to store appointment details
struct Appointment {
    int day;
    int month;
    int year;
    int hour;
    int minute;
    char description[100];
};

// Global array to store appointments
struct Appointment appointments[MAX_APPOINTMENTS];
int appointmentCount = 0;

// Function prototypes
void displayMenu();
void displayCalendar(int month, int year);
int isLeapYear(int year);
int getDaysInMonth(int month, int year);
int getStartDay(int month, int year);
void addAppointment();
void viewAppointments();
void viewTodayAppointments();
void deleteAppointment();
void saveAppointments();
void loadAppointments();
void getCurrentDate(int *day, int *month, int *year);

int main() {
    int choice;
    int month, year;
    int currentDay, currentMonth, currentYear;
   
    // Load existing appointments from file
    loadAppointments();
   
    // Get current date
    getCurrentDate(&currentDay, &currentMonth, &currentYear);
   
    printf("\n========================================\n");
    printf("   DEPARTMENT CALENDAR SYSTEM\n");
    printf("========================================\n");
   
    // Display today's reminders on startup
    printf("\n--- TODAY'S REMINDERS ---\n");
    viewTodayAppointments();
   
    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
       
        switch(choice) {
            case 1:
                printf("\nEnter month (1-12): ");
                scanf("%d", &month);
                printf("Enter year: ");
                scanf("%d", &year);
                if(month >= 1 && month <= 12 && year > 0) {
                    displayCalendar(month, year);
                } else {
                    printf("\nInvalid month or year!\n");
                }
                break;
               
            case 2:
                displayCalendar(currentMonth, currentYear);
                break;
               
            case 3:
                addAppointment();
                break;
               
            case 4:
                viewAppointments();
                break;
               
            case 5:
                viewTodayAppointments();
                break;
               
            case 6:
                deleteAppointment();
                break;
               
            case 7:
                saveAppointments();
                printf("\nThank you for using Department Calendar!\n");
                printf("========================================\n\n");
                exit(0);
               
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
   
    return 0;
}

// Display main menu
void displayMenu() {
    printf("\n========================================\n");
    printf("              MAIN MENU\n");
    printf("========================================\n");
    printf("1. Display Calendar (Custom Month/Year)\n");
    printf("2. Display Current Month Calendar\n");
    printf("3. Add Appointment\n");
    printf("4. View All Appointments\n");
    printf("5. View Today's Appointments (Reminders)\n");
    printf("6. Delete Appointment\n");
    printf("7. Exit\n");
    printf("========================================\n");
}

// Check if a year is a leap year
int isLeapYear(int year) {
    if(year % 400 == 0) return 1;
    if(year % 100 == 0) return 0;
    if(year % 4 == 0) return 1;
    return 0;
}

// Get number of days in a month
int getDaysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
   
    if(month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

// Calculate the starting day of the week for a month
// Uses Zeller's Congruence algorithm
int getStartDay(int month, int year) {
    int day = 1;
    int m = month;
    int y = year;
   
    if(m < 3) {
        m += 12;
        y -= 1;
    }
   
    int k = y % 100;
    int j = y / 100;
   
    int h = (day + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 - 2 * j) % 7;
   
    // Convert to Sunday = 0, Monday = 1, etc.
    int startDay = (h + 6) % 7;
   
    return startDay;
}

// Display calendar for a given month and year
void displayCalendar(int month, int year) {
    char *months[] = {"", "January", "February", "March", "April", "May", "June",
                      "July", "August", "September", "October", "November", "December"};
   
    int daysInMonth = getDaysInMonth(month, year);
    int startDay = getStartDay(month, year);
   
    printf("\n========================================\n");
    printf("        %s %d\n", months[month], year);
    printf("========================================\n");
    printf(" Sun Mon Tue Wed Thu Fri Sat\n");
    printf("----------------------------------------\n");
   
    // Print leading spaces
    for(int i = 0; i < startDay; i++) {
        printf("    ");
    }
   
    // Print days
    for(int day = 1; day <= daysInMonth; day++) {
        printf("%4d", day);
       
        if((day + startDay) % 7 == 0) {
            printf("\n");
        }
    }
   
    printf("\n========================================\n");
}

// Get current date from system
void getCurrentDate(int *day, int *month, int *year) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
   
    *day = tm.tm_mday;
    *month = tm.tm_mon + 1;
    *year = tm.tm_year + 1900;
}

// Add a new appointment
void addAppointment() {
    if(appointmentCount >= MAX_APPOINTMENTS) {
        printf("\nAppointment list is full!\n");
        return;
    }
   
    struct Appointment newApp;
   
    printf("\n--- ADD NEW APPOINTMENT ---\n");
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &newApp.day, &newApp.month, &newApp.year);
   
    // Basic validation
    if(newApp.month < 1 || newApp.month > 12 ||
       newApp.day < 1 || newApp.day > getDaysInMonth(newApp.month, newApp.year)) {
        printf("\nInvalid date!\n");
        return;
    }
   
    printf("Enter time (HH MM in 24-hour format): ");
    scanf("%d %d", &newApp.hour, &newApp.minute);
   
    if(newApp.hour < 0 || newApp.hour > 23 || newApp.minute < 0 || newApp.minute > 59) {
        printf("\nInvalid time!\n");
        return;
    }
   
    printf("Enter description: ");
    getchar(); // Clear newline
    fgets(newApp.description, 100, stdin);
    newApp.description[strcspn(newApp.description, "\n")] = 0; // Remove newline
   
    appointments[appointmentCount] = newApp;
    appointmentCount++;
   
    saveAppointments();
   
    printf("\nAppointment added successfully!\n");
}

// View all appointments
void viewAppointments() {
    if(appointmentCount == 0) {
        printf("\nNo appointments scheduled.\n");
        return;
    }
   
    printf("\n========================================\n");
    printf("        ALL APPOINTMENTS\n");
    printf("========================================\n");
   
    for(int i = 0; i < appointmentCount; i++) {
        printf("\n%d. Date: %02d/%02d/%d\n", i + 1,
               appointments[i].day, appointments[i].month, appointments[i].year);
        printf("   Time: %02d:%02d\n", appointments[i].hour, appointments[i].minute);
        printf("   Description: %s\n", appointments[i].description);
    }
   
    printf("========================================\n");
}

// View today's appointments (reminders)
void viewTodayAppointments() {
    int currentDay, currentMonth, currentYear;
    getCurrentDate(&currentDay, &currentMonth, &currentYear);
   
    int found = 0;
   
    for(int i = 0; i < appointmentCount; i++) {
        if(appointments[i].day == currentDay &&
           appointments[i].month == currentMonth &&
           appointments[i].year == currentYear) {
           
            if(!found) {
                printf("\n========================================\n");
                printf("     TODAY'S APPOINTMENTS (%02d/%02d/%d)\n",
                       currentDay, currentMonth, currentYear);
                printf("========================================\n");
                found = 1;
            }
           
            printf("\nTime: %02d:%02d\n", appointments[i].hour, appointments[i].minute);
            printf("Description: %s\n", appointments[i].description);
        }
    }
   
    if(!found) {
        printf("No appointments for today.\n");
    } else {
        printf("========================================\n");
    }
}

// Delete an appointment
void deleteAppointment() {
    if(appointmentCount == 0) {
        printf("\nNo appointments to delete.\n");
        return;
    }
   
    viewAppointments();
   
    int choice;
    printf("\nEnter appointment number to delete (0 to cancel): ");
    scanf("%d", &choice);
   
    if(choice == 0) {
        printf("\nDeletion cancelled.\n");
        return;
    }
   
    if(choice < 1 || choice > appointmentCount) {
        printf("\nInvalid appointment number!\n");
        return;
    }
   
    // Shift appointments to fill the gap
    for(int i = choice - 1; i < appointmentCount - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
   
    appointmentCount--;
    saveAppointments();
   
    printf("\nAppointment deleted successfully!\n");
}

// Save appointments to file
void saveAppointments() {
    FILE *file = fopen("appointments.txt", "w");
   
    if(file == NULL) {
        printf("\nError saving appointments!\n");
        return;
    }
   
    for(int i = 0; i < appointmentCount; i++) {
        fprintf(file, "%d %d %d %d %d %s\n",
                appointments[i].day,
                appointments[i].month,
                appointments[i].year,
                appointments[i].hour,
                appointments[i].minute,
                appointments[i].description);
    }
   
    fclose(file);
}

// Load appointments from file
void loadAppointments() {
    FILE *file = fopen("appointments.txt", "r");
   
    if(file == NULL) {
        // File doesn't exist yet, that's okay
        return;
    }
   
    appointmentCount = 0;
   
    while(appointmentCount < MAX_APPOINTMENTS &&
          fscanf(file, "%d %d %d %d %d ",
                 &appointments[appointmentCount].day,
                 &appointments[appointmentCount].month,
                 &appointments[appointmentCount].year,
                 &appointments[appointmentCount].hour,
                 &appointments[appointmentCount].minute) == 5) {
       
        fgets(appointments[appointmentCount].description, 100, file);
        appointments[appointmentCount].description[strcspn(appointments[appointmentCount].description, "\n")] = 0;
       
        appointmentCount++;
    }
   
    fclose(file);
}
