#include "binary.hpp"

#include <array>
#include <string>

Binary::Binary(DS1306& rtc, PCF8574& lcd):Screen(rtc, lcd){}

bool Binary::check() {return true;}

void Binary::setup() {
    lcd.create_char(0, {31,17,17,17,17,17,17,31}); // Border

    lcd.create_char(1, {7,15,31,31,31,31,31,31}); // LT
    lcd.create_char(2, {31,31,31,0,0,0,0,0}); // UB
    lcd.create_char(3, {28,30,31,31,31,31,31,31}); // RT
    lcd.create_char(4, {31,31,31,31,31,31,15,7}); // LL
    lcd.create_char(5, {0,0,0,0,0,31,31,31}); // LB
    lcd.create_char(6,{31,31,31,31,31,31,30,28}); // LR
    lcd.create_char(7,{31,31,31,0,0,0,31,31}); // MB
}

void Binary::disconnect() {}

void Binary::update(std::string& key){return;}

void Binary::display() {
    std::array <uint,7> t = rtc.get_time();
    if (ot!=t[5]){
        ot=t[5];

        // Digital
        print_num(0,t[3]/10);
        print_num(1,t[4]/10);
        print_num(2,t[3]%10);
        print_num(3,t[4]%10);

        // Binary
        print_bin(0,t[3]/10,2);
        print_bin(1,t[3]%10,4);

        print_bin(3,t[4]/10,3);
        print_bin(4,t[4]%10,4);

        print_bin(6,t[5]/10,3);
        print_bin(7,t[5]%10,4);

        // Borders
        lcd.pos(0,15);
        lcd.lprint("\xFF");
        lcd.pos(1,15);
        lcd.lprint(t[5]%2?"\xFF":"@0");
        lcd.pos(2,15);
        lcd.lprint(t[5]%2?"\xFF":"@0");
        lcd.pos(3,15);
        lcd.lprint("\xFF");        
    }
}

void Binary::print_bin(uint pos, uint num, uint bit) {
    if (bit>4) {bit=4;}
    for (uint i = 0; i < 4; ++i) {
        if (i >= 4 - bit) {
            lcd.pos(i, pos);
            uint shift = 3 - i;
            if ((num >> shift) & 1u) {
                lcd.lprint("\xFF");
            } else {
                lcd.lprint("@0");
            }
        }
    }
}

void Binary::print_num(uint pos, uint num){
    pos%=4;
    int r=pos>1?2:0;
    int c=pos%2?17:11;
    std::string numstr=num_lut(num);
    std::string sndstr="";
    lcd.pos(r,c);
    for (size_t i=0; i<numstr.length(); i++){
        if (numstr[i]=='_'){
            lcd.lprint(sndstr);
            sndstr="";
            lcd.pos(r+1,c);
        }
        else if (numstr[i]=='8'){sndstr+='\xFF';}
        else if (numstr[i]=='9'){sndstr+=' ';}
        else {sndstr+='@';sndstr+=numstr[i];}
    }
    lcd.lprint(sndstr);
}

void Binary::print_dots(bool tog){
    lcd.pos(0,9);
    std::string posstr=tog?"99_67_67_99":"99_99_99_99";
    std::string sndstr="";
    for (size_t i=0; i<posstr.length(); i++){
        if (posstr[i]=='_'){
            lcd.lprint(sndstr);
            sndstr="";
            lcd.pos(i/3+1,9);
        }
        else if (posstr[i]=='8'){sndstr+='\xFF';}
        else if (posstr[i]=='9'){sndstr+=' ';}
        else {sndstr+='@';sndstr+=posstr[i];}
    }
    lcd.lprint(sndstr);
}

std::string Binary::num_lut(uint num){
    // 8 is "\xFF", 9 is " "
    static const std::array<std::string, 10> lut = {
        "123_456",
        "239_585",
        "773_455",
        "773_556",
        "458_998",
        "477_556",
        "177_456",
        "223_998",
        "173_456",
        "173_998"
    };
    return num < 10 ? lut[num] : "999_999";
}