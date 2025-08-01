#include <Windows.h>
#include <iostream>
#include "header.hpp"


int main() {
    std::string superSecretPassword = "Password123";
    hijack_me(superSecretPassword);
    create_hook(get_me_running, hijack_me);
    hijack_me(superSecretPassword);
}