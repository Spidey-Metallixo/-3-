#ifndef _AUTHORIZATION_HPP_
#define _AUTHORIZATION_HPP_

#include "Storage.hpp"
#include "Sellings.hpp"

void Start();
bool Login();
bool Logout();
void SuperAdminMenu();
void AdminMenu();
void UserMenu();

#endif // !_AUTHORIZATION_HPP_