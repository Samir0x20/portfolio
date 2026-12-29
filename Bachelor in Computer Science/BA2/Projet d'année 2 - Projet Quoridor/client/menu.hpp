#ifndef MENU_HPP
#define MENU_HPP

#include <string>

class Menu {
    public:
        Menu()=default;
        int askInput(int max_input);
        void clear(int i);
        
    protected:
        bool is_number(const std::string &s);
};

#endif