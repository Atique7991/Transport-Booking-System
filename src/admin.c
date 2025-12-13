/* admin.c */
#include <stdio.h>
#include "admin.h"
#include "booking.h"

int read_int();

void admin_menu(User u)
{
    int c;
    while (1)
    {
        printf("\nAdmin Menu\n");
        printf("1) View All Bookings\n");
        printf("2) Assign Driver\n");
        printf("3) Logout\n");
        printf("Choice: ");
        c = read_int();

        switch (c)
        {
        case 1:
            view_all_bookings();
            break;

        case 2:
        {
            int bid, did;
            printf("Booking ID: ");
            bid = read_int();
            printf("Driver ID: ");
            did = read_int();

            if (assign_booking(bid, did))
                printf("Driver assigned successfully!\n");
            else
                printf("Assignment failed!\n");
            break;
        }

        case 3:
            return;

        default:
            printf("Invalid choice!\n");
        }
    }
}
