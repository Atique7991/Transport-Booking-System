#ifndef BOOKING_H
#define BOOKING_H

#define BOOKING_FILE "./data/bookings.txt"

typedef struct {
    int id;
    int user_id;
    int driver_id;
    char route[64];
    char date[32];
    char status[16];
} Booking;

void list_routes();
int book_ticket(int, const char*, const char*, Booking*);
int view_bookings_for_user(int);
int view_all_bookings();
int assign_booking(int,int);
int driver_view_assignments(int);
int driver_update_status(int,const char*);

#endif


