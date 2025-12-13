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
