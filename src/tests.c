#include <stdio.h>
#include "users.h"
#include "booking.h"


void test_login_passenger() {
    User u;
    int ok = login_user("atik", "passenger", "123", &u);
    printf("Test1 Login Passenger expected:1 actual:%d success:%d\n",
           ok, ok == 1 && u.id == 1);
}

/* ---------------------- */
void test_login_driver() {
    User u;
    int ok = login_user("tonoy", "driver", "999", &u);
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
   

    return 0;
}
