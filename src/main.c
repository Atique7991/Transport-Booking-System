#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "users.h"
#include "booking.h"
#include "driver.h"
#include "admin.h"

/* SAFE INTEGER INPUT */
int read_int() {
    char buf[32];
    fgets(buf, sizeof(buf), stdin);
    return atoi(buf);
}

void register_menu();
void login_menu();
void passenger_menu(User u);

int main() {
    int choice;

    while (1) {
        printf("\n--- Transport Booking System ---\n");
        printf("1) Register\n");
        printf("2) Login\n");
        printf("3) Exit\n");
        printf("Choice: ");

        choice = read_int();

        switch (choice) {
            case 1:
                register_menu();
                break;
            case 2:
                login_menu();
                break;
            case 3:
                printf("Exiting system...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

/* ---------- REGISTER ---------- */
void register_menu() {
    char name[64], pass[64];
    int type;

    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Password: ");
    fgets(pass, sizeof(pass), stdin);
    pass[strcspn(pass, "\n")] = 0;

    printf("\nRegister as:\n");
    printf("1) Passenger\n2) Driver\n3) Admin\n");
    printf("Choice: ");
    type = read_int();

    const char *role =
        (type == 1) ? "passenger" :
        (type == 2) ? "driver" :
        (type == 3) ? "admin" : NULL;

    if (!role) {
        printf("Invalid role choice!\n");
        return;
    }

    User u;
    if (register_user(name, role, pass, &u))
        printf("Registered successfully! ID=%d Role=%s\n", u.id, u.role);
    else
        printf("Registration failed!\n");
}

/* ---------- LOGIN ---------- */
void login_menu() {
    char name[64], pass[64];
    int type;

    printf("Login Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Password: ");
    fgets(pass, sizeof(pass), stdin);
    pass[strcspn(pass, "\n")] = 0;

    printf("\nLogin as:\n");
    printf("1) Passenger\n2) Driver\n3) Admin\n");
    printf("Choice: ");
    type = read_int();

    const char *role =
        (type == 1) ? "passenger" :
        (type == 2) ? "driver" :
        (type == 3) ? "admin" : NULL;

    if (!role) {
        printf("Invalid role choice!\n");
        return;
    }

    User u;
    if (!login_user(name, role, pass, &u)) {
        printf("Login failed!\n");
        return;
    }

    printf("Welcome %s (%s) | ID=%d\n", u.name, u.role, u.id);

    if (!strcmp(u.role, "passenger"))
        passenger_menu(u);
    else if (!strcmp(u.role, "driver"))
        driver_menu(u);
    else
        admin_menu(u);
}

/* ---------- PASSENGER MENU ---------- */
void passenger_menu(User u) {
    int c;
    while (1) {
        printf("\nPassenger Menu\n");
        printf("1) View Routes\n");
        printf("2) Book Ticket\n");
        printf("3) View My Bookings\n");
        printf("4) Logout\n");
        printf("Choice: ");
        c = read_int();

        switch (c) {
            case 1:
                list_routes();
                break;

            case 2: {
                int r;
                char date[32];
                const char *routes[] = {
                    "Dhaka->Chittagong",
                    "Dhaka->Sylhet",
                    "Dhaka->Kushtia",
                    "Dhaka->Rajshahi"
                };

                list_routes();
                printf("Select route (1-4): ");
                r = read_int();

                if (r < 1 || r > 4) {
                    printf("Invalid route!\n");
                    break;
                }

                printf("Date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                date[strcspn(date, "\n")] = 0;

                Booking b;
                if (book_ticket(u.id, routes[r-1], date, &b))
                    printf("Booking successful! Booking ID=%d\n", b.id);
                else
                    printf("Booking failed!\n");
                break;
            }

            case 3:
                view_bookings_for_user(u.id);
                break;

            case 4:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}
