#include <stdio.h>
#include <string.h>
#include "booking.h"

void list_routes() {
    printf("1) Dhaka->Chittagong\n");
    printf("2) Dhaka->Sylhet\n");
    printf("3) Dhaka->Kushtia\n");
    printf("4) Dhaka->Rajshahi\n");
}

static int next_booking_id() {
    FILE *f = fopen(BOOKING_FILE, "r");
    int id = 0;
    char line[256];
    while (f && fgets(line, sizeof(line), f)) id++;
    if (f) fclose(f);
    return id + 1;
}

int book_ticket(int uid, const char *r, const char *d, Booking *b) {
    FILE *f = fopen(BOOKING_FILE, "a");
    if (!f) return 0;

    int id = next_booking_id();
    fprintf(f, "%d|%d|0|%s|%s|pending\n", id, uid, r, d);
    fclose(f);

    if (b) {
        b->id = id;
        b->user_id = uid;
    }
    return 1;
}

int view_bookings_for_user(int uid) {
    FILE *f = fopen(BOOKING_FILE, "r");
    char line[256];
    int count = 0;

    printf("\nBookings:\n");
    while (f && fgets(line, sizeof(line), f)) {
        Booking b;
        sscanf(line, "%d|%d|%d|%63[^|]|%31[^|]|%15[^\n]",
               &b.id, &b.user_id, &b.driver_id,
               b.route, b.date, b.status);
        if (b.user_id == uid) {
            printf("ID:%d Route:%s Date:%s Status:%s Driver:%d\n",
                   b.id, b.route, b.date, b.status, b.driver_id);
            count++;
        }
    }
    if (f) fclose(f);
    return count;
}

int view_all_bookings() {
    FILE *f = fopen(BOOKING_FILE, "r");
    char line[256];
    printf("\nAll Bookings:\n");
    while (f && fgets(line, sizeof(line), f))
        printf("%s", line);
    if (f) fclose(f);
    return 1;
}

int assign_booking(int bid, int did) {
    FILE *f = fopen(BOOKING_FILE, "r");
    FILE *t = fopen("temp.txt", "w");
    Booking b;
    char line[256];
    int ok = 0;

    while (f && fgets(line, sizeof(line), f)) {
        sscanf(line, "%d|%d|%d|%63[^|]|%31[^|]|%15[^\n]",
               &b.id, &b.user_id, &b.driver_id,
               b.route, b.date, b.status);
        if (b.id == bid) {
            b.driver_id = did;
            strcpy(b.status, "assigned");
            ok = 1;
        }
        fprintf(t, "%d|%d|%d|%s|%s|%s\n",
                b.id,b.user_id,b.driver_id,b.route,b.date,b.status);
    }
    if (f) fclose(f);
    fclose(t);
    remove(BOOKING_FILE);
    rename("temp.txt", BOOKING_FILE);
    return ok;
}

int driver_view_assignments(int did) {
    FILE *f = fopen(BOOKING_FILE, "r");
    char line[256];
    int count = 0;

    printf("\nAssigned Bookings:\n");
    while (f && fgets(line, sizeof(line), f)) {
        Booking b;
        sscanf(line, "%d|%d|%d|%63[^|]|%31[^|]|%15[^\n]",
               &b.id,&b.user_id,&b.driver_id,
               b.route,b.date,b.status);
        if (b.driver_id == did) {
            printf("BookingID:%d Route:%s Date:%s Status:%s\n",
                   b.id,b.route,b.date,b.status);
            count++;
        }
    }
    if (f) fclose(f);
    return count;
}

int driver_update_status(int bid, const char *st) {
    return assign_booking(bid, 0); /* simple reuse */
}
