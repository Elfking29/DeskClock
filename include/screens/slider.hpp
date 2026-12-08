#pragma once

#include "screens.hpp"

class Slider : public Screen {
private:
    uint ot=61;

    void print_num(uint pos, uint num, uint max, uint dos=61);
    uint wrap_num(uint num, int amount, uint max);
    std::string padtwo(int num);
    
    std::string swday(uint wday);
    std::string smon(uint mon);
    void suffix(uint mday);
public:
    Slider(DS1306& rtc, PCF8574& lcd);

    bool check() override;
    void setup() override;
    void disconnect() override;
    void update(std::string& key) override;
    void display() override;
};