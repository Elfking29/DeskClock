#include <pico/time.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/rand.h"
#include "hardware/watchdog.h"
#include "pico/cyw43_arch.h"
#include <array>
#include <string>

#include "comms.hpp"
#include "ds1306.hpp"
#include "tm1637.hpp"
#include "pcf8574.hpp"

#include "screens.hpp"
#include "digital.hpp"
#include "analog.hpp"
#include "life.hpp"
#include "stats.hpp"
#include "music.hpp"
#include "weather.hpp"
#include "rss.hpp"
#include "binary.hpp"
#include "slider.hpp"

std::string padtwo(int num) {
    if (num < 10)
        return "0" + std::to_string(num);
    return std::to_string(num);
}

int main(){
    stdio_init_all();
    watchdog_enable(10000, true);
    cyw43_arch_init();

    // Drivers
    COMMS usb;
    DS1306 rtc(13,14,15);
    TM1637 seg(1,0);
    PCF8574 lcd(17,16);

    // Screens
    Digital digital(rtc, lcd);
    Analog analog(rtc, lcd);
    Life life(rtc, lcd);
    Stats stats(rtc, lcd);
    Music music(rtc, lcd);
    Weather weather(rtc, lcd);
    Rss rss(rtc, lcd);
    Binary binary(rtc,lcd);
    Slider slider(rtc,lcd);

    std::array<Screen*, 9> screens = {
        &digital,
        &analog,
        &life,
        &stats,
        &music,
        &weather,
        &rss,
        &binary,
        &slider
    };
    
    Screen* screen = nullptr;
    Screen* oldscreen = nullptr;

    // Variables
    std::array<uint,7> time;
    std::string line;
    std::string sub;
    uint64_t update=61;
    uint64_t updisp=0; 
    int rand=0;
    uint64_t watchdog=0;
    uint64_t poke=0;
    uint64_t elapsed;
    bool led=false;
    bool wreset=watchdog_caused_reboot();
    uint64_t ledt=0;
    
    while (true){
        sleep_ms(10);
        elapsed=time_us_64()/1000;
        watchdog_update();

        
        // Display Updates
        time=rtc.get_time(); // year, mon, mday, hour, min, sec, wday
        if (updisp+rand+30*1000<elapsed||screen==nullptr){
            if ((time[3]>7&&time[3]<23)||usb.connected()){lcd.backlight(true);seg.set_brightness(1);}
            else{lcd.backlight(false);seg.set_brightness(0);}
            screen=screens[get_rand_32()%screens.size()];
            //screen=screens[8];
            if (screen->check()){
                rand=static_cast<int>(get_rand_32()%7)-3;
                if (oldscreen!=screen){
                    oldscreen=screen;
                    lcd.clear();
                    lcd.print(std::string(80,'\xFF'));
                    lcd.print(std::string(80,' '));
                    screen->setup();
                }
                update=61;
                updisp=elapsed;
            }
            else{screen=nullptr;}
        }

        if (update!=time[5]){
            update=time[5];
            seg.print(padtwo(time[3])+padtwo(time[4]),1-time[5]%2);
            if (screen!=nullptr){screen->display();}
        }

        // Connection Management
        if (usb.connected()){
            if (poke+2000<elapsed){
                poke=elapsed;
                usb.send("ALIVE");
            }

            if (watchdog+5000<elapsed){
                for (Screen* s:screens){s->disconnect();}
                usb.disconnect();
                screen=nullptr;
            }

            line=usb.readline();
            if (line=="ALIVE"){watchdog=elapsed;usb.send("PET");}
            else if (line.size()>=11 && line.compare(0,3,"///")==0 && line.compare(8,3,"///")==0){
                for (size_t i=0; i<screens.size(); i++){screens[i]->update(line);}
            }
        }

        else{
            usb.connect();
            time=usb.rtrars();
            if (time!=std::array<uint,7>{0,0,0,0,0,0,0}){rtc.set_time(time[0], time[1], time[2], time[3], time[4], time[5], time[6]);}
            if (usb.connected()){
                update=61;
                screen=nullptr;
                watchdog=elapsed;
                poke=0;
            }
        }

        // LED Stuff
        if (ledt+(usb.connected()?250:1000)<elapsed){
            ledt=elapsed;
            if (wreset){
                led=!led;
                cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led);
            }
            else {cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, usb.connected());}
        }
    }

    return 0;
}