/* driver.c */
#include <stdio.h>
#include "driver.h"
#include "booking.h"

int read_int();

void driver_menu(User u) {
    int c;
    while (1) {
        printf("\nDriver Menu\n");
        printf("1) View Assignments\n");
        printf("2) Logout\n");
        printf("Choice: ");
        c = read_int();

        switch (c) {
            case 1:
                driver_view_assignments(u.id);
                break;
            case 2:
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}
