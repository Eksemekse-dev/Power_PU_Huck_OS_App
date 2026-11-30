// #HUCK_APP
// Sterowanie portami 1..6 (porty A-F w Pybricks/SPIKE):
// - Lewy / Prawy: wybór portu (cyfra 1..6 na matrycy 5x5)
// - Center (kliknięcie): pełna moc na wybrany port / kolejne kliknięcie wyłącza port
// - Center (przytrzymanie 2000 ms): wyłącza port i wraca do menu wyboru

uint8_t port_sel = 1;
uint8_t port_on = 0;
uint8_t menu_mode = 1; // 1 = wybór portu, 0 = aktywny port
uint32_t prev_btns = 0;
uint32_t hold_start = 0;
uint8_t holding = 0;
uint8_t hold_exited = 0;

if (port_sel < 1 || port_sel > 6) {
    port_sel = 1;
    menu_mode = 1;
    port_on = 0;
    holding = 0;
    hold_exited = 0;
    port_stop_all();
    pbdrv_led_set_hsv(0, PBIO_COLOR_VIOLET);
    show_port_digit(port_sel);
}

while (1) {
    uint32_t btns = pbdrv_button_get_pressed();
    uint32_t now = pbdrv_clock_get_ms();

    uint32_t left_edge = (btns & PBIO_BUTTON_LEFT) && !(prev_btns & PBIO_BUTTON_LEFT);
    uint32_t right_edge = (btns & PBIO_BUTTON_RIGHT) && !(prev_btns & PBIO_BUTTON_RIGHT);
    uint32_t center_down = (btns & PBIO_BUTTON_CENTER) != 0;
    uint32_t center_up = !center_down && ((prev_btns & PBIO_BUTTON_CENTER) != 0);

    if (center_down) {
        if (!holding) {
            holding = 1;
            hold_exited = 0;
            hold_start = now;
        } else if (!hold_exited && (now - hold_start) >= 2000) {
            hold_exited = 1;
            port_on = 0;
            port_stop_all();
            menu_mode = 1;
            pbdrv_led_set_hsv(0, PBIO_COLOR_VIOLET);
            show_port_digit(port_sel);
        }
    }

    if (center_up) {
        if (!hold_exited) {
            if (menu_mode) {
                menu_mode = 0;
                port_on = 1;
                port_set_max(port_sel - 1, 1);
                pbdrv_led_set_hsv(0, PBIO_COLOR_RED);
                show_port_digit(port_sel);
            } else {
                port_on = !port_on;
                port_set_max(port_sel - 1, port_on);
                pbdrv_led_set_hsv(0, port_on ? PBIO_COLOR_RED : PBIO_COLOR_VIOLET);
            }
        }
        holding = 0;
        hold_exited = 0;
    }

    if (menu_mode) {
        if (left_edge) {
            if (port_sel <= 1) port_sel = 6;
            else port_sel = port_sel - 1;
            show_port_digit(port_sel);
        }
        if (right_edge) {
            if (port_sel >= 6) port_sel = 1;
            else port_sel = port_sel + 1;
            show_port_digit(port_sel);
        }
    }

    prev_btns = btns;
    pbio_os_delay_ms(20);
}
