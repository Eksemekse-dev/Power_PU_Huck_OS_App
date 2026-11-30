// SPDX-License-Identifier: MIT
/

@file port_max_power_bin.c

@brief Native ARM Thumb-2 (.bin / HBIN ABI v1) port selector and full-power toggle app

   for LEGO SPIKE Prime Hub running Huck-OS.


Controls:

Left / Right buttons: cycle port selection (1..6 on the 5x5 LED matrix)

Center button (short click): toggle full power (max) on/off for the selected port

Center button (hold >= 2000 ms): turn off port power and return to port selection menu

Intended for Huck-OS slots 2..5 (SLOT2..SLOT5) as a compiled .bin file.
*/

#include <stdbool.h>
#include <stdint.h>
#include "huck.h"

static const uint8_t port_digits[7][5] = {
{ 0x00, 0x00, 0x00, 0x00, 0x00 },
{ 0x04, 0x0C, 0x04, 0x04, 0x0E }, // 1
{ 0x0E, 0x11, 0x06, 0x08, 0x1F }, // 2
{ 0x1E, 0x01, 0x0E, 0x01, 0x1E }, // 3
{ 0x12, 0x12, 0x1F, 0x02, 0x02 }, // 4
{ 0x1F, 0x10, 0x1E, 0x01, 0x1E }, // 5
{ 0x0F, 0x10, 0x1E, 0x11, 0x0E }, // 6
};

static void show_digit(const huck_app_api_t *api, uint8_t port_num) {
if (!api || port_num < 1 || port_num > 6) {
return;
}
api->matrix_show_bitmap(port_digits[port_num], 100);
}

static void set_port_power(uint8_t port_idx, bool enable) {
(void)port_idx;
(void)enable;
// Connect your firmware port/motor driver call here if exposed via huck_app_api_t.
}

static void stop_all_ports(void) {
for (uint8_t i = 0; i < 6; i++) {
set_port_power(i, false);
}
}

void app_main(const huck_app_api_t *api) {
if (!api || api->abi_version != HUCK_BIN_ABI_VERSION) {
return;
}

uint8_t port_sel = 1;
uint8_t port_on = 0;
uint8_t menu_mode = 1; // 1 = port selection menu, 0 = active port control
uint32_t prev_btns = 0;
uint32_t hold_start = 0;
bool holding = false;
bool hold_exited = false;

stop_all_ports();
api->led_set_hsv(280, 100, 100); // Violet in menu mode
show_digit(api, port_sel);

while (!api->should_stop()) {
    uint32_t btns = api->buttons_get();
    uint32_t now = api->millis();

    bool left_edge = ((btns & HUCK_BTN_LEFT) != 0) && ((prev_btns & HUCK_BTN_LEFT) == 0);
    bool right_edge = ((btns & HUCK_BTN_RIGHT) != 0) && ((prev_btns & HUCK_BTN_RIGHT) == 0);
    bool center_down = (btns & HUCK_BTN_CENTER) != 0;
    bool center_up = !center_down && ((prev_btns & HUCK_BTN_CENTER) != 0);

    if (center_down) {
        if (!holding) {
            holding = true;
            hold_exited = false;
            hold_start = now;
        } else if (!hold_exited && (uint32_t)(now - hold_start) >= 2000u) {
            hold_exited = true;
            port_on = 0;
            stop_all_ports();
            menu_mode = 1;
            api->led_set_hsv(280, 100, 100);
            show_digit(api, port_sel);
        }
    }

    if (center_up) {
        if (!hold_exited) {
            if (menu_mode) {
                menu_mode = 0;
                port_on = 1;
                set_port_power((uint8_t)(port_sel - 1), true);
                api->led_set_hsv(0, 100, 100); // Red when port power is enabled
                show_digit(api, port_sel);
            } else {
                port_on = (uint8_t)(!port_on);
                set_port_power((uint8_t)(port_sel - 1), port_on != 0);
                if (port_on) {
                    api->led_set_hsv(0, 100, 100);
                } else {
                    api->led_set_hsv(280, 100, 100);
                }
            }
        }
        holding = false;
        hold_exited = false;
    }

    if (menu_mode) {
        if (left_edge) {
            port_sel = (port_sel <= 1) ? 6 : (uint8_t)(port_sel - 1);
            show_digit(api, port_sel);
        }
        if (right_edge) {
            port_sel = (port_sel >= 6) ? 1 : (uint8_t)(port_sel + 1);
            show_digit(api, port_sel);
        }
    }

    prev_btns = btns;
    api->delay_ms(20);
}

stop_all_ports();
