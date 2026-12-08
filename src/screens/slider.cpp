#include "slider.hpp"

#include <array>
#include <cstdio>
#include <pico/time.h>
#include <string>

Slider::Slider(DS1306& rtc, PCF8574& lcd):Screen(rtc, lcd){}

bool Slider::check() {return true;}

void Slider::setup() {
    lcd.create_char(0, {14,0,14,0,14,0,14,0}); // None
    lcd.create_char(1, {31,0,14,0,14,0,14,0}); // First
    lcd.create_char(2, {14,0,31,0,14,0,14,0}); // Second
    lcd.create_char(3, {14,0,14,0,31,0,14,0}); // Third
    lcd.create_char(4, {14,0,14,0,14,0,31,0}); // Fourth

    //lcd.create_char(5, {16,16,16,16,31,16,16,16}); // Pointer
    lcd.create_char(5, {31,31,31,31,28,31,31,31}); // Left Pointer
    lcd.create_char(6, {31,31,31,31,7,31,31,31}); // Right Pointer
}

void Slider::disconnect() {}

void Slider::update(std::string& key){return;}

void Slider::display() {
    std::array <uint,7> t = rtc.get_time();
    if (ot!=t[5]){
        ot=t[5];

        for (int i=0;i<3;i++){
            lcd.pos(i,18);
            lcd.print("\xFF\xFF");
        }

        lcd.pos(3,0);
        lcd.print("\xFF");
        lcd.pos(3,19);
        lcd.print("\xFF");

        print_num(0,t[3]*5+t[4]/12,120,t[3]);
        print_num(6,t[4],60);
        print_num(12,t[5],60);  
        
        lcd.pos(3,4);
        lcd.print(swday(t[6]));
        lcd.pos(3,10);
        lcd.print(smon(t[1]));
        lcd.pos(3,16);

        lcd.lprint(padtwo(t[2])+"@7");
        suffix(t[2]);
    }
}

void Slider::print_num(uint pos, uint num, uint max, uint dos){
    for (int i=0;i<16;i++){

        if (i%4==0){
            if (i/4!=3){
                lcd.pos(i/4,pos);
                lcd.lprint(i/4!=1?"\xFF\xFF":"\xFF@5");          
                lcd.pos(i/4,pos+3);
                lcd.lprint(i/4==1?"@6"+padtwo(dos!=61?dos:num):"\xFF\xFF\xFF");
            }
            else{
                lcd.pos(i/4,pos+1);
                lcd.print("\xFF"); 
                lcd.pos(i/4,pos+3);
                lcd.print("\xFF");                       
            }
        }

        lcd.pos(i/4,pos+2);
        if (wrap_num(num,i-6,max)%5==0) {
            lcd.lprint("@"+std::to_string(i%4+1));
            i = 4*(1+i/4)-1;
        }
        else if (i%4==3){lcd.lprint("@0");}

    }
}

uint Slider::wrap_num(uint num, int amount, uint max){
    if (max == 0) return 0;
    int result = (static_cast<int>(num % max) + amount) % static_cast<int>(max);
    if (result < 0) {
        result += static_cast<int>(max);
    }
    return static_cast<uint>(result);
}

std::string Slider::padtwo(int num) {
    if (num < 10)
        return "0" + std::to_string(num);
    return std::to_string(num);
}

std::string Slider::swday(uint wday){
    static const std::array<std::string, 7> lut = {
        "Mon",
        "Tue",
        "Wed",
        "Thu",
        "Fri",
        "Sat",
        "Sun"
    };

    return wday < 7 ? lut[wday] : "\xFF\xFF\xFF";
}

std::string Slider::smon(uint mon){
    static const std::array<std::string, 12> lut = {
        "Jan",
        "Feb",
        "Mar",
        "Apr",
        "May",
        "Jun",
        "Jul",
        "Aug",
        "Sep",
        "Oct",
        "Nov",
        "Dec"
    };

    return mon-1 < 12 ? lut[mon-1] : "\xFF\xFF\xFF";
}

void Slider::suffix(uint mday){
    if (mday==11||mday==12||mday==13||mday%10==0||mday%10>3){ // -th
        lcd.create_char(7, {8,28,8,8,4,4,7,5});
    }
    else if (mday%10==1){ // -st
        lcd.create_char(7, {12,16,8,4,26,7,2,2});
    }
    else if (mday%10==2){ // -nd
        lcd.create_char(7, {28,20,20,21,1,7,5,7});
    }
    else if (mday%10==3){ // -rd
        lcd.create_char(7, {24,20,16,17,1,7,5,7});
    }
    else{ // Error
        lcd.create_char(7, {31,31,31,31,31,31,31,31});
    }
}