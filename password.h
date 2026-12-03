#ifndef PASSWORD_H // Checks whether PASSWORD_H is already defined
#define PASSWORD_H // Defines PASSWORD_H to prevent multiple inclusions
#include "types.h" // Header file for user-defined data types

void Password(u8 *); // Function declaration to receive and store the password
void PasswordReset(void); // Function declaration to reset the password
#endif // Ends the conditional compilation block
