#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "fsm_setting.h"
#include "fsm_auto.h"
#include "traffic_2_lane.h"
#include "fsm_traffic.h"

void fsm_manual_run() {
    switch (STATUS_MODE) {

        case INIT:
            STATUS_MODE = MODE_1;
            break;

        case MODE_1:
            status_traffic_lane1 = display_traffic_lane1;
            status_traffic_lane2 = display_traffic_lane2;
            StatusLED1 = CountDownLED1;
            StatusLED2 = CountDownLED2;

            if (isButton1_Pressed()) STATUS_MODE = MODE_2;
            break;

        case MODE_2:
            status_traffic_lane1 = modify_red1;
            status_traffic_lane2 = modify_red2;
            StatusLED1 = DisplayLED1Mode2;
            StatusLED2 = TimerValue;

            if (isButton2_Pressed()) {
                red1TimeMAX++;
                red2TimeMAX++;
                green1TimeMAX++;
                green2TimeMAX++;

                red1TimeMAX = green1TimeMAX + yellow1TimeMAX;
                red2TimeMAX = green2TimeMAX + yellow2TimeMAX;

                // 🧩 Giới hạn tối đa
                if (red1TimeMAX > 99 || red2TimeMAX > 99) {
                    red1TimeMAX = red2TimeMAX = 5;
                    green1TimeMAX = green2TimeMAX = 3;
                    yellow1TimeMAX = yellow2TimeMAX = 2;
                }
            }

            if (isButton3_Pressed()) {
                red1_time = red1TimeMAX;
                red2_time = red2TimeMAX;
                green1_time = green1TimeMAX;
                green2_time = green2TimeMAX;
            }

            led_buffer_lane2[0] = red2TimeMAX / 10;
            led_buffer_lane2[1] = red2TimeMAX % 10;

            if (isButton1_Pressed()) STATUS_MODE = MODE_3;
            break;

        case MODE_3:
            status_traffic_lane1 = modify_yellow1;
            status_traffic_lane2 = modify_yellow2;
            StatusLED1 = DisplayLED1Mode3;
            StatusLED2 = TimerValue;

            if (isButton2_Pressed()) {
                yellow1TimeMAX++;
                yellow2TimeMAX++;
                red1TimeMAX = green1TimeMAX + yellow1TimeMAX;
                red2TimeMAX = green2TimeMAX + yellow2TimeMAX;


                if (yellow1TimeMAX > 99 || yellow2TimeMAX > 99 ||
                    red1TimeMAX > 99 || red2TimeMAX > 99) {
                    red1TimeMAX = red2TimeMAX = 5;
                    green1TimeMAX = green2TimeMAX = 3;
                    yellow1TimeMAX = yellow2TimeMAX = 2;
                }
            }

            if (isButton3_Pressed()) {
                yellow1_time = yellow1TimeMAX;
                yellow2_time = yellow2TimeMAX;
                red1_time = red1TimeMAX;
                red2_time = red2TimeMAX;
            }

            led_buffer_lane2[0] = yellow2TimeMAX / 10;
            led_buffer_lane2[1] = yellow2TimeMAX % 10;

            if (isButton1_Pressed()) STATUS_MODE = MODE_4;
            break;

        case MODE_4:
            status_traffic_lane1 = modify_green1;
            status_traffic_lane2 = modify_green2;
            StatusLED1 = DisplayLED1Mode4;
            StatusLED2 = TimerValue;

            if (isButton2_Pressed()) {
                green1TimeMAX++;
                green2TimeMAX++;
                red1TimeMAX = green1TimeMAX + yellow1TimeMAX;
                red2TimeMAX = green2TimeMAX + yellow2TimeMAX;


                if (green1TimeMAX > 99 || green2TimeMAX > 99 ||
                    red1TimeMAX > 99 || red2TimeMAX > 99) {
                    red1TimeMAX = red2TimeMAX = 5;
                    green1TimeMAX = green2TimeMAX = 3;
                    yellow1TimeMAX = yellow2TimeMAX = 2;
                }
            }

            if (isButton3_Pressed()) {
                green1_time = green1TimeMAX;
                green2_time = green2TimeMAX;
                red1_time = red1TimeMAX;
                red2_time = red2TimeMAX;
            }

            led_buffer_lane2[0] = green2TimeMAX / 10;
            led_buffer_lane2[1] = green2TimeMAX % 10;

            if (isButton1_Pressed()) {

                red1_time = red1TimeMAX;
                red2_time = red2TimeMAX;
                green1_time = green1TimeMAX;
                green2_time = green2TimeMAX;
                yellow1_time = yellow1TimeMAX;
                yellow2_time = yellow2TimeMAX;


                status_lane1 = INIT_1;
                status_lane2 = INIT_2;
                STATUS_MODE = INIT;
            }
            break;
    }
}
