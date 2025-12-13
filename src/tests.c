#include <stdio.h>
#include "users.h"
#include "booking.h"

/* ----------------------
   TEST 1: Passenger Login
---------------------- */
void test_login_passenger() {
    User u;
    int ok = login_user("atik", "passenger", "123", &u);
    printf("Test1 Login Passenger expected:1 actual:%d success:%d\n",
           ok, ok == 1 && u.id == 1);
}

/* ---------------------- */
void test_login_driver() {
    User u;
    int ok = login_user("rafi", "driver", "999", &u);
    printf("Test2 Login Driver expected:1 actual:%d success:%d\n",
           ok, ok == 1 && u.id == 2);
}

/* ---------------------- */
void test_login_admin() {
    User u;
    int ok = login_user("admin", "admin", "admin", &u);
    printf("Test3 Login Admin expected:1 actual:%d success:%d\n",
           ok, ok == 1 && u.id == 3);
}

/* ---------------------- */
void test_invalid_login() {
    User u;
    int ok = login_user("wrong", "passenger", "000", &u);
    printf("Test4 Invalid Login expected:1 actual:%d success:%d\n",
           !ok, ok == 0);
}

/* ---------------------- */
void test_book_ticket() {
    Booking b;
    int ok = book_ticket(1, "Dhaka->Sylhet", "2025-01-01", &b);
    printf("Test5 Booking expected:1 actual:%d success:%d\n",
           ok, ok == 1);
}

/* ---------------------- */
void test_assign_driver() {
    int ok = assign_booking(1, 2);
    printf("Test6 Assign Driver expected:1 actual:%d success:%d\n",
           ok, ok == 1);
}

/* ---------------------- */
void test_driver_view_assignment() {
    int count = driver_view_assignments(2);
    printf("Test7 Driver View expected:>=1 actual:%d success:%d\n",
           count, count >= 1);
}

/* ---------------------- */
void test_driver_update_status() {
    int ok = driver_update_status(1, "completed");
    printf("Test8 Update Status expected:1 actual:%d success:%d\n",
           ok, ok == 1);
}

/* ---------------------- */
void test_passenger_booking_count() {
    int count = view_bookings_for_user(1);
    printf("Test9 Passenger Booking Count expected:>=1 actual:%d success:%d\n",
           count, count >= 1);
}

/* ---------------------- */
void test_multiple_booking() {
    Booking b1, b2;
    int ok1 = book_ticket(1, "Dhaka->Chittagong", "2025-02-02", &b1);
    int ok2 = book_ticket(1, "Dhaka->Kushtia",     "2025-03-03", &b2);

    int success = (ok1 && ok2);
    printf("Test10 Multi Booking expected:1 actual:%d success:%d\n",
           success, success);
}

/* ----------------------
   MAIN: RUN ALL TESTS
---------------------- */
int main() {
    printf("\n--- Running 10 Test Cases ---\n\n");

    test_login_passenger();
    test_login_driver();
    test_login_admin();
    test_invalid_login();
    test_book_ticket();
    test_assign_driver();
    test_driver_view_assignment();
    test_driver_update_status();
    test_passenger_booking_count();
    test_multiple_booking();

    return 0;
}
